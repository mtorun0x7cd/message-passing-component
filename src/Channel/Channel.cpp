#include "Channel.h"
#include <utility>
#include "Logger.h"
#include "MessageQueue.h"
#include "Receiver.h"
#include "connectUnit.h"

/**
 * @function Channel Konstruktor
 * @brief    Es wird ein Kanal mit Messagequeue und Logger erstellt
 * @param    int id, int slotLen, std::size_t slotCount, int loggerSize, ConnectUnit* connectUnit
 * @return   void
 */
// Channel::Channel(int id, int slotLen, std::size_t slotCount, int loggerSize, ConnectUnit *connectUnit)
    Channel::Channel(int id, int slotLen, std::size_t slotCount, int loggerSize) // ConnectUnit über Klasse statt Objekt?
    : id{id},
      queue{std::make_unique<MessageQueue>(slotLen, slotCount)},
      logger{std::make_unique<Logger>(loggerSize, id)}
{
}

/*
Default Destruktor
*/
Channel::~Channel() = default;

/**
  * @function sendMessage
  * @brief    Es wird eine Nachricht in der Queue gespeichert, falls noch nicht alle Slots belegt sind.
              Das Ereignis wird im Logger vermerkt.
  * @param    string messageString
  * @return   int: 0 --> komplette Nachricht gespeichert,
                   n --> Nachricht auf n Bytes gekürzt,
                  -1 --> Message Queue ist voll (Nachricht nicht gespeichert)
                  -3 --> Zerstörungsanfrage liegt vor
  */
int Channel::sendMessage(std::string messageString)
{
   auto timestamp{std::chrono::system_clock::now()};
   // DIR S5b
   if (toBeDeleted)
   {
      logger.get()->storeLog("", timestamp, "Sender - Channel marked for deletion.");
      return -3;
   }

   Message message{messageString, timestamp};

   std::lock_guard<std::mutex> guard(lock);
   int status = queue->push(message);
   cv.notify_all();
   switch (status)
   {
   case -1:
      logger.get()->storeLog("", timestamp, "Sender - Message Queue is full.");
      break;
   case 0:
      logger.get()->storeLog(messageString, timestamp, "Sender - Ok");
      break;
   default:
      logger.get()->storeLog(queue->front().getValue(), timestamp, "Sender - Massage was shortened.");
   }

   return status;
}

/**
  * @brief    Es wird eine Nachricht aus der Queue an den Empfänger übergeben, falls dieser authorisiert ist
              und Nachrichten gespeichert wurden. Das Ereignis wird im Logger vermerkt.
  * @param    receiver autorisiert für den Nachrichtenempfang
  * @return   Message
  */
Message Channel::getMessage(Receiver *receiver)
{
   auto timestamp{std::chrono::system_clock::now()};

   if (receiver->getId() != receiverId)
   {
      logger.get()->storeLog("", timestamp, "Recv - Not authorized.");
      return Message(-2);
   }

   if (isEmpty())
   {
      if (toBeDeleted)
      {
         logger.get()->storeLog("", timestamp, "Recv - Empty. To be Deleted.");
         return Message(-3);
      }

      logger.get()->storeLog("", timestamp, "Recv - Empty.");
      return Message(-1);
   }

   const std::lock_guard<std::mutex> guard(lock);
   Message message = queue->front();
   queue->pop();
   logger.get()->storeLog(message.getValue(), timestamp, "Recv - Ok.");
   return message;
}

/**
  * @brief    Es wird eine Nachricht aus der Queue an den Empfänger übergeben, falls dieser authorisiert ist
              und Nachrichten gespeichert wurden. Falls die Queue leer ist, wird auf eine Nachricht gewartet.
              Das Ereignis wird im Logger vermerkt.
  * @param    receiver autorisiert für den Nachrichtenempfang
  * @return   Message
  */

Message Channel::getMessageSync(Receiver *receiver)
{
   auto timestamp{std::chrono::system_clock::now()};

   if (receiver->getId() != receiverId)
   {
      logger.get()->storeLog("", timestamp, "Recv - Not authorized.");
      return Message(-2);
   }

   std::unique_lock<std::mutex> guard(lock);

   while (isEmpty())
   {
      if (toBeDeleted)
      {
         logger.get()->storeLog("", timestamp, "Recv - Empty. To be Deleted.");
         return Message(-3);
      }
      logger.get()->storeLog("", timestamp, "Recv - Waiting.");
      cv.wait(guard);
   }

   Message message = queue->front();
   queue->pop();
   logger.get()->storeLog(message.getValue(), timestamp, "Recv - Ok.");
   return message;
}

/**
 * @function isEmpty
 * @brief    Es wird überprüft, ob die Messagequeue leer ist.
 * @param    void
 * @return   bool
 */
bool Channel::isEmpty() const
{
   return queue->isEmpty();
}

/*
Die Empfänger Id speichern, damit Nachrichten
empfangen werden dürfen.
*/

/**
  * @function registerReceiver
  * @brief    Ein gütliger Empfänger wird für den Kanal registriert.
  * @param    Receiver * receiver
  * @return   int: 0 --> Empfänger registriert
                   -1 --> Empfänger ungültig
  */
int Channel::registerReceiver(Receiver *receiver)
{
   if (receiverId != -1)
      return -1;
   receiverId = receiver->getId();
   return 0;
}

/*
Markiere diesen Channel zur Zerstörung.
*/

/**
 * @function deleteChannelRequest
 * @brief    Es wird eine interne Flag gesetzt, um zu signalisieren, dass eine Zerstörungsanfrage vorliegt.
 * @param    void
 * @return   void
 */
// void Channel::deleteChannelRequest()
// {
//    toBeDeleted = true;
//    auto timestamp{std::chrono::system_clock::now()};
//    logger->storeLog("", timestamp, "Deletion request send.");
// }

/**
 * @function deleteChannel
 * @brief    Es wird der Kanal über Methoden der connectUnit gelöscht.
 * @param    receiver der autorisiert ist, den Kanal zu löschen
 * @return   status 0 (success), -1 (error)
 */
int Channel::deleteChannel(Receiver *receiver, ConnectUnit *connectUnit)
{
   auto timestamp{std::chrono::system_clock::now()};
   if (receiver->getId() != receiverId)
   {
      logger.get()->storeLog("", timestamp, "Recv - Not authorized to delete.");
      return -1;
   }
   toBeDeleted = true;
   connectUnit->deleteChannel(this->id);
   logger->storeLog("", timestamp, "Deletion request send.");
   return 0;
}

/**
 * @function getID
 * @brief    Es wird die ID des Kanals wiedergegeben.
 * @param    void
 * @return   int
 */
int Channel::getID()
{
   return id;
}
