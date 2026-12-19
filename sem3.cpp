/*задача1*/
﻿﻿#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;
int main()
{
    setlocale(LC_ALL, "RU");
    const double v0 = 50.0;
    const double g = 9.8;
    const double dt = 1.0;
    vector<double> times;
    vector<double> heights;
    for (double t = 0.0; ; t += dt) {
        double h = v0 * t - 0.5 * g * t * t;
        if (h < 0.0) {
            break;
        }
        times.push_back(t);
        heights.push_back(h);
    }
    cout << fixed << setprecision(2);
    cout << setw(10) << "время (с)" << "|" << setw(12) << "высота (м) " << "\n";
    for (size_t i = 0;i < times.size();++i) {
        cout << setw(10) << times[i] << "|" << setw(10) << heights[i] << "\n";
    }
    return 0;
}

/*задача2*/
﻿#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;
int main()
{
    setlocale(LC_ALL, "RU");
    const double v0 = 50.0;
    const double g = 9.8;
    const double dt = 1.0;
    if(v0 <= 0.0) {
        cout << "Внимание: начальная скорость должна быть положительной!\n";
        return 1;
    }
    vector<double> times;
    vector<double> heights;
    int estimated_size = (int)(v0 * 2.0 / g / dt) + 1;
    times.reserve(estimated_size);
    heights.reserve(estimated_size);
    for (double t = 0.0; ; t += dt) {
        double h = v0 * t - 0.5 * g * t * t;
        if (h < 0.0) {
            break;
        }
        times.push_back(t);
        heights.push_back(h);
    }
   if (heights.empty()){
       cout << "Данных нет! Вектор пуст\n";
       return 1;
   }
   size_t idx_max = 0;
   for (size_t i = 1; i < heights.size(); ++i) {
       if (heights[i] > heights[idx_max]) {
           idx_max = i;
       }
   }
    cout << fixed << setprecision(2);
    cout << "Задача1 Таблица:\n";
    cout << setw(10) << "время (с)" << "|" << setw(12) << "высота (м) " << "\n";
    for (size_t i = 0;i < times.size();++i) {
        cout << setw(10) << times[i] << "|" << setw(10) << heights[i] << "\n";
    }
    cout << "Задача 2 Результаты:\n";
    cout << "Максимальная высота:" << fixed << setprecision(2) << heights[idx_max] <<" м\n";
    cout << "Достигнута в момент:" << times[idx_max] << " c\n";
    return 0;
}

/*задача3*/
﻿#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;
int main()
{
    setlocale(LC_ALL, "RU");
    const double v0 = 50.0;
    const double g = 9.8;
    const double dt = 1.0;
    vector<double> times;
    vector<double> velocities;
    for (double t = 0.0;; t += dt) {
        double v = v0 - g * t;
        if (v < 0.0) {
            break;
        }
        times.push_back(t);
        velocities.push_back(v);
    }
    cout << fixed << setprecision(2);
    cout << setw(10) << "Время (с)" <<"|" << setw(10) << "Скорость (м/с)\n";
    for (size_t i = 0; i < times.size(); ++i) {
        cout << setw(10) << times[i] << "|" << setw(10) << velocities[i] << endl;
    }
    return 0;
}

/*задача4*/
﻿#include <iostream>
#include <vector>
#include <iomanip>
#include <numeric>
using namespace std;
int main()
{
    setlocale(LC_ALL, "RU");
    const double v0 = 50.0;
    const double g = 9.8;
    const double dt = 1.0;
    vector<double> times;
    vector<double> velocities;
    for (double t = 0.0;; t += dt) {
        double v = v0 - g * t;
        if (v < 0.0) {
            break;
        }
        times.push_back(t);
        velocities.push_back(v);
    }
    if (velocities.empty()) {
        cout << "Даных нет! Вектор пуст\n";
        return 1;
    }
    double sum = accumulate(velocities.begin(), velocities.end(), 0.0);
    double avg = sum / velocities.size();
    cout << fixed << setprecision(2);
    cout << setw(10) << "Время (с)" << "|" << setw(10) << "Скорость (м/с)\n";
    for (size_t i = 0; i < times.size(); ++i) {
        cout << setw(10) << times[i] << "|" << setw(10) << velocities[i] << endl;
    }
    cout << fixed << setprecision(2);
    cout << " Задача 4: Средняя скорость\n";
    cout << "Сумма всех скоростей: " << sum << " м/с\n";
    cout << "Количество измерений: " << velocities.size() << "\n";
    cout << "Средняя скорость: " << avg << " м/с\n";
    return 0;
}

/*задача5*/
﻿#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;
struct Point {
	double x;
	double y;
	double z;
};
int main() {
	setlocale(LC_ALL, "RU");
    const double vx = 30.0;
	const double vy = 20.0;
	const double vz = 40.0;
	const double dt = 1.0;
	const double t_max = 5.0;
	vector<Point> trajectory;
	trajectory.reserve((int)(t_max / dt) + 1);
		for (double t = 0.0; t <= t_max; t += dt) {
			Point p;
			p.x = vx * t;
			p.y = vy* t;
			p.z = vz * t;
			trajectory.push_back(p);
		}
	cout << fixed << setprecision(2);
	cout << setw(10) << "Время (с)"<< "|" << setw(10) << "X (м)"<< "|" << setw(10) << "Y (м)"<< "|" << setw(10) << "Z (м)" << "\n";
	for (size_t i = 0; i < trajectory.size(); ++i) {
		double t = i * dt;
	cout << setw(10) << t << "|" << setw(10) << trajectory[i].x<< "|" << setw(10) << trajectory[i].y<< "|" << setw(10) 
		<< trajectory[i].z << "\n";
	}
	return 0;
} { 5.0, 15.0, 8.0, 25.0, 2.0, 12.0, 9.0, 30.0 }

/*задача10*/
﻿#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;
struct Point {
    double x;
    double y;
};
class Rocket {
private:
    double x, y;
    double vx, vy;
public:
    Rocket(double x0, double y0, double vx0, double vy0)
        : x(x0), y(y0), vx(vx0), vy(vy0) {
    }
    void changeVelocity(double ax, double ay, double dt) {
        vx += ax * dt;
        vy += ay * dt;
    }
    void updatePosition(double dt) {
        x += vx * dt;
        y += vy * dt;
    }
    Point getPosition() const {
        return { x, y };
    }
};
int main() {
    setlocale(LC_ALL, "RU");
    vector<Rocket> squad;
    squad.reserve(5);
    squad.emplace_back(1000, 10, 0, 50);
    squad.emplace_back(900, 15, -5, 40);
    squad.emplace_back(1100, 5, 10, 60);
    squad.emplace_back(1050, 20, -10, 45);
    squad.emplace_back(950, 0, 5, 55);
    const double T = 10.0;
    const double dt = 1.0;
    const int n = 5;
    vector<vector<Point>> trajectories(n);
    for (double t = 0.0; t <= T; t += dt) {
        for (int i = 0; i < n; ++i) {
            trajectories[i].push_back(squad[i].getPosition());
            squad[i].changeVelocity(0.0, -9.8, dt);
            squad[i].updatePosition(dt);
        }
    }
    cout << fixed << setprecision(2);
    cout << "Конечные положения ракет после " << T << " секунд:\n";
    for (int i = 0; i < n; ++i) {
        Point final_pos = squad[i].getPosition();
        cout << "Ракета " << i + 1 << ": x = " << final_pos.x
            << ", y = " << final_pos.y << "\n";
    }
    return 0;
}

/*задача11*/
﻿#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;
int main() {
    setlocale(LC_ALL, "RU");
    const double v0 = 50.0;
    const double g = 9.8;
    const double dt = 1.0;
    vector<double> times;
    vector<double> heights;
    for (double t = 0.0; ; t += dt) {
        double h = v0 * t - 0.5 * g * t * t;
        times.push_back(t);
        heights.push_back(h);
        if (h < 0.0) break;
    }
    auto max_it = max_element(heights.begin(), heights.end());
    double max_h = *max_it;
    size_t idx = distance(heights.begin(), max_it);
    double t_max = times[idx];
    cout << fixed << setprecision(2);
    cout << "Максимальная высота: " << max_h << " м\n";
    cout << "Достигнута в момент: t = " << t_max << " с\n";
    cout << "Индекс: " << idx << "\n";
    return 0;
}

/*задача13*/
﻿#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    setlocale(LC_ALL, "RU");
    vector<double> temp = { 150.0, 180.0, -150.0, 250.0, 170.0, 160.0, -50.0, 300.0 };
    cout << "До очистки: ";
    for (double t : temp) cout << t << " ";
    cout << "\n";
    auto new_end = remove_if(temp.begin(), temp.end(), [](double t) {
        return t < -100.0 || t > 200.0;  
        });
    temp.erase(new_end, temp.end());
    cout << "После очистки: ";
    for (double t : temp) cout << t << " ";
    cout << "\n";
    return 0;
}
