#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

class TelemetryFilter {
private:
	vector<vector<string>> data;

public:
	bool loadFromCSV(const string& filename) {
		ifstream in(filename);
		if (!in.is_open()) {
			cerr << "Error: cannot open " << filename << "\n";
			return false;
		}

		data.clear();
		string line;
		while (getline(in, line)) {
			if (line.empty()) continue;
			stringstream ss(line);
			string cell;
			vector<string> row;
			while (getline(ss, cell, ',')) {
				row.push_back(cell);
			}
			if (!row.empty()) {
				data.push_back(row);
			}
		}
		in.close();
		return true;
	}

	void filterData() {
		auto isValidAltitude = [](double alt) { return alt >= 0.0 && alt <= 20000.0; };
		auto isValidSpeed = [](double speed) { return speed >= 0.0 && speed <= 500.0; };

		vector<vector<string>> filtered;
		if (data.empty()) return;

		filtered.push_back(data[0]);

		for (size_t i = 1; i < data.size(); ++i) {
			if (data[i].size() < 5) continue;

			double altitude = stod(data[i][1]);
			double speed = stod(data[i][2]);

			if (isValidAltitude(altitude) && isValidSpeed(speed)) {
				filtered.push_back(data[i]);
			}
		}
		data = filtered;
	}

	bool saveToCSV(const string& filename) {
		ofstream out(filename);
		if (!out.is_open()) {
			cerr << "Error: cannot create " << filename << "\n";
			return false;
		}

		for (const auto& row : data) {
			for (size_t j = 0; j < row.size(); ++j) {
				out << row[j];
				if (j < row.size() - 1) out << ",";
			}
			out << "\n";
		}
		out.close();
		return true;
	}

	void printFilteredStats() {
		cout << "=== Filtered Telemetry Stats ===\n";
		if (data.empty()) {
			cout << "No data available.\n";
			return;
		}

		cout << "Total valid records: " << (data.size() - 1) << "\n";
		cout << string(50, '-') << "\n";
		cout << setw(6) << "time"
			<< setw(10) << "altitude"
			<< setw(8) << "speed"
			<< setw(10) << "heading"
			<< setw(8) << "fuel" << "\n";
		cout << string(50, '-') << "\n";

		for (size_t i = 1; i < data.size(); ++i) {
			if (data[i].size() < 5) continue;
			cout << setw(6) << data[i][0]
				<< setw(10) << data[i][1]
				<< setw(8) << data[i][2]
				<< setw(10) << data[i][3]
				<< setw(8) << data[i][4] << "\n";
		}
		cout << string(50, '-') << "\n";
	}
};

int main() {
	TelemetryFilter filter;

	if (filter.loadFromCSV("telemetry.csv")) {
		filter.filterData();
		filter.saveToCSV("telemetry_filtered.csv");
		filter.printFilteredStats();
	}

	return 0;
}