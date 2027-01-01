#ifndef CONNECTUNIT_H
#define CONNECTUNIT_H

#include <iostream>
#include <unordered_map>
#include <mutex>
#include "InitUnit.h"
#include "AllHeader.h"
#include "Channel.h"


// Pattern used: Acceptor/Connector, Fabrik, Fassade <br>
// Acceptor: Sender und Empfanger in einem Registry registiert


class Channel;

class ConnectionSettingsReceiver {
public:
    int userId;

    ConnectionSettingsReceiver(int id) : userId(id) {}

};

class ConnectionSettingsSender {
public:
    int userId;
    ConnectionSettingsSender(int id) : userId(id) {}

};

class AcceptorConnector {
public:
    virtual ConnectionSettingsReceiver* acceptReceiver(int userId);
    virtual ConnectionSettingsSender* acceptSender(int userId);
    virtual bool deregisterReceiver(int userId);
    virtual bool deregisterSender(int userId);
    ~AcceptorConnector() = default;
};

class ConcreteAcceptor : public AcceptorConnector {
private:
    std::unordered_map<int, ConnectionSettingsReceiver*> receivers;
    std::unordered_map<int, ConnectionSettingsSender*> senders;
    std::mutex mutex;

public:
    ConnectionSettingsReceiver* acceptReceiver(int userId) override;
    ConnectionSettingsSender* acceptSender(int userId) override;
    bool deregisterReceiver(int userId) override;
    bool deregisterSender(int userId) override;
};

class ConnectUnit {
private:
    AcceptorConnector* acceptorConnector;
    int nextUserId;

public:
    ConnectUnit() : acceptorConnector(new ConcreteAcceptor()), nextUserId(1) {}

    ~ConnectUnit() {
        delete acceptorConnector;
    }

    std::unordered_map<int, std::shared_ptr<Channel>> channelPools;

    ConnectionSettingsReceiver* registerReceiver(int receiverID);
    ConnectionSettingsSender* registerSender(int senderID);
    bool deregisterReceiver(int channelID, int userId);
    bool deregisterSender(int channelID, int userId);
    bool deleteChannel(int channelID); //if neccessary?
    int getNextUserID();
    // ConnectionSettings reconfigureChannel(int channelID, int slotLen, int slotCount, bool isMulticast, bool& isSuccessful);
    void addChanneltoPools(int channelID, std::shared_ptr<Channel> (channel)); //Channel& channel
    void reconfigureChannel(int channelId);
    void reconfigureAllChannel();
    std::shared_ptr<Channel> get_channel_by_id(int ChannelID);
};


class ConcreteConnector : public AcceptorConnector{
public:
    ConcreteConnector(ConnectUnit* connect_Unit);
    bool connectSenderReceiver(int senderID, int receiverID, int channelID);
    std::unordered_map< int, std::vector< int >> connectorList;
private:
    ConnectUnit *connect_Unit;
};


#endif