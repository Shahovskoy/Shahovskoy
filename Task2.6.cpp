#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

class Aircraft {
protected:
	double mass;
	double speed;
	double altitude;
	double fuel;

public:
	Aircraft(double m, double v0, double h0, double f0)
		: mass(m), speed(v0), altitude(h0), fuel(f0) {}

	double getSpeed() const { return speed; }
	double getAltitude() const { return altitude; }
	double getFuel() const { return fuel; }
	double getMass() const { return mass; }

	virtual void printStatus() const {
		cout << fixed << setprecision(2)
			<< "Altitude=" << altitude << " m, "
			<< "speed=" << speed << " m/s, "
			<< "fuel=" << fuel << " kg";
	}

	virtual ~Aircraft() {}
};

class JetAircraft : public Aircraft {
private:
	double thrust;
	double drag_coef;
	double fuel_rate;
	const double g = 9.81;

public:
	JetAircraft(double m, double v0, double h0, double f0,
		double T, double k, double rate)
		: Aircraft(m, v0, h0, f0),
		thrust(T), drag_coef(k), fuel_rate(rate) {}

	void step(double dt) {
		if (fuel <= 0.0) return;

		double drag = drag_coef * speed * speed;
		double drag_dir = (speed >= 0) ? -1.0 : 1.0;

		double T = thrust;
		double F = T + drag_dir * drag - mass * g;

		double a = F / mass;

		speed += a * dt;
		altitude += speed * dt;

		fuel -= fuel_rate * dt;
		if (fuel < 0.0) fuel = 0.0;

		if (altitude < 0.0) {
			altitude = 0.0;
			speed = 0.0;
		}
	}

	bool canContinue() const {
		return fuel > 0.0 && speed > 0.0;
	}

	void printStatus() const override {
		cout << fixed << setprecision(2)
			<< "Altitude=" << setw(8) << altitude << " m, "
			<< "speed=" << setw(7) << speed << " m/s, "
			<< "fuel=" << setw(6) << fuel << " kg";
	}

	~JetAircraft() override {}
};

int main() {
	double mass = 5000.0;
	double v0 = 100.0;
	double h0 = 1000.0;
	double fuel0 = 500.0;
	double thrust = 60000.0;
	double dragCoef = 0.5;
	double fuelRate = 5.0;

	JetAircraft jet(mass, v0, h0, fuel0, thrust, dragCoef, fuelRate);

	const double dt = 0.5;
	int step = 0;

	cout << "=== JetAircraft flight simulation ===\n";
	cout << "Time step: " << dt << " s\n\n";
	cout << setw(4) << "t,s" << " | " << "State\n";
	cout << string(60, '-') << "\n";

	Aircraft* ptr = &jet;

	while (jet.canContinue()) {
		double t = step * dt;

		cout << fixed << setprecision(1)
			<< setw(4) << t << " | ";
		ptr->printStatus();
		cout << "\n";

		jet.step(dt);
		step++;

		if (step > 10000) {
			cout << "\n[Step limit reached]\n";
			break;
		}
	}

	cout << string(60, '-') << "\n";
	cout << "Simulation finished.\n";
	if (jet.getFuel() <= 0.0)
		cout << "Stop reason: out of fuel.\n";
	else if (jet.getSpeed() <= 0.0)
		cout << "Stop reason: aircraft stopped climbing.\n";

	cout << "\nFinal state:\n";
	jet.printStatus();
	cout << "\n";

	return 0;
}
