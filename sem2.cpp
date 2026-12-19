/*задача1*/
 #include <iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "RU");
	double S, V, ro, CL;
	cout << "Введите площадь крыла S (м^2):";
	cin >> S;
	cout << "Введите скорость полета  V (м/с):";
	cin >> V;
	cout << "Введите плотность воздуха ro (кг/м^3):";
	cin >> ro;
	cout << "Введите коэффициент подъёмной силы CL :";
	cin >> CL;
	double L = 0.5 * ro * V * V * S * CL;
	cout << " Подъёмная сила L = " << L << " Н " << endl;
	return 0;
}

/*задача2*/
﻿#include <iostream>
using namespace std;
double resistance(double ro, double V, double S, double CD) {
    double L = 0.5 * ro * V * V * S * CD;
    return L;
}
int main() {
    setlocale(LC_ALL, "RU");
    double ro, V, S, CD;
    cout << "Введите плотность воздуха ro (кг/м^3): ";
    cin >> ro;
    cout << "Введите скорость полета V (м/с): ";
    cin >> V;
    cout << "Введите площадь крыла S (м^2): ";
    cin >> S;
    cout << "Введите коэффициент сопротивления CD: ";
    cin >> CD;
    double L = resistance(ro, V, S, CD);
    cout << endl;
    cout << "Аэродинамическое сопротивление L = " << L << " Н" << endl;
    return 0;
}

/*задача3*/
﻿#include <iostream>
using namespace std;
int main() {
    setlocale(LC_ALL, "RU");
    const double g = 9.81;
    double m, L, D, T;
    cout << "Введите массу самолета m (кг): ";
    cin >> m;
    cout << "Введите подъемную силу L (Н): ";
    cin >> L;
    cout << "Введите силу сопротивления D (Н): ";
    cin >> D;
    cout << "Введите тягу двигателя T (Н): ";
    cin >> T;
    double a = (T - D) / m;
    double ay = (L - m * g) / m;
    cout << endl;
    cout << "Горизонтальное ускорение a = " << a << " м/с^2" << endl;
    cout << "Вертикальное ускорение ay = " << ay << " м/с^2" << endl;
    return 0;
}

/*задача7*/
﻿#include <iostream>
using namespace std;
int main() {
    setlocale(LC_ALL, "RU");
    double m, T, L, D;
    cout << "Введите массу самолета m (кг): ";
    cin >> m;
    cout << "Введите тягу двигателя T (Н): ";
    cin >> T;
    cout << "Введите подъемную силу L (Н): ";
    cin >> L;
    cout << "Введите силу сопротивления D (Н): ";
    cin >> D;
    double a = (T - D) / m;
    cout << "\nГоризонтальное ускорение a = " << a << " м/с^2" << endl;
    cout << "Определен режим полета: ";
    if (a > 0.5) {
        cout << "набор высоты " << endl;
    }
    else if (a >= 0.0 && a <= 0.5) {
        cout << "горизонтальный полет " << endl;
    }
    else {
        cout << "снижение" << endl;
    }
    return 0;
}

/*задача8*/
﻿#include <iostream>
#include <cmath>
using namespace std;
struct Aircraft {
    double m;
    double T;
    double CL;
    double CD;
    double time; 
};
int main() {
    setlocale(LC_ALL, "RU");
    const double rho = 1.225;
    const double V = 100.0;
    const double S = 30.0;
    const double g = 9.81;
    double h;
    cout << "Введите высоту для набора h (м): ";
    cin >> h;  
    Aircraft fleet[3] = {
        {10000, 50000, 1.2, 0.02, 0},
        {15000, 70000, 1.1, 0.03, 0},
        {8000,  40000, 1.3, 0.025, 0}
    };
    for (int i = 0; i < 3; i++) {
        double L = 0.5 * rho * V * V * S * fleet[i].CL;
        double D = 0.5 * rho * V * V * S * fleet[i].CD;
        double ay = (L - fleet[i].m * g) / fleet[i].m;
        if (ay > 0) {
            fleet[i].time = sqrt(2 * h / ay);
        }
        else {
            fleet[i].time = 1e9; 
        }
    }
    for (int i = 0; i < 2; i++) {           
        for (int j = 0; j < 2 - i; j++) {    
            if (fleet[j].time > fleet[j + 1].time) {  
                Aircraft temp = fleet[j];       
                fleet[j] = fleet[j + 1];        
                fleet[j + 1] = temp;            
            }
        }
    }
    cout << "\n Рейтинг самолетов \n";
    for (int i = 0; i < 3; i++) {
        cout << "Место " << i + 1 << ": Самолет с массой " << fleet[i].m
            << " кг. Время набора высоты: " << fleet[i].time << " с\n";
    }
    return 0;
}

/*задача10*/
﻿#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
int main() {
    setlocale(LC_ALL, "RU");
    double m, S, CL, CD, h;
   ;
    cout << "Введите массу самолета m (кг): ";
    cin >> m;
    cout << "Введите площадь крыла S (м^2): ";
    cin >> S;
    cout << "Введите коэффициент подъемной силы CL: ";
    cin >> CL;
    cout << "Введите коэффициент сопротивления CD: ";
    cin >> CD;
    cout << "Введите целевую высоту h (м): ";
    cin >> h; 
    double Tmin, Tmax, dT;
    cout << "\nВведите минимальную тягу Tmin (Н): ";
    cin >> Tmin;
    cout << "Введите максимальную тягу Tmax (Н): ";
    cin >> Tmax;
    cout << "Введите шаг изменения тяги dT (Н): ";
    cin >> dT;
    const double ro = 1.225;
    const double V = 100.0;
    const double g = 9.81;
    double L = 0.5 * ro * V * V * S * CL;
    double D = 0.5 * ro * V * V * S * CD;
    double bestT = Tmin;      
    double minTime = 1e9;    
    cout << fixed << setprecision(2);
    cout << "\n| " << setw(10) << "Тяга T" << " | "
        << setw(12) << "Ускор. ay" << " | "
        << setw(10) << "Время t" << " |\n";
    for (double T = Tmin; T <= Tmax; T += dT) {
        double ay = (L + T - m * g) / m;
        cout << "| " << setw(10) << T << " | "
            << setw(12) << ay << " | ";
        if (ay > 0) {
            double t = sqrt(2 * h / ay);
            cout << setw(10) << t << " |\n";
            if (t < minTime) {
                minTime = t;
                bestT = T;
            }
        }
        else {
            cout << setw(10) << "---" << " |\n";
        }
    }
    cout << " Результат:\n";
    if (minTime < 1e9) {
        cout << "Оптимальная тяга: " << bestT << " Н\n";
        cout << "Минимальное время набора высоты " << h << " м: " << minTime << " с\n";
    }
    else {
        cout << "Ни одно значение тяги из заданного диапазона не позволяет набрать высоту.\n";
    }
    return 0;
}
