#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <iomanip>

using namespace std;

class DataValidator {
private:
	struct Rule {
		double minVal;
		double maxVal;
	};

	map<string, Rule> rules;
	vector<string> reportLog;
	int totalChecks;
	int passedChecks;

public:
	DataValidator() : totalChecks(0), passedChecks(0) {}

	void addValidationRule(const string& field, double min, double max) {
		rules[field] = { min, max };
	}

	bool validateCoordinates(double x, double y, double z) {
		totalChecks++;
		bool isValid = true;

		if (rules.count("x") && (x < rules["x"].minVal || x > rules["x"].maxVal)) {
			isValid = false;
		}
		if (rules.count("y") && (y < rules["y"].minVal || y > rules["y"].maxVal)) {
			isValid = false;
		}

		if (rules.count("z")) {
			if (z > rules["z"].maxVal) {
				reportLog.push_back("Coordinates: ERROR - altitude " + to_string((int)z) +
					".0 exceeds maximum " + to_string((int)rules["z"].maxVal) + ".0");
				isValid = false;
			}
			else if (z < rules["z"].minVal) {
				reportLog.push_back("Coordinates: ERROR - altitude below minimum");
				isValid = false;
			}
		}

		if (isValid) passedChecks++;
		return isValid;
	}

	bool validateSpeed(double speed) {
		totalChecks++;
		if (rules.count("speed")) {
			if (speed > rules["speed"].maxVal) {
				reportLog.push_back("Speed: ERROR - speed " + to_string((int)speed) +
					".0 exceeds maximum " + to_string((int)rules["speed"].maxVal) + ".0");
				return false;
			}
			else if (speed < rules["speed"].minVal) {
				reportLog.push_back("Speed: ERROR - speed below minimum");
				return false;
			}
		}
		passedChecks++;
		return true;
	}

	bool validateAcceleration(double acceleration) {
		totalChecks++;
		if (rules.count("acceleration")) {
			if (acceleration > rules["acceleration"].maxVal) {
				reportLog.push_back("Acceleration: ERROR - acceleration " + to_string((int)acceleration) +
					".0 exceeds maximum " + to_string((int)rules["acceleration"].maxVal) + ".0");
				return false;
			}
			else if (acceleration < rules["acceleration"].minVal) {
				reportLog.push_back("Acceleration: ERROR - acceleration below minimum");
				return false;
			}
		}
		passedChecks++;
		return true;
	}

	void generateValidationReport() {
		ofstream out("validation_report.txt");
		if (!out.is_open()) {
			cerr << "Error: cannot create validation_report.txt\n";
			return;
		}

		out << "Validation Report:\n";
		for (const auto& line : reportLog) {
			out << line << "\n";
		}
		out << "Overall result: " << (int)getValidationScore() << "% of data is valid\n";
		out.close();

		cout << "Validation Report:\n";
		for (const auto& line : reportLog) {
			cout << line << "\n";
		}
		cout << "Overall result: " << (int)getValidationScore() << "% of data is valid\n";
	}

	double getValidationScore() {
		if (totalChecks == 0) return 0.0;
		return (static_cast<double>(passedChecks) / totalChecks) * 100.0;
	}
};

int main() {
	DataValidator validator;

	validator.addValidationRule("x", -10000.0, 10000.0);
	validator.addValidationRule("y", -10000.0, 10000.0);
	validator.addValidationRule("z", 0.0, 5000.0);
	validator.addValidationRule("speed", 0.0, 300.0);
	validator.addValidationRule("acceleration", 0.0, 20.0);

	validator.validateCoordinates(5000.5, 3000.2, 10000.0);
	validator.validateSpeed(350.0);
	validator.validateAcceleration(25.0);

	validator.generateValidationReport();

	return 0;
}