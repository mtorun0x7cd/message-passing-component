#include <mutex>
#include <chrono>
#include "MessageQueue.h"
#include "Message.h"
#include "utility"
#include "Logger.h"

using dtime = std::chrono::time_point<std::chrono::system_clock>;

/**
  * @function MessageQueue Konstruktor
  * @brief    Die Messagequeue wird über die Länge und Anzahl der Slots initialisiert
  * @param    int slotLen, size_t slotCount
  * @return   void
  */
MessageQueue::MessageQueue(int slotLen, std::size_t slotCount)

    : slotLen{slotLen == 0 ? -1 : slotLen},
      slotCount{slotCount}
{
}

/**
  * @function push
  * @brief    Ein neues Element vom Typ Message wird in die Messagequeue aufgenommen
  * @param    Message message
  * @return   int: Status von message oder -1 bei Fehlermeldung
  */
int MessageQueue::push(Message message)
{
   // DIR R1
   if (this->queue.size() > slotCount && slotCount != 0)
      return -1;

   auto originalLength = message.getValue().length();

   message.setValue(message.getValue().substr(0, slotLen));
   message.setStatus(originalLength - message.getValue().length());

   this->queue.push(message);

   return message.getStatus();
}

/**
  * @function front
  * @brief    Das erste Element aus der Queue wird ausgegeben.
  * @param    void
  * @return   Message
  */
Message MessageQueue::front()
{
   if (this->queue.empty())
      return Message();
   return this->queue.front();
}

/**
  * @function pop
  * @brief    Das erste Element aus der Queue wird gelöscht.
  * @param    void
  * @return   void
  */
void MessageQueue::pop()
{
   this->queue.pop();
}

/**
  * @function isEmpty
  * @brief    Es wird überprüft, ob die Queue leer ist.
  * @param    void
  * @return   bool
  */
bool MessageQueue::isEmpty()
{
   return this->queue.empty();
}
