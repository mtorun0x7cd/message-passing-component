#pragma once

#include <utility>
#include "Message.h"
#include "Channel.h"
#include "connectUnit.h"

class Channel;
class ConnectUnit;

// DIR S2
class Receiver
{
public:
   // Konstruktor
   Receiver(int id, Channel *channel);
   // Konstruktor mit shared pointer
   Receiver(int id, std::shared_ptr<Channel> channel);
   // Destruktor
   ~Receiver();
   // getter ID
   int getId();
   // Channel-Proxyfunktionen
   Message getMessage();
   Message getMessageSync();
   // Transformation der Nachricht in gewünschtes Nachrichtenformat
   std::string transformMessageToString(Message message);
   std::vector<char> transformMessageToChar(std::string stringMessage);
   std::vector<int> transformMessageToInt(std::vector<char> charMessage);
   // Kanal löschen
   int deleteChannel(ConnectUnit *connectUnit);

private:
   int id;
   std::shared_ptr<Channel> channel{nullptr};
};
