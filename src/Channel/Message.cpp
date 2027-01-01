#include <mutex>
#include <chrono>
#include <string>
#include "Message.h"

/**
  * @function Empty Message Konsturktor
  * @brief    Message wird nur über den Status initialisiert.
  * @param    int status
  * @return   void
  */
Message::Message(int status)
    : status{status}
{
}

/**
  * @function Normaler Message Konsturktor
  * @brief    Message wird alle Attribute initialisiert
  * @param    string value, chrono::time_point<std::chrono::system_clock> timestamp, int status
  * @return   void
  */
Message::Message(std::string value, std::chrono::time_point<std::chrono::system_clock> timestamp, int status)
    : value{value}, timestamp{timestamp}, status{status}
{
}

// Destruktor
Message::~Message(void) = default;


/**
  * @function Einfache Getter-Methoden
  * @brief    
  * @param    void
  * @return   string value ODER chrono::time_point<std::chrono::system_clock> timestamp ODER int status
  */
std::string Message::getValue() const { return value; }
std::chrono::time_point<std::chrono::system_clock> Message::getTimestamp() const { return timestamp; }
int Message::getStatus() const { return status; }

/**
  * @function Einfache Setter-Methoden
  * @brief    
  * @param    string value ODER chrono::time_point<std::chrono::system_clock> timestamp ODER int status
  * @return   void
  */
void Message::setValue(std::string message)
{
    this->value = message;
};
void Message::setTimestamp(std::chrono::time_point<std::chrono::system_clock> timestamp)
{
    this->timestamp = timestamp;
};

void Message::setStatus(int status)
{
    this->status = status;
};
