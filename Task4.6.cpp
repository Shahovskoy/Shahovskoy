#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Waypoint {
	int id;
	double x, y, z;
	double speed;
	string desc;
};

class WaypointManager {
private:
	vector<Waypoint> waypoints;
	int currentIndex;

	double calculateDistance(const Waypoint& a, const Waypoint& b) const {
		return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2) + pow(b.z - a.z, 2));
	}

public:
	WaypointManager() : currentIndex(0) {}

	void addWaypoint(int id, double x, double y, double z,
		double speed, const string& desc) {
		waypoints.push_back({ id, x, y, z, speed, desc });
	}

	bool saveRoute() {
		ofstream out("waypoints.txt");
		if (!out.is_open()) return false;

		for (const auto& wp : waypoints) {
			out << wp.id << ","
				<< wp.x << "," << wp.y << "," << wp.z << ","
				<< wp.speed << ","
				<< wp.desc << "\n";
		}
		out.close();
		return true;
	}

	bool loadRoute() {
		ifstream in("waypoints.txt");
		if (!in.is_open()) return false;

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
			getline(ss, item, ','); wp.speed = stod(item);
			getline(ss, item); wp.desc = item;

			waypoints.push_back(wp);
		}
		in.close();
		currentIndex = 0;
		return true;
	}

	double calculateTotalDistance() {
		if (waypoints.size() < 2) return 0.0;
		double total = 0.0;
		for (size_t i = 0; i < waypoints.size() - 1; ++i) {
			total += calculateDistance(waypoints[i], waypoints[i + 1]);
		}
		return total;
	}

	Waypoint getNextWaypoint() {
		if (waypoints.empty()) return {};
		if (currentIndex < waypoints.size() - 1) {
			currentIndex++;
		}
		return waypoints[currentIndex];
	}

	bool checkWaypointReached(double x, double y, double z) {
		if (currentIndex >= waypoints.size()) return false;
		double dist = calculateDistance(waypoints[currentIndex], { 0, x, y, z, 0, "" });
		return dist < 10.0;
	}

	void printRouteInfo() {
		cout << "Route loaded: " << waypoints.size() << " points\n";
		cout << fixed << setprecision(1);
		cout << "Total distance: " << calculateTotalDistance() << " meters\n";

		if (!waypoints.empty()) {
			const auto& cur = waypoints[currentIndex];
			cout << "Current point: " << cur.desc << " ("
				<< cur.x << ", " << cur.y << ", " << cur.z << ")\n";

			if (currentIndex + 1 < waypoints.size()) {
				const auto& nxt = waypoints[currentIndex + 1];
				cout << "Next point: " << nxt.desc << " ("
					<< nxt.x << ", " << nxt.y << ", " << nxt.z << ")\n";
			}
		}
	}
};

int main() {
	WaypointManager manager;

	manager.addWaypoint(1, 0.0, 0.0, 100.0, 25.0, "Start");
	manager.addWaypoint(2, 100.0, 50.0, 150.0, 30.0, "CheckpointA");
	manager.addWaypoint(3, 200.0, 100.0, 200.0, 35.0, "CheckpointB");

	manager.saveRoute();

	WaypointManager loaded;
	loaded.loadRoute();

	loaded.printRouteInfo();

	return 0;
}
