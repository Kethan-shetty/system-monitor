#include <iostream>
#include "log_parser.h"
#include "system_monitor.h"

int main() {
    LogParser parser;
    parser.parseLogFile("sample_logs/app.log");

    std::cout << "Log Summary:\n";
    std::cout << "INFO: " << parser.getInfoCount() << "\n";
    std::cout << "WARNING: " << parser.getWarningCount() << "\n";
    std::cout << "ERROR: " << parser.getErrorCount() << "\n\n";

    SystemMonitor monitor;

    double cpu = monitor.getCPUUsage();
    double memory = monitor.getMemoryUsage();
    double load = monitor.getLoadAverage();

    std::cout << "System Health:\n";
    std::cout << "CPU Usage: " << cpu << "%\n";
    std::cout << "Memory Usage: " << memory << "%\n";
    std::cout << "Load Average (1 min): " << load << "\n";
    
    std::cout << "\nAlerts:\n";

    if (cpu > 80.0)
        std::cout << "⚠ High CPU Usage!\n";

    if (memory > 75.0)
        std::cout << "⚠ High Memory Usage!\n";

    if (parser.getErrorCount() > 5)
        std::cout << "⚠ High Error Count in Logs!\n";

    if (cpu <= 80.0 && memory <= 75.0 && parser.getErrorCount() <= 5)
        std::cout << "System is Healthy.\n";
    return 0;
}
