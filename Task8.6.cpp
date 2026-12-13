#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

class FuelAnalyzer {
private:
	vector<double> time_data;
	vector<double> fuel_data;
	vector<double> rpm_data;
	vector<double> anomalies;

public:
	bool loadData(const string& filename) {
		ifstream in(filename);
		if (!in.is_open()) {
			cerr << "Error: cannot open " << filename << "\n";
			return false;
		}

		time_data.clear();
		fuel_data.clear();
		rpm_data.clear();
		anomalies.clear();

		string line;
		getline(in, line); // Пропускаем заголовок

		while (getline(in, line)) {
			if (line.empty()) continue;
			stringstream ss(line);
			string item;

			getline(ss, item, ','); time_data.push_back(stod(item));
			getline(ss, item, ','); fuel_data.push_back(stod(item));
			getline(ss, item); rpm_data.push_back(stod(item));
		}
		in.close();
		return true;
	}

	void detectAnomalies() {
		anomalies.clear();
		double avg = calculateAverageConsumption();

		auto isAnomaly = [avg, threshold = 1.5](double consumption) {
			return consumption > avg * threshold;
			};

		for (size_t i = 0; i < fuel_data.size(); ++i) {
			if (isAnomaly(fuel_data[i])) {
				anomalies.push_back(time_data[i]);
			}
		}
	}

	double calculateAverageConsumption() {
		if (fuel_data.empty()) return 0.0;
		double sum = 0.0;
		for (double f : fuel_data) {
			sum += f;
		}
		return sum / fuel_data.size();
	}

	void generateReport(const string& filename) {
		ofstream out(filename);
		if (!out.is_open()) {
			cerr << "Error: cannot create " << filename << "\n";
			return;
		}

		double avg = calculateAverageConsumption();
		out << fixed << setprecision(2);
		out << "Fuel Analysis Report\n";
		out << "--------------------\n";
		out << "Total records: " << fuel_data.size() << "\n";
		out << "Average consumption: " << avg << "\n";
		out << "Anomalies detected: " << anomalies.size() << "\n";
		if (!anomalies.empty()) {
			out << "Anomaly times: ";
			for (size_t i = 0; i < anomalies.size(); ++i) {
				out << anomalies[i];
				if (i < anomalies.size() - 1) out << ", ";
			}
			out << "\n";
		}
		out.close();

		cout << "Fuel Analysis Report\n";
		cout << "--------------------\n";
		cout << "Total records: " << fuel_data.size() << "\n";
		cout << "Average consumption: " << avg << "\n";
		cout << "Anomalies detected: " << anomalies.size() << "\n";
		if (!anomalies.empty()) {
			cout << "Anomaly times: ";
			for (size_t i = 0; i < anomalies.size(); ++i) {
				cout << anomalies[i];
				if (i < anomalies.size() - 1) cout << ", ";
			}
			cout << "\n";
		}
	}
};

int main() {
	const string inputFilename = "fuel_data.csv";

	{
		ifstream checkFile(inputFilename);
		if (!checkFile.is_open()) {
			ofstream createFile(inputFilename);
			createFile << "time,fuel_consumption,engine_rpm\n";
			createFile << "0,120,8000\n";
			createFile << "1,125,8100\n";
			createFile << "2,130,8200\n";
			createFile << "3,200,8300\n";
			createFile << "4,128,8250\n";
			createFile << "5,126,8150\n";
			createFile.close();
			cout << "File " << inputFilename << " was created automatically.\n\n";
		}
	}

	FuelAnalyzer analyzer;

	if (analyzer.loadData(inputFilename)) {
		analyzer.detectAnomalies();
		analyzer.generateReport("fuel_analysis_report.txt");
	}

	return 0;
}