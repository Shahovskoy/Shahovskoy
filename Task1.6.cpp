#include <iostream>
#include <vector>
using namespace std;

class Aircraft {
public:
	virtual void printStatus() const = 0;

	virtual ~Aircraft() {
		cout << "Aircraft deleted\n";
	}
};

class Airplane : public Aircraft {
private:
	double speed;
	double altitude;
public:
	Airplane(double s, double h) : speed(s), altitude(h) {}

	void printStatus() const override {
		cout << "Airplane: speed=" << speed
			<< " m/s, altitude=" << altitude << " m\n";
	}

	~Airplane() override {
		cout << "Airplane deleted\n";
	}
};

class Rocket : public Aircraft {
private:
	double speed;
	double altitude;
public:
	Rocket(double s, double h) : speed(s), altitude(h) {}

	void printStatus() const override {
		cout << "Rocket: speed=" << speed
			<< " m/s, altitude=" << altitude << " m\n";
	}

	~Rocket() override {
		cout << "Rocket deleted\n";
	}
};

int main() {
	vector<Aircraft*> fleet;

	fleet.push_back(new Airplane(250, 10000));
	fleet.push_back(new Rocket(1000, 20000));
	fleet.push_back(new Airplane(300, 12000));
	fleet.push_back(new Rocket(1200, 25000));

	cout << "=== Aircraft status ===\n";
	for (const auto& craft : fleet) {
		craft->printStatus();
	}

	cout << "\n=== Deleting objects ===\n";
	for (auto& craft : fleet) {
		delete craft;
	}

	return 0;
}