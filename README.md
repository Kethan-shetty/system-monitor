# System Log Analyzer & Health Monitor

A lightweight Linux-based monitoring tool built in C++ that:

- Parses log files and counts INFO, WARNING, ERROR
- Monitors CPU usage using /proc/stat
- Monitors Memory usage using /proc/meminfo
- Reads system load from /proc/loadavg
- Generates alerts based on thresholds

## Technologies Used

- C++
- Linux (WSL2)
- /proc filesystem
- g++

## How to Build

```bash
g++ src/main.cpp src/log_parser.cpp src/system_monitor.cpp -o monitor
