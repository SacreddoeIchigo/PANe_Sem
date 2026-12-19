/*задача1*/
﻿#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>
using namespace std;
struct TrajectoryPoint {
    double x, y, z;   
    double speed;     
    double time;     
};
class TrajectoryLogger {
private:
    string filename;
    vector<TrajectoryPoint> points;
public:
    TrajectoryLogger(const string& fname) : filename(fname) {}
    void addPoint(double x, double y, double z,
        double speed, double time) {
        points.push_back({ x, y, z, speed, time });
    }
    bool saveToCSV() {
        ofstream fout(filename);
        if (!fout.is_open()) {
            cerr << "Ошибка открытия файла для записи!\n";
            return false;
        }
        fout << "time,x,y,z,speed\n";
        fout << fixed << setprecision(1);
        for (const auto& p : points) {
            fout << p.time << "," << p.x << "," << p.y << ","<< p.z << "," << p.speed << "\n";
        }
        fout.close();
        return fout.good();
    }
    bool loadFromCSV() {
        ifstream fin(filename);
        if (!fin.is_open()) {
            cerr << "Ошибка открытия файла для чтения!\n";
            return false;
        }
        string header;
        getline(fin, header);
        points.clear();
        string line;
        while (std::getline(fin, line)) {
            stringstream ss(line);   
            std::string val;
            TrajectoryPoint p; 
            getline(ss, val, ','); p.time = stod(val);
            getline(ss, val, ','); p.x = stod(val);
            getline(ss, val, ','); p.y = stod(val);
            getline(ss, val, ','); p.z = stod(val);
            getline(ss, val, ','); p.speed = stod(val);
            points.push_back(p);
        }
        fin.close();
        return true;
    }
    double calculateTotalDistance() {
        double dist = 0.0;
        for (size_t i = 1; i < points.size(); ++i) {
            double dx = points[i].x - points[i - 1].x;
            double dy = points[i].y - points[i - 1].y;
            double dz = points[i].z - points[i - 1].z;
            dist += sqrt(dx * dx + dy * dy + dz * dz);
        }
        return dist;
    }
    double findMaxSpeed() {
        double maxV = 0.0;
        for (const auto& p : points)
            if (p.speed > maxV) maxV = p.speed;
        return maxV;
    }
    void printStatistics() {
        cout << "Всего точек: " << points.size() << "\n";
        cout << "Общее расстояние: " << calculateTotalDistance() << " м\n";
        cout << "Максимальная скорость: "<< findMaxSpeed() << " м/с\n";
    }
};
int main() {
    setlocale(LC_ALL, "RU");
    TrajectoryLogger logger("trajectory.csv");
    logger.addPoint(10.5, 20.3, 100.0, 25.0, 0.0);
    logger.addPoint(15.2, 25.1, 105.0, 27.5, 1.5);
    logger.addPoint(20.8, 30.7, 110.0, 30.0, 3.0);
    if (logger.saveToCSV())
       cout << "Траектория сохранена в trajectory.csv\n";
    if (logger.loadFromCSV())
        logger.printStatistics();
    return 0;
}

/*задача3*/
﻿#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;
struct TelemetryData {
    double time;
    double altitude;
    double speed;
    double heading;
    double fuel;
};
class TelemetryLogger {
private:
    vector<TelemetryData> buffer;
    string baseFilename;
    int fileIndex;
    size_t maxRecordsPerFile;
    string getFilename(int index) {
        string idx = to_string(index);
        while (idx.length() < 3) idx = "0" + idx;
        return baseFilename + "_" + idx + ".bin";
    }
    void writeBufferToFile() {
        if (buffer.empty()) return;
        string filename = getFilename(fileIndex);
        ofstream fout(filename, ios::binary);
        if (!fout.is_open()) {
            cerr << "Ошибка открытия файла для записи!\n";
            return;
        }
        fout.write(reinterpret_cast<const char*>(buffer.data()),
            buffer.size() * sizeof(TelemetryData));
        fout.close();
        cout << "Ротация: сохранено " << buffer.size()
            << " записей в " << filename << "\n";
        fileIndex++;
        buffer.clear();
    }
public:
    TelemetryLogger(const string& baseName, size_t maxRec = 100)
        : baseFilename(baseName), fileIndex(1), maxRecordsPerFile(maxRec) {
    }
    bool logData(double time, double altitude, double speed,
        double heading, double fuel) {
        buffer.push_back({ time, altitude, speed, heading, fuel });
        rotateFileIfNeeded();
        return true;
    }
    void rotateFileIfNeeded() {
        if (buffer.size() >= maxRecordsPerFile) {
            writeBufferToFile();
        }
    }
    vector<TelemetryData> readLogFile(const string& filename) {
        ifstream fin(filename, ios::binary);
        if (!fin.is_open()) {
            cerr << "Ошибка открытия файла для чтения!\n";
            return {};
        }
        fin.seekg(0, ios::end);
        streamsize size = fin.tellg();
        fin.seekg(0, ios::beg);
        size_t count = size / sizeof(TelemetryData);
        vector<TelemetryData> data(count);
        fin.read(reinterpret_cast<char*>(data.data()), size);
        fin.close();
        return data;
    }
    void printLogSummary() {
        string filename = getFilename(1);
        auto data = readLogFile(filename);
        if (data.empty()) {
            cout << "Файл " << filename << " пуст или не найден.\n";
            return;
        }
        double maxAlt = data[0].altitude;
        for (const auto& d : data) {
            if (d.altitude > maxAlt) maxAlt = d.altitude;
        }
        cout << "\nСводка по " << filename << ":\n";
        cout << "Всего записей: " << data.size() << "\n";
        cout << "Максимальная высота: " << maxAlt << " м\n";
    }
    ~TelemetryLogger() {
        writeBufferToFile();
    }
};
int main() {
    setlocale(LC_ALL, "RU");
    TelemetryLogger logger("telemetry", 2);
    logger.logData(0.0, 100.0, 25.0, 45.0, 80.0);
    logger.logData(1.0, 105.0, 27.0, 46.0, 79.5);
    logger.logData(2.0, 110.0, 29.0, 47.0, 79.0);
    logger.printLogSummary();
    auto data = logger.readLogFile("telemetry_001.bin");
    cout << "\nДанные из telemetry_001.bin:\n";
    for (const auto& d : data) {
        cout << "Time: " << d.time << ", Alt: " << d.altitude
            << ", Speed: " << d.speed << ", Head: " << d.heading
            << ", Fuel: " << d.fuel << "\n";
    }
    return 0;
}

/*задача4*/
﻿#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <cctype>
using namespace std;
double myStod(const string& s) {
    double result = 0.0;
    double sign = 1.0;
    size_t i = 0;
    if (i < s.size() && s[i] == '-') { sign = -1.0; i++; }
    else if (i < s.size() && s[i] == '+') { i++; }
    while (i < s.size() && isdigit((unsigned char)s[i])) {
        result = result * 10 + (s[i] - '0');
        i++;
    }
    if (i < s.size() && s[i] == '.') {
        i++;
        double frac = 0.1;
        while (i < s.size() && isdigit((unsigned char)s[i])) {
            result += (s[i] - '0') * frac;
            frac *= 0.1;
            i++;
        }
    }
    return result * sign;
}
struct Waypoint {
    int id = 0;
    double x = 0.0, y = 0.0, z = 0.0;
    double speed = 0.0;
    string description;
};
class WaypointManager {
private:
    vector<Waypoint> waypoints;
    string filename;
    size_t currentIndex;
public:
    WaypointManager(const string& fname) : filename(fname), currentIndex(0) {}
    void addWaypoint(int id, double x, double y, double z,
        double speed, const string& desc) {
        waypoints.push_back({ id, x, y, z, speed, desc });
    }
    bool saveRoute() {
        ofstream fout(filename);
        if (!fout.is_open()) {
            cerr << "Ошибка открытия файла для записи!\n";
            return false;
        }
        for (const auto& w : waypoints) {
            fout << w.id << "," << w.x << "," << w.y << ","
                << w.z << "," << w.speed << "," << w.description << "\n";
        }
        fout.close();
        return true;
    }
    bool loadRoute() {
        ifstream fin(filename);
        if (!fin.is_open()) {
            cerr << "Ошибка открытия файла для чтения!\n";
            return false;
        }
        waypoints.clear();
        currentIndex = 0;
        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string val;
            Waypoint w;
            getline(ss, val, ','); w.id = stoi(val);
            getline(ss, val, ','); w.x = myStod(val);
            getline(ss, val, ','); w.y = myStod(val);
            getline(ss, val, ','); w.z = myStod(val);
            getline(ss, val, ','); w.speed = myStod(val);
            getline(ss, val, ','); w.description = val;
            waypoints.push_back(w);
        }
        fin.close();
        return true;
    }
    double calculateTotalDistance() {
        double dist = 0.0;
        for (size_t i = 1; i < waypoints.size(); i++) {
            double dx = waypoints[i].x - waypoints[i - 1].x;
            double dy = waypoints[i].y - waypoints[i - 1].y;
            double dz = waypoints[i].z - waypoints[i - 1].z;
            dist += sqrt(dx * dx + dy * dy + dz * dz);
        }
        return dist;
    }
    Waypoint getNextWaypoint() {
        if (currentIndex < waypoints.size()) {
            return waypoints[currentIndex];
        }
        return { -1, 0.0, 0.0, 0.0, 0.0, "End" };
    }
    bool checkWaypointReached(double x, double y, double z, double threshold = 5.0) {
        if (currentIndex >= waypoints.size()) return false;
        const Waypoint& w = waypoints[currentIndex];
        double dx = w.x - x;
        double dy = w.y - y;
        double dz = w.z - z;
        double dist = sqrt(dx * dx + dy * dy + dz * dz);
        if (dist <= threshold) {
            cout << "Достигнута точка: " << w.description << "\n";
            currentIndex++;
            return true;
        }
        return false;
    }
    void printRoute() {
        cout << "Маршрут загружен: " << waypoints.size() << " точек\n";
        cout << "Общее расстояние: " << calculateTotalDistance() << " метров\n";
        if (!waypoints.empty()) {
            cout << "Текущая точка: " << waypoints[0].description<< " (" << waypoints[0].x << ", " << waypoints[0].y
                << ", " << waypoints[0].z << ")\n";
        }
        if (waypoints.size() > 1) {
            cout << "Следующая точка: " << waypoints[1].description
                << " (" << waypoints[1].x << ", " << waypoints[1].y
                << ", " << waypoints[1].z << ")\n";
        }
    }
};
int main() {
    setlocale(LC_ALL, "RU");
    WaypointManager manager("waypoints.txt");
    manager.addWaypoint(1, 0.0, 0.0, 100.0, 25.0, "Start");
    manager.addWaypoint(2, 100.0, 50.0, 150.0, 30.0, "CheckpointA");
    manager.addWaypoint(3, 200.0, 100.0, 200.0, 35.0, "CheckpointB");
    manager.saveRoute();
    cout << "Маршрут сохранён в waypoints.txt\n\n";
    manager.loadRoute();
    manager.printRoute();
    cout << "\nПроверка достижения точек:\n";
    cout << "Проверяем (0, 0, 100): " << (manager.checkWaypointReached(0.0, 0.0, 100.0) ? "да" : "нет") << "\n";
    cout << "Проверяем (50, 25, 125): " << (manager.checkWaypointReached(50.0, 25.0, 125.0) ? "да" : "нет") << "\n";
    cout << "Проверяем (100, 50, 150): " << (manager.checkWaypointReached(100.0, 50.0, 150.0) ? "да" : "нет") << "\n";
    return 0;
}

/*задача5*/
﻿#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
using namespace std;
struct ValidationRule {
    double min_val;
    double max_val;
};
class DataValidator {
private:
    map<string, ValidationRule> rules;
    vector<string> errors;
    int totalChecks = 0;
    int passedChecks = 0;
public:
    void addValidationRule(const string& field, double min_val, double max_val) {
        rules[field] = { min_val, max_val };
    }
    bool validateCoordinates(double x, double y, double z) {
        totalChecks++;
        bool isValid = true;
        if (rules.count("z") && z > rules["z"].max_val) {
            errors.push_back("Координаты: ОШИБКА - высота " +
                to_string(z) + " превышает максимум " + to_string(rules["z"].max_val));
            isValid = false;
        }
        if (isValid) passedChecks++;
        return isValid;
    }
    bool validateSpeed(double speed) {
        totalChecks++;
        bool isValid = true;
        if (rules.count("speed") && speed > rules["speed"].max_val) {
            errors.push_back("Скорость: ОШИБКА - скорость " +
                to_string(speed) + " превышает максимум " + to_string(rules["speed"].max_val));
            isValid = false;
        }
        if (isValid) passedChecks++;
        return isValid;
    }
    bool validateAcceleration(double acceleration) {
        totalChecks++;
        bool isValid = true;
        if (rules.count("accel") && acceleration > rules["accel"].max_val) {
            errors.push_back("Ускорение: ОШИБКА - ускорение " +
                to_string(acceleration) + " превышает максимум " + to_string(rules["accel"].max_val));
            isValid = false;
        }
        if (isValid) passedChecks++;
        return isValid;
    }
    double getValidationScore() {
        if (totalChecks == 0) return 0.0;
        return 100.0 * passedChecks / totalChecks;
    }
    void generateValidationReport() {
        ofstream fout("validation_report.txt");
        if (!fout.is_open()) {
            cerr << "Ошибка создания отчета!\n";
            return;
        }
        fout << "Отчет валидации:\n";
        for (const auto& err : errors) {
            fout << err << "\n";
        }
        fout << "Общий результат: " << getValidationScore() << "% данных валидны\n";
        fout.close();
        cout << "Отчет сохранен в validation_report.txt\n";
    }
};
int main() {
    setlocale(LC_ALL, "RU");
    DataValidator validator;
    validator.addValidationRule("z", 0.0, 5000.0);
    validator.addValidationRule("speed", 0.0, 300.0);
    validator.addValidationRule("accel", 0.0, 20.0);
    validator.validateCoordinates(5000.5, 3000.2, 10000.0);
    validator.validateSpeed(350.0);
    validator.validateAcceleration(25.0);
    validator.generateValidationReport();
    return 0;
}
