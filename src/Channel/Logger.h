#pragma once

#include <vector>
#include <chrono>
#include <string>
#include <fstream>
#include <thread>
#include <mutex>
using namespace std;

class Logger
{
public:
    Logger(int capacity, int channelID);
    ~Logger();
    void storeLog(string message, chrono::time_point<chrono::system_clock> timestamp, string error);
    // Ein weiteres Element wird der Logdatei hinzugefügt
    void writeElementToLogFile();
    // Die Logdatei wird ganz neu geschrieben
    void writeLogFile();
    void deleteOldest();

private:
    int capacity;
    bool toBeDeleted{false};
    ofstream logFile;
    // Die Logliste besteht aus einzelnen Zeilen (Strings)
    vector<string> logList;
    string fileName;
    std::mutex lock;
};
