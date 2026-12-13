#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <cmath>

using namespace std;

class Aircraft {
public:
	double mass;
	double wing_area;
	double Cx;
	double Cy;
	double max_thrust;
	double specific_consumption;

	Aircraft() : mass(0), wing_area(0), Cx(0), Cy(0), max_thrust(0), specific_consumption(0) {}

	bool loadFromFile(const string& filename) {
		{
			ifstream checkFile(filename);
			if (!checkFile.is_open()) {
				ofstream createFile(filename);
				createFile << "mass=18400\n";
				createFile << "wing_area=62\n";
				createFile << "Cx=0.02\n";
				createFile << "Cy=3.45\n";
				createFile << "max_thrust=14500\n";
				createFile << "specific_consumption=0.75\n";
				createFile.close();
			}
		}

		ifstream in(filename);
		if (!in.is_open()) {
			cerr << "Error: cannot open " << filename << "\n";
			return false;
		}

		map<string, double*> paramMap;
		paramMap["mass"] = &mass;
		paramMap["wing_area"] = &wing_area;
		paramMap["Cx"] = &Cx;
		paramMap["Cy"] = &Cy;
		paramMap["max_thrust"] = &max_thrust;
		paramMap["specific_consumption"] = &specific_consumption;

		string line;
		while (getline(in, line)) {
			if (line.empty()) continue;
			size_t pos = line.find('=');
			if (pos != string::npos) {
				string key = line.substr(0, pos);
				string value = line.substr(pos + 1);

				key.erase(0, key.find_first_not_of(" \t\r\n"));
				key.erase(key.find_last_not_of(" \t\r\n") + 1);
				value.erase(0, value.find_first_not_of(" \t\r\n"));
				value.erase(value.find_last_not_of(" \t\r\n") + 1);

				if (paramMap.find(key) != paramMap.end()) {
					*(paramMap[key]) = stod(value);
				}
			}
		}
		in.close();
		return true;
	}
};

class Environment {
private:
	struct AtmosRow {
		double altitude;
		double density;
		double pressure;
	};
	vector<AtmosRow> atmosphere;

public:
	bool loadAtmosphereTable(const string& filename) {
		{
			ifstream checkFile(filename);
			if (!checkFile.is_open()) {
				ofstream createFile(filename);
				createFile << "altitude,density,pressure\n";
				createFile << "0,1.225,101325\n";
				createFile << "1000,1.112,89880\n";
				createFile << "2000,1.007,79500\n";
				createFile.close();
			}
		}

		ifstream in(filename);
		if (!in.is_open()) {
			cerr << "Error: cannot open " << filename << "\n";
			return false;
		}

		atmosphere.clear();
		string line;
		getline(in, line);

		while (getline(in, line)) {
			if (line.empty()) continue;
			stringstream ss(line);
			string item;
			AtmosRow row;

			getline(ss, item, ','); row.altitude = stod(item);
			getline(ss, item, ','); row.density = stod(item);
			getline(ss, item); row.pressure = stod(item);

			atmosphere.push_back(row);
		}
		in.close();
		return true;
	}

	double getDensity(double altitude) {
		if (atmosphere.empty()) return 0.0;

		if (altitude <= atmosphere.front().altitude) {
			return atmosphere.front().density;
		}
		if (altitude >= atmosphere.back().altitude) {
			return atmosphere.back().density;
		}

		for (size_t i = 0; i < atmosphere.size() - 1; ++i) {
			if (altitude >= atmosphere[i].altitude && altitude <= atmosphere[i + 1].altitude) {
				double h1 = atmosphere[i].altitude;
				double h2 = atmosphere[i + 1].altitude;
				double r1 = atmosphere[i].density;
				double r2 = atmosphere[i + 1].density;

				return r1 + (altitude - h1) * (r2 - r1) / (h2 - h1);
			}
		}
		return 0.0;
	}
};

int main() {
	Aircraft aircraft;
	if (aircraft.loadFromFile("aircraft_params.txt")) {
		cout << "Aircraft parameters loaded successfully.\n";
		cout << "Mass: " << aircraft.mass << " kg\n";
		cout << "Wing Area: " << aircraft.wing_area << " m2\n";
	}

	cout << "\n";

	Environment env;
	if (env.loadAtmosphereTable("atmosphere.csv")) {
		cout << "Atmosphere table loaded successfully.\n";

		cout << fixed << setprecision(3);
		cout << "Density at 0 m: " << env.getDensity(0) << " kg/m3\n";
		cout << "Density at 500 m: " << env.getDensity(500) << " kg/m3\n";
		cout << "Density at 1500 m: " << env.getDensity(1500) << " kg/m3\n";
		cout << "Density at 2500 m: " << env.getDensity(2500) << " kg/m3\n";
	}

	return 0;
}