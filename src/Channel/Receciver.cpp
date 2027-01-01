#include <utility>
#include "Receiver.h"
#include "Message.h"
#include "Channel.h"
#include "connectUnit.h"

/**
 * @function Receiver Konstruktor
 * @brief    Auf Receiver Funktionen beschränter Proxy für Channel.
 * @param    id zur Autorisierung beim Channel
 * @param    channel Pointer zum Channel für die Funktionen
 * @return   Receiver Objekt
 */
Receiver::Receiver(int id, Channel *channel)
    : id{id},
      channel{std::shared_ptr<Channel>(channel)}
{
    channel->registerReceiver(this);
}

/**
 * @function Receiver Konstruktor
 * @brief    Auf Receiver Funktionen beschränter Proxy für Channel.
 * @param    id zur Autorisierung beim Channel
 * @param    channel Shared Pointer zum Channel für die Funktionen
 * @return   Receiver Objekt
 */
Receiver::Receiver(int id, std::shared_ptr<Channel> channel)
    : id{id},
      channel{channel}
{
    channel->registerReceiver(this);
}

// Destruktor
Receiver::~Receiver() = default;

/**
 * @function getId
 * @brief    Getter für die Id
 * @return   Receiver-Id
 */
int Receiver::getId()
{
    return id;
}

/**
 * @function getMessage
 * @brief    Rufe die Channelfunktion getMessage mit diesem Objekt als Referenz auf
 * @return   Message Objekt
 */
Message Receiver::getMessage()
{
    Message message{-3}; // Zerstörungsanfrage liegt vor bzw. Channel zerstört
    if (channel == nullptr)
        return message;

    message = channel->getMessage(this);
    if (message.getStatus() == -3 && channel->isEmpty())
    {
        channel = nullptr;
    }

    return message;
}

/**
 * @function getMessageSync
 * @brief    Rufe die Channelfunktion getMessageSync mitdiesem Objekt als Referenz auf
 * @return   Message Objekt
 */
Message Receiver::getMessageSync()
{
    Message message{-3}; // Zerstörungsanfrage liegt vor bzw. Channel zerstört
    if (channel == nullptr)
        return message;

    message = channel->getMessageSync(this);
    if (message.getStatus() == -3 && channel->isEmpty())
    {
        channel = nullptr;
    }

    return message;
}

/**
 * @function deleteChannel
 * @brief    Es wird der Kanal über Methoden der connectUnit gelöscht.
 * @return   status 0 (success), -1 (error)
 */
int Receiver::deleteChannel(ConnectUnit *connectUnit)
{
    if (channel == nullptr)
        return -1;
    return channel->deleteChannel(this, connectUnit);
}

/**
 * @function transformMessageToString
 * @brief    Von der empfangenen Message wird nur die eigentliche Nachricht als String extrahiert.
 * param     Message message
 * @return   std::string
 */
std::string Receiver::transformMessageToString(Message message)
{
    return message.getValue();
}

/**
 * @function transformMessageToChar
 * @brief    Eine Nachricht im String-Format wird in einen Vector bestehend aus Charakters transformiert.
 * param     string stringMessage
 * @return   std::vector<char>
 */
std::vector<char> Receiver::transformMessageToChar(std::string stringMessage)
{
    std::vector<char> charMessage(stringMessage.begin(), stringMessage.end());
    return charMessage;
}

/**
 * @function transformMessageToInt
 * @brief    Eine Nachricht im Format eines char-Vectors wird in einen Vector bestehend aus Integer transformiert.
 * param     std::vector<char> charMessage
 * @return   std::vector<int>
 */
std::vector<int> Receiver::transformMessageToInt(std::vector<char> charMessage)
{
    std::vector<int> intMessage(charMessage.begin(), charMessage.end());
    return intMessage;
}
