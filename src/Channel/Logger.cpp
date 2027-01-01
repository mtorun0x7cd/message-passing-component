#include "Logger.h"

/**
  * @function Logger Konstruktor
  * @brief    Der Logger wird samt Logdatei (tex-Datei) erstellt.
  * @param    int capacity, int channelID
  * @return   void
  */
Logger::Logger(int capacity, int channelID)
{
    this->capacity = capacity;
    // Die entsprechende Log-Tetxdatei wird mit passender Bezeichnung erstellt
    this->fileName = "ChannelLogFile_" + to_string(channelID);
    logFile.open(this->fileName);
    logFile << string("Timestamp ______ message ____ error") << endl;
}

/**
  * @function Logger Destruktor
  * @brief    Der Logger wird gelöscht, indem auch die Logdatei geschlossen wird.
  * @param    void
  * @return   void
  */
Logger::~Logger()
{
    auto timestamp{std::chrono::system_clock::now()};
    logFile << to_string(timestamp.time_since_epoch().count()) + "__________" + "This Channel is deleted."<< endl;
    // Die Log-Textdatei wird geschlossen
    logFile.close();
}

/**
  * @function storeLog
  * @brief    Ein neues Logelement wird samt Zeitstempel, Nachricht und möglicher Fehlerkennzeichnung 
              abgespeichert und auf die Logdatei als neue Zeile geschrieben.
  * @param    string message, chrono::time_point<chrono::system_clock> timestamp, string error
  * @return   void
  */
void Logger::storeLog(string message, chrono::time_point<chrono::system_clock> timestamp, string error)
{
    const std::lock_guard<std::mutex> guard(lock);
    logList.push_back(to_string(timestamp.time_since_epoch().count()) + "______" + message + "____" + error);
    // Falls die Kapazität des Loggerliste überschritten wurde, wird das älteste Logelement gelöscht und die gesamte Textdatei erneuert
    if (logList.size() > capacity)
    {
        deleteOldest();
        logFile.close();
        logFile.open(fileName);
        writeLogFile();
    }
    else
    {
        writeElementToLogFile();
    }
}

/**
  * @function writeElementToLogFile
  * @brief    Das letzte (neueste) Element der Loglist wird als neue Zeile in die Logdatei geschrieben.
  * @param    void
  * @return   void
  */
void Logger::writeElementToLogFile()
{
    logFile << logList.back() << endl;
}

/**
  * @function writeLogFile
  * @brief    Das gesamte Logfile wird (neu) geschrieben basierend auf allen Elementen der Logliste. 
  * @param    void
  * @return   void
  */
void Logger::writeLogFile()
{
    vector<string>::iterator it;
    logFile << string("Timestamp ______ message ____ error") << endl;
    for (it = logList.begin(); it != logList.end(); it++)
    {
        logFile << *it << endl;
    }
}

/**
  * @function deleteOldest
  * @brief    Das älteste Eintrag der Logliste wird gelöscht.
  * @param    void
  * @return   void
  */
void Logger::deleteOldest()
{
    logList.erase(logList.begin());
}
