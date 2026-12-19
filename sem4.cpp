/*задача1*/
﻿#include <iostream>
using namespace std;
class Sensor {
private:
    double signalStrength;
    bool isActive;
public:
    Sensor(double strength) {
        signalStrength = strength;
        isActive = true;
    }
    void activate() {
        isActive = true;
    }
    void deactivate() {
        isActive = false;
    }
    void setSignalStrength(double s) {
        if (s < 0) {
            signalStrength = 0;
        }
        else {
            signalStrength = s;
        }
    }
    double getSignalStrength() {
        return signalStrength;
    }
    void printStatus() {
        if (isActive) {
            cout << "Датчик активен | ";
        }
        else {
            cout << "Датчик выключен | ";
        }
        cout << "Сила сигнала: " << signalStrength << " дБ" << endl;
    }
};
int main() {
    setlocale(LC_ALL, "RU");
    Sensor s1(45.5);
    s1.printStatus();        
    s1.setSignalStrength(-10); 
    s1.printStatus();          
    s1.deactivate();           
    s1.printStatus();          
    return 0;
}

/*задача2*/
﻿#include <iostream>
using namespace std;
class Trajectory {
private:
    double startX;
    double startY;
    double angle;
public:
    Trajectory() : startX(0), startY(0), angle(0) {}
    Trajectory(double x, double y, double ang) : startX(x), startY(y), angle(ang) {}
    void printTrajectory() const {
        cout << "Старт: " << startX << ", " << startY << ", угол: " << angle << "°\n";
    }
};
int main() {
    setlocale(LC_ALL, "RU");
    Trajectory t1;
    Trajectory t2(100, 200, 45);
    t1.printTrajectory();
    t2.printTrajectory();
    return 0;
}

/*задача3*/
﻿#include <iostream>
using namespace std;
class Engine {
private:
    double thrust;
    double fuelFlow;
public:
    Engine(double T, double F) :thrust(T), fuelFlow(F) {}
    double getSpecificImpulse() const {
        return thrust / (fuelFlow * 9.81);
    }
    void printInfo() const {
        cout << "Тяга: " << thrust << " Н | Расход: " << fuelFlow
            << " кг/с | Удельный импульс: " << getSpecificImpulse() << " с\n";
    }
};
int main() {
    setlocale(LC_ALL, "RU"); 
    Engine e1(5000, 2.5);
    e1.printInfo();
    return 0;
}

/*задача4*/
﻿#include <iostream>
using namespace std;
class Gyroscope {
private:
    double angularVelocity;        
    bool calibrationRequired; 
public:
    Gyroscope(double v, bool cal): angularVelocity(v), calibrationRequired(cal) {}
    void calibrate() {
        calibrationRequired = false; 
    }
    void printStatus() const {
        cout << "Скорость: " << angularVelocity << " °/с | ";
        if (calibrationRequired) {
            cout << "Калибровка требуется\n";
        }
        else {
            cout << "Калибровка не требуется\n";
        }
    }
        };
        int main() {
            setlocale(LC_ALL, "Ru");
            Gyroscope g1(120.5, true);  
            g1.printStatus();         
            g1.calibrate();         
            g1.printStatus();           
            return 0;
        }

/*задача6*/
﻿#include <iostream>
using namespace std;
class RocketStage {
private:
    double thrust;
    double burnTime;
    double mass;
public:
    RocketStage(double T, double t, double m) : thrust(T), burnTime(t), mass(m) {}
    double getDeltaV() const {
        return (thrust * burnTime) / mass;
    }
    void printInfo() const {
        cout << "Ступень: тяга=" << thrust << " Н, время=" << burnTime << " с, масса=" << mass << " кг, дельтаV=" << getDeltaV() << " м/с\n";
    }
};
int main() {
    setlocale(LC_ALL, "Russian");
    RocketStage s1(5000, 10, 1000);  
    RocketStage s2(7000, 8, 900);    
    RocketStage s3(9000, 6, 800);    
    s1.printInfo();
    s2.printInfo();
    s3.printInfo();
    double totalV = s1.getDeltaV() + s2.getDeltaV() + s3.getDeltaV();
    cout << "Итоговая скорость ракеты: " << totalV << " м/с\n";
    return 0;
}

/*задача8*/
﻿#include <iostream>
using namespace std;
class NavigationSystem {
private:
    double x, y;           
    double velocityX, velocityY; 
    bool gpsAvailable;        
public:
    NavigationSystem(double x0, double y0, double vx, double vy, bool gps): x(x0), y(y0), velocityX(vx), velocityY(vy), gpsAvailable(gps) {}
    void integratePosition(double dt) {
        x += velocityX * dt;
        y += velocityY * dt;
    }
    void correctGPS(double realX, double realY) {
        if (gpsAvailable) {
            x = (x + realX) / 2.0;
            y = (y + realY) / 2.0;
        }
    }
        void printPosition() const {
            cout << "Скорректированные координаты: (" << x << ", " << y << ")\n";
        }
    };
    int main() {
        setlocale(LC_ALL, "Ru");
        NavigationSystem nav(0, 0, 100, 50, true);
        nav.integratePosition(1);      
        nav.correctGPS(110, 60);        
        nav.printPosition();       
        return 0;
    }

/*задача9*/
﻿#include <iostream>
using namespace std;
class AutonomousControl {
private:
    double altitude;
    double thrust;
    double targetAltitude;
public:
    AutonomousControl(double alt, double thr, double target) : altitude(alt), thrust(thr), targetAltitude(target) {}
    void updateControl() {
        if (altitude < targetAltitude) {
            thrust += 100;
        }
        else {
            thrust -= 100;
        }
    }
    void simulateStep(double dt) {
        altitude += (thrust / 500.0) * dt;
    }
    void printStatus() const {
        cout << "Высота: " << altitude << "м, тяга: " << thrust << "\n";
    }
};
int main() {
    setlocale(LC_ALL, "Ru");
    AutonomousControl ac(0, 2000, 5000);
    for (int i = 0; i < 5; ++i) {
        ac.updateControl();
        ac.simulateStep(1.0);
        ac.printStatus();
    }
    return 0;
}

/*задача11*/
﻿#include <iostream>
#include <iomanip>
using namespace std;
class Engine {
private:
    double thrust;    
    double fuelFlow;   
    double fuel;       
public:
    Engine(double T, double F, double fl)
        : thrust(T), fuelFlow(F), fuel(fl) {
    }
    double getThrust() const {
        return thrust;
    }
    double getFuel() const {
        return fuel;
    }
    bool hasFuel() const {
        return fuel > 0;
    }
    void burn(double dt) {
        if (fuel > 0) {
            fuel -= fuelFlow * dt;
            if (fuel < 0) fuel = 0;
        }
    }
};
class Navigation {
private:
    double altitude;
    double velocity;
    double acceleration;
    double mass;
public:
    Navigation(double alt, double vel, double m)
        : altitude(alt), velocity(vel), mass(m), acceleration(0) {
    }
    void update(double thrust, double dt) {
        acceleration = thrust / mass - 9.81;
        velocity += acceleration * dt;
        altitude += velocity * dt;
    }
    void printStatus(double time) const {
        cout << fixed << setprecision(2);
        cout << "t=" << time << "с | h=" << altitude
            << "м | v=" << velocity << "м/с | a=" << acceleration << "м/с²\n";
    }
};
class AutonomousFlightSystem {
private:
    Engine engine;
    Navigation nav;
    double time;
public:
    AutonomousFlightSystem(const Engine& e, const Navigation& n)
        : engine(e), nav(n), time(0) {
    }
    void simulate(double dt, double totalTime) {
        while (time < totalTime && engine.hasFuel()) {
            engine.burn(dt);
            nav.update(engine.getThrust(), dt);
            nav.printStatus(time);
            time += dt;
        }
        cout << "\n--- Полет завершен ---\n";
    }
    void printSummary() const {
        cout << "Оставшееся топливо: " << engine.getFuel() << " кг\n";
    }
};
int main() {
    setlocale(LC_ALL, "Ru");
    Engine engine(20000, 10, 100);
    Navigation nav(0, 0, 1000);
    AutonomousFlightSystem afs(engine, nav);
    afs.simulate(1.0, 10.0);
    afs.printSummary();
    return 0;
}
