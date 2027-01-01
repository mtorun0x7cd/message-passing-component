#pragma once

#include <queue>
#include <string>
#include <mutex>
#include <utility>
#include "Message.h"

class MessageQueue
{
public:
   // Konstruktor
   MessageQueue(int slotLen = -1, std::size_t slotCount = 0);
   // Destruktor
   // ~MessageQueue(void);
   // Nachricht der Queue hinzufügen (FIFO)
   int push(Message message);
   // Erste Nachricht der Queue lesen (FIFO)
   Message front();
   // Erste Nachricht löschen
   void pop();
   // Abfrage ob Queue leer
   bool isEmpty();

private:
   // Die Queue selbst
   std::queue<Message> queue{};
   // Erlaubte Anzahl an Bytes pro Element
   int slotLen{};
   // Erlaubte Anzahl an Elementen
   std::size_t slotCount{};
};
