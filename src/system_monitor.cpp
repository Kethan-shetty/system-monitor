#include "system_monitor.h"
#include <fstream>
#include <sstream>
#include <string>
#include <thread>
#include <chrono>

double SystemMonitor::getCPUUsage() {
    std::ifstream file("/proc/stat");
    std::string line;
    std::getline(file, line);

    std::istringstream ss(line);
    std::string cpu;
    long user, nice, system, idle, iowait, irq, softirq, steal;

    ss >> cpu >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;

    long idle1 = idle + iowait;
    long total1 = user + nice + system + idle + iowait + irq + softirq + steal;

    file.close();

    std::this_thread::sleep_for(std::chrono::seconds(1));

    file.open("/proc/stat");
    std::getline(file, line);
    ss.clear();
    ss.str(line);

    ss >> cpu >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;

    long idle2 = idle + iowait;
    long total2 = user + nice + system + idle + iowait + irq + softirq + steal;

    file.close();

    double cpuUsage = 100.0 * (1.0 - (double)(idle2 - idle1) / (total2 - total1));
    return cpuUsage;
}

double SystemMonitor::getMemoryUsage() {
    std::ifstream file("/proc/meminfo");
    std::string key;
    long value;
    std::string unit;

    long totalMem = 0;
    long freeMem = 0;

    while (file >> key >> value >> unit) {
        if (key == "MemTotal:")
            totalMem = value;
        else if (key == "MemAvailable:")
            freeMem = value;

        if (totalMem && freeMem)
            break;
    }

    file.close();

    double used = totalMem - freeMem;
    return (used / totalMem) * 100.0;
}

double SystemMonitor::getLoadAverage() {
    std::ifstream file("/proc/loadavg");
    double load;
    file >> load;
    file.close();
    return load;
}
