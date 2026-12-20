#include <iostream>
#include <string>
#include <iomanip>
#include <exception>

using namespace std;

class OpticalDarkNoiseException : public exception {
private:
    string faultAlert;

public:
    OpticalDarkNoiseException(string alert) : faultAlert(alert) {}

    const char* what() const noexcept override {
        return faultAlert.c_str();
    }
};

template <typename T>
class CherenkovPulseBuffer {
private:
    T photonCounts[3];
    int count;

public:
    CherenkovPulseBuffer() : count(0) {}

    void logEvent(T val) {
        if (count < 3) {
            photonCounts[count++] = val;
        }
    }

    T getPeakPhotons() const {
        if (count == 0) {
            return 0;
        }
        T peak = photonCounts[0];
        for (int i = 1; i < count; i++) {
            if (photonCounts[i] > peak) {
                peak = photonCounts[i];
            }
        }
        return peak;
    }
};

class SubglacialSyncStation {
private:
    string stationCode;
    double clockSkewPicoSec;

public:
    SubglacialSyncStation(string code, double skew)
        : stationCode(code), clockSkewPicoSec(skew) {}

    void reportTimingSync() const {
        cout << "Synchronized with Surface GPS Clock [" << stationCode
             << "] (Timing Skew: " << fixed << setprecision(2)
             << clockSkewPicoSec << " ps)." << endl;
    }
};

class PhotomultiplierSphere {
private:
    double highVoltageV;

public:
    PhotomultiplierSphere(double voltage) : highVoltageV(voltage) {}

    void verifyDynodeBias() const {
        if (highVoltageV < 1200.0) {
            throw OpticalDarkNoiseException("GAIN DROP FAULT: PMT dynode high-voltage fell below 1200 V threshold.");
        }
        cout << "Digital optical module PMT biased at " << fixed << setprecision(1)
             << highVoltageV << " V." << endl;
    }
};

class NeutrinoDetectorString {
protected:
    string stringID;
    bool sensorsArmed;

public:
    static int activeStrings;

    NeutrinoDetectorString(string id) : stringID(id), sensorsArmed(true) {
        activeStrings++;
    }

    virtual ~NeutrinoDetectorString() {
        activeStrings--;
    }

    virtual void executeCherenkovScan() = 0;

    friend class DetectorCalibrationOfficer;

    friend ostream& operator<<(ostream& out, const NeutrinoDetectorString& node) {
        out << "[Neutrino String: " << node.stringID << " | Array: " << (node.sensorsArmed ? "LISTENING" : "MASKED") << "]";
        return out;
    }
};

int NeutrinoDetectorString::activeStrings = 0;

class IceClarityModule : virtual public NeutrinoDetectorString {
protected:
    double scatteringLengthM;

public:
    IceClarityModule(string id, double length)
        : NeutrinoDetectorString(id), scatteringLengthM(length) {}

    void verifyOpticalMedium() {
        if (scatteringLengthM < 25.0) {
            throw OpticalDarkNoiseException("TURBIDITY FAULT: Glacial ice scattering length below 25.0 m optical limit.");
        }
        cout << "Deep-ice optical clarity [" << stringID << "] effective scattering length: "
             << scatteringLengthM << " m." << endl;
    }
};

class MuonTrackModule : virtual public NeutrinoDetectorString {
protected:
    double darkNoiseRateHz;

public:
    MuonTrackModule(string id, double noiseHz)
        : NeutrinoDetectorString(id), darkNoiseRateHz(noiseHz) {}

    void monitorBackgroundNoise() {
        if (darkNoiseRateHz > 650.0) {
            throw OpticalDarkNoiseException("THERMAL NOISE SURGE: Background dark rate exceeded 650 Hz threshold.");
        }
        cout << "Cherenkov coincidence trigger [" << stringID << "] dark noise: "
             << darkNoiseRateHz << " Hz." << endl;
    }
};

class DeepIceCherenkovArray : public IceClarityModule, public MuonTrackModule {
private:
    PhotomultiplierSphere opticalModule;
    SubglacialSyncStation* surfaceHub;
    CherenkovPulseBuffer<int> photonLog;
    double reconstructedEnergyTeV;

public:
    DeepIceCherenkovArray(string id, double scatterM, double noiseHz, double pmtVolts, SubglacialSyncStation* hub, double energyTeV)
        : NeutrinoDetectorString(id),
          IceClarityModule(id, scatterM),
          MuonTrackModule(id, noiseHz),
          opticalModule(pmtVolts),
          surfaceHub(hub),
          reconstructedEnergyTeV(energyTeV) {
        photonLog.logEvent(1420);
        photonLog.logEvent(1890);
        photonLog.logEvent(1645);
    }

    ~DeepIceCherenkovArray() {
        cout << "Detector String " << stringID << " high-voltage rails ramped down and telemetry archived." << endl;
    }

    bool operator>(const DeepIceCherenkovArray& other) const {
        return this->reconstructedEnergyTeV > other.reconstructedEnergyTeV;
    }

    void executeCherenkovScan() override {
        cout << "\n--- Subglacial Neutrino Telescope Telemetry: " << *this << " ---" << endl;
        if (surfaceHub != nullptr) {
            surfaceHub->reportTimingSync();
        }
        opticalModule.verifyDynodeBias();
        verifyOpticalMedium();
        monitorBackgroundNoise();
        cout << "Peak Cherenkov Photon Burst: " << photonLog.getPeakPhotons() << " photoelectrons" << endl;
        cout << "Reconstructed Astrophysical Neutrino Energy: " << fixed << setprecision(1)
             << reconstructedEnergyTeV << " TeV" << endl;
    }
};

class DetectorCalibrationOfficer {
public:
    void maskNoisyString(NeutrinoDetectorString& node) {
        node.sensorsArmed = false;
        cout << "Calibration Officer Override -> High-voltage trigger masked on " << node.stringID << endl;
    }
};

int main() {
    SubglacialSyncStation southPoleHub("ICECUBE-LAB-01", 0.85);

    DeepIceCherenkovArray* stringAlpha = new DeepIceCherenkovArray("DOM-STRING-36", 34.5, 480.0, 1450.0, &southPoleHub, 285.4);
    DeepIceCherenkovArray* stringBeta = new DeepIceCherenkovArray("DOM-STRING-79", 31.2, 720.0, 1420.0, &southPoleHub, 410.8);

    NeutrinoDetectorString* telescopeGrid[2] = { stringAlpha, stringBeta };

    for (int i = 0; i < 2; i++) {
        try {
            telescopeGrid[i]->executeCherenkovScan();
        } catch (const OpticalDarkNoiseException& e) {
            cout << "EXCEPTION CAUGHT -> " << e.what() << endl;
        }
    }

    if (*stringBeta > *stringAlpha) {
        cout << "\nEvent Benchmark: DOM-STRING-79 detected higher-energy PeV/TeV neutrino cascade." << endl;
    }

    DetectorCalibrationOfficer officer;
    officer.maskNoisyString(*stringAlpha);

    cout << "\nActive Neutrino Detector Strings: " << NeutrinoDetectorString::activeStrings << endl;

    for (int i = 0; i < 2; i++) {
        delete telescopeGrid[i];
    }

    cout << "Active Strings After Calibration: " << NeutrinoDetectorString::activeStrings << endl;

    return 0;
}
