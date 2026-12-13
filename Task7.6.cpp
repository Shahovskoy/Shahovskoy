#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

class WaypointSorter {
private:
	struct Waypoint {
		int id;
		double x, y, z;
		string name;
		double distance;
	};
	vector<Waypoint> waypoints;

public:
	bool loadWaypoints(const string& filename) {
		ifstream in(filename);
		if (!in.is_open()) {
			cerr << "Error: cannot open " << filename << "\n";
			return false;
		}

		waypoints.clear();
		string line;
		while (getline(in, line)) {
			if (line.empty()) continue;
			stringstream ss(line);
			string item;
			Waypoint wp;

			getline(ss, item, ','); wp.id = stoi(item);
			getline(ss, item, ','); wp.x = stod(item);
			getline(ss, item, ','); wp.y = stod(item);
			getline(ss, item, ','); wp.z = stod(item);
			getline(ss, item); wp.name = item;
			wp.distance = 0.0;

			waypoints.push_back(wp);
		}
		in.close();
		return true;
	}

	void calculateDistances(double current_x, double current_y, double current_z) {
		for (auto& wp : waypoints) {
			wp.distance = sqrt(pow(wp.x - current_x, 2) +
				pow(wp.y - current_y, 2) +
				pow(wp.z - current_z, 2));
		}
	}

	void sortByDistance() {
		auto compareByDistance = [](const Waypoint& a, const Waypoint& b) {
			return a.distance < b.distance;
			};

		sort(waypoints.begin(), waypoints.end(), compareByDistance);
	}

	void saveSortedWaypoints(const string& filename) {
		ofstream out(filename);
		if (!out.is_open()) {
			cerr << "Error: cannot create " << filename << "\n";
			return;
		}

		out << fixed << setprecision(2);
		for (const auto& wp : waypoints) {
			out << wp.id << ","
				<< wp.x << "," << wp.y << "," << wp.z << ","
				<< wp.name << ","
				<< wp.distance << "\n";
		}
		out.close();

		cout << "=== Sorted Waypoints ===\n";
		cout << setw(4) << "ID" << " | "
			<< setw(20) << "Name" << " | "
			<< setw(10) << "Distance" << "\n";
		cout << string(40, '-') << "\n";

		for (const auto& wp : waypoints) {
			cout << setw(4) << wp.id << " | "
				<< setw(20) << wp.name << " | "
				<< setw(10) << wp.distance << "\n";
		}
	}
};

int main() {
	const string inputFilename = "waypoints.txt";

	{
		ifstream checkFile(inputFilename);
		if (!checkFile.is_open()) {
			ofstream createFile(inputFilename);
			createFile << "1,1000,500,2000,CheckpointA\n";
			createFile << "2,2000,1500,2500,CheckpointB\n";
			createFile << "3,500,1000,1500,CheckpointC\n";
			createFile << "4,3000,2000,3000,CheckpointD\n";
			createFile.close();
			cout << "File " << inputFilename << " was created automatically.\n\n";
		}
	}

	WaypointSorter sorter;

	if (sorter.loadWaypoints(inputFilename)) {
		sorter.calculateDistances(800.0, 600.0, 1800.0);
		sorter.sortByDistance();
		sorter.saveSortedWaypoints("sorted_waypoints.txt");
	}

	return 0;
}