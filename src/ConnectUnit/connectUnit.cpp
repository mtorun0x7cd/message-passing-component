#include "ConnectUnit.h"
#include <iostream>
#include <unordered_map>
#include <mutex>
#include "InitUnit.h"
#include "AllHeader.h"

class InitUnit;

/**
 * @function acceptReceiver
 * @brief    Accept the receiver with the designated userID into a registry unordered_map
 * @param   userId
 * @return   receiver
 */

ConnectionSettingsReceiver *ConcreteAcceptor::acceptReceiver(int userId)
{
    try
    {
        if (receivers.find(userId) == receivers.end())
        {
            std::lock_guard<std::mutex> lock(mutex);
            auto receiver = new ConnectionSettingsReceiver(userId);
            receivers[userId] = receiver;
            return receiver;
        }
        else
            throw(userId);
    }
    catch (int userId)
    {
        std::cout << "RecvID already exists: " << userId << std::endl;
        return nullptr;
    }
}

/**
 * @function acceptReceiver
 * @brief    Accept the sender with the designated userID into a registry unordered_map
 * @param   userId
 * @return   sender
 */

ConnectionSettingsSender *ConcreteAcceptor::acceptSender(int userId)
{
    try
    {
        if (senders.find(userId) == senders.end())
        {
            std::lock_guard<std::mutex> lock(mutex);
            auto sender = new ConnectionSettingsSender(userId);
            senders[userId] = sender;
            return sender;
        }
        else
            throw(userId);
    }
    catch (int userId)
    {
        std::cout << "SenderID already exists: " << userId << std::endl;
        return nullptr;
    }
}

/**
 * @function deregisterReceiver
 * @brief    Deregister the receiver from the registry
 * @param   userId
 * @return   1 when successfull, 0 when unsuccessfull
 */

bool ConcreteAcceptor::deregisterReceiver(int userId)
{
    std::lock_guard<std::mutex> lock(mutex);
    auto it = receivers.find(userId);
    if (it != receivers.end())
    {
        delete it->second;
        receivers.erase(it);
        return true;
    }
    return false;
}

/**
 * @function deregisterSender
 * @brief    Deregister the sender from the registry
 * @param   userId
 * @return   1 when successfull, 0 when unsuccessfull
 */

bool ConcreteAcceptor::deregisterSender(int userId)
{
    std::lock_guard<std::mutex> lock(mutex);
    auto it = senders.find(userId);
    if (it != senders.end())
    {
        delete it->second;
        senders.erase(it);
        return true;
    }
    return false;
}

/**
 * @function connectSenderReceiver
 * @brief    Connector: Connect Sender, receiver and assigned to a channelID
 * @param   senderID, receiverID, channelID
 * @return   void
 */

bool ConcreteConnector::connectSenderReceiver(int senderID, int receiverID, int channelID)
{
    try{
        if(this->connect_Unit->channelPools.find(channelID) == this->connect_Unit->channelPools.end()){
            throw(channelID);
        }
        else{
            connectorList[channelID] = vector<int>(senderID, receiverID);
            return true;
        }
    }
    catch(int channelID){
        std::cout << "Channel  " << channelID <<" has not been initlalized, please init it first" << std::endl;
        return false;
    }
}

ConcreteConnector::ConcreteConnector(ConnectUnit *connect_Unit) { this->connect_Unit = connect_Unit; }


/**
 * @function registerReceiver
 * @brief   Register Receiver leads to acceptReceiver
 * @param   receiverID
 * @return  acceptReceiver
 */
ConnectionSettingsReceiver *ConnectUnit::registerReceiver(int receiverID)
{
    return acceptorConnector->acceptReceiver(nextUserId++);
}
/**
 * @function registerSender
 * @brief   Register Sender leads to acceptSender
 * @param   senderID
 * @return  acceptSender
 */

ConnectionSettingsSender *ConnectUnit::registerSender(int senderID)
{
    return acceptorConnector->acceptSender(nextUserId++);
}

bool ConnectUnit::deregisterReceiver(int channelID, int userId)
{
    return acceptorConnector->deregisterReceiver(userId);
}

bool ConnectUnit::deregisterSender(int channelID, int userId)
{
    return acceptorConnector->deregisterSender(userId);
}

/**
 * @function deleteChannel
 * @brief   Delete the designated Channel with the given ID
 * @param   channelID
 * @return  1 when successful, 0 when unsuccessful
 */

bool ConnectUnit::deleteChannel(int channelID)
{
    auto channel = channelPools.at(channelID);
    channel.reset();
//  delete &channel;
    auto key = channelPools.find(channelID);
    if (key != channelPools.end())
    {
        key->second.reset();
        channelPools.erase(key);
        return true;
    }
    return false;
}

/**
 * @function getNextUserID
 * @brief   get the next userID
 * @param
 * @return  int
 */
int ConnectUnit::getNextUserID()
{
    return nextUserId++;
}

/**
 * @function reconfigureChannel
 * @brief   Reconfigure the channel with the given ID
 * @param   channelId
 * @return  void
 */
void ConnectUnit::reconfigureChannel(int channelId)
{
    InitUnit *p;
    p = InitUnit::getInstance();
    p->reinitChannelById(channelId);
}
/**
 * @function reconfigureAllChannel
 * @brief   Reconfigure all channel
 * @param
 * @return  void
 */
void ConnectUnit::reconfigureAllChannel()
{
    InitUnit *p;
    p = InitUnit::getInstance();
    p->reinitAllChannel();
}

/**
 * @function addChanneltoPools
 * @brief   Add channel to the registry
 * @param   channelID, ChannelObj
 * @return  void
 */

void ConnectUnit::addChanneltoPools(int channelID, std::shared_ptr<Channel> (channel)){
    try{
        if(channelPools.find(channelID) == channelPools.end()){
            std::lock_guard<std::mutex> lock(mutex);
            channelPools[channelID] = channel;
            std::cout<<"Channel "<<channelID<<" has been added to the pool"<<std::endl;
        }
        else
            throw(channelID);
    }
    catch (int channelID)
    {
        std::cout << "ChannelID already exists: " << channelID << std::endl;
    }
}

std::shared_ptr<Channel> ConnectUnit::get_channel_by_id(int ChannelID) {
    return this->channelPools.at(ChannelID);
}

ConnectionSettingsReceiver *AcceptorConnector::acceptReceiver(int userId) { return nullptr; }

ConnectionSettingsSender *AcceptorConnector::acceptSender(int userId) { return nullptr; }

bool AcceptorConnector::deregisterReceiver(int userId) { return false; }

bool AcceptorConnector::deregisterSender(int userId) { return false; }
