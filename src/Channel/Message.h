#pragma once

#include <string>
#include <chrono>

// using time = std::chrono::time_point<std::chrono::system_clock>;

class Message
{
public:
   // Status Message Konstruktor
   Message(int status = -1);
   // Konstruktor
   Message(std::string value, std::chrono::time_point<std::chrono::system_clock> timestamp, int status = 0);
   // Destruktor
   ~Message(void);

   // getter
   std::string getValue() const;
   std::chrono::time_point<std::chrono::system_clock> getTimestamp() const;
   int getStatus() const;

   // setter
   void setValue(std::string message);
   void setTimestamp(std::chrono::time_point<std::chrono::system_clock> timestamp);
   void setStatus(int status);

private:
   // Nachrichtenwert
   std::string value{};
   // Zeitstempel
   std::chrono::time_point<std::chrono::system_clock> timestamp{};
   //-3: Zerstörungsanfrage liegt vor
   //-2: nicht autorisiert
   //-1: queue voll
   // 0: OK
   //>0: Anzahl Charaktere/Bytes abgeschnitten
   int status{};
};