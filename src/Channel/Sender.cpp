#include <utility>
#include "Sender.h"
#include "Message.h"
#include "Channel.h"

/**
 * @brief   Auf Senderfunktionen beschränkter Proxy für den Channel.
 * @param   channel  Pointer zum Channel, um die Funktionen aufrufen zu können.
 * @return  Sender Objekt
 */
Sender::Sender(Channel *channel)
    : channel{std::shared_ptr<Channel>(channel)}
{}

/**
 * @brief   Auf Senderfunktionen beschränkter Proxy für den Channel.
 * @param   channel  Shared Pointer zum Channel, um die Funktionen aufrufen zu können.
 * @return  status 0 (success), -1 (error)
 */
Sender::Sender(std::shared_ptr<Channel> channel)
    : channel{channel}
{
}

// Destruktor
Sender::~Sender() = default;

/**
 * Rufe die sendMessage Funktion des Channels auf
 * und übergib die Message.
 */
/**
 * @brief   Rufe die sendMessage Funktion des Channels auf und übergib die Message.
 * @param   message  Nachricht zu versenden
 * @return  Status
 */
int Sender::sendMessage(std::string message)
{
    int status{-3}; // Zerstörungsanfrage liegt vor bzw. Channel zerstört
    if (channel != nullptr)
    {
        status = channel->sendMessage(message);
        if (status == -3)
        {
            channel = nullptr;
        }
    }
    return status;
}
