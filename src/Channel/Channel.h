#pragma once

#include <queue>
#include <string>
#include <mutex>
#include <vector>
#include <utility>
#include <condition_variable>

#include "Receiver.h"
#include "Message.h"
#include "MessageQueue.h"
#include "Logger.h"
#include "connectUnit.h"

class Receiver;

class Channel
{
public:
   Channel(int id = -1, int slotLen = -1, std::size_t slotCount = 0, int loggerSize = 0);
   ~Channel();
   // Nachricht zum Speichern in der Queue
   int sendMessage(std::string message);
   // Aktives Lesen der Nachricht
   Message getMessage(Receiver *Receiver);
   // Passives Lesen deer Nachricht
   Message getMessageSync(Receiver *Receiver);
   // Queueabfrage ob leer
   bool isEmpty() const;
   // Receiver registrieren
   int registerReceiver(Receiver *Receiver);
   // Channel zur Zerstörung markieren
   int deleteChannel(Receiver *Receiver, ConnectUnit *connectUnit);
   int getID();
   // void registerSender(ChannelSender *sender);
   // void notifyDeletion();

private:
   // Channel-Id
   // S4b
   int id{-1};
   // Receiver-ID
   // S7a
   int receiverId{-1};
   // Pointer zur Queue
   // DIR S4a
   std::unique_ptr<MessageQueue> queue{};
   // Pointer zum Logger
   std::unique_ptr<Logger> logger{};
   // Mutex, da verschiedene Threads auf Queue zugreifen können
   std::mutex lock;
   // Zustandsvariable für passives Lesen der Nachricht notwendig
   // Gibt der Funktion getMessage Bescheid, dass eine neue Nachricht
   // der Queue hinzugefügt wurde
   std::condition_variable cv;
   // Ob Zerstörungsanfrage vorliegt
   bool toBeDeleted{false};
   // ConnectUnit *connectUnit;
};
