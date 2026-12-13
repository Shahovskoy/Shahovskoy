#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

#pragma pack(push, 1)
struct TelemetryData {
	double time;
	double altitude;
	double speed;
	double heading;
	double fuel;
};
#pragma pack(pop)

class TelemetryLogger {
private:
	string currentFilename;
	int fileIndex;

	string makeFilename(int index) const {
		string num = to_string(index);
		while (num.length() < 3) num = "0" + num;
		return "telemetry_" + num + ".bin";
	}

public:
	TelemetryLogger() : fileIndex(1) {
		currentFilename = makeFilename(fileIndex);
	}

	bool logData(double time, double altitude, double speed,
		double heading, double fuel) {
		TelemetryData data{ time, altitude, speed, heading, fuel };

		ofstream out(currentFilename, ios::binary | ios::app);
		if (!out.is_open()) {
			cerr << "Error: cannot open file " << currentFilename << "\n";
			return false;
		}

		out.write(reinterpret_cast<const char*>(&data), sizeof(TelemetryData));
		bool ok = out.good();
		out.close();
		return ok;
	}

	void rotateFileNeeded() {
		fileIndex++;
		currentFilename = makeFilename(fileIndex);
		cout << "Rotated log file. New file: " << currentFilename << "\n";
	}

	vector<TelemetryData> readLogFile(const string& filename) {
		vector<TelemetryData> result;

		ifstream in(filename, ios::binary);
		if (!in.is_open()) {
			cerr << "Error: cannot open file " << filename << "\n";
			return result;
		}

		TelemetryData data;
		while (in.read(reinterpret_cast<char*>(&data), sizeof(TelemetryData))) {
			result.push_back(data);
		}
		in.close();
		return result;
	}

	void printLogSummary() {
		vector<TelemetryData> records = readLogFile(currentFilename);

		cout << "=== Telemetry Log Summary ===\n";
		cout << "File: " << currentFilename << "\n";
		cout << "Records: " << records.size() << "\n";

		if (records.empty()) return;

		cout << fixed << setprecision(2);
		cout << string(70, '-') << "\n";
		cout << setw(8) << "Time"
			<< setw(12) << "Altitude"
			<< setw(10) << "Speed"
			<< setw(10) << "Heading"
			<< setw(10) << "Fuel" << "\n";
		cout << string(70, '-') << "\n";

		for (const auto& r : records) {
			cout << setw(8) << r.time
				<< setw(12) << r.altitude
				<< setw(10) << r.speed
				<< setw(10) << r.heading
				<< setw(10) << r.fuel << "\n";
		}
		cout << string(70, '-') << "\n";
	}
};

int main() {
	TelemetryLogger logger;

	logger.logData(0.0, 100.0, 25.0, 45.0, 80.0);
	logger.logData(1.0, 105.0, 27.0, 46.0, 79.5);
	logger.logData(2.0, 110.0, 29.0, 47.0, 79.0);

	logger.printLogSummary();

	logger.rotateFileNeeded();
	logger.logData(3.0, 115.0, 31.0, 48.0, 78.5);
	logger.printLogSummary();

	return 0;
}
