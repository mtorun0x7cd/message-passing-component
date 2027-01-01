#pragma once

#include <utility>
#include "Message.h"
#include "Channel.h"

class Channel;

// DIR S2
class Sender
{
public:
   // Konstruktor
   Sender(Channel *channel);
   // Konstruktor mit shared pointer
   Sender(std::shared_ptr<Channel> channel);
   // Desturktor
   ~Sender();
   // Channel-Proxyfunktion
   int sendMessage(std::string message);

private:
   std::shared_ptr<Channel> channel{nullptr};
};