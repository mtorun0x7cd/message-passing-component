#ifndef INITUNITNEW_INITUNIT_H
#define INITUNITNEW_INITUNIT_H

#include "AllHeader.h"
#include "Channel.h"
#include "connectUnit.h"

class ConnectUnit;
class Channel;

class InitUnit {

private:
    InitUnit();
    ~InitUnit();

private:
    int begin_init();
    int read_initfile();
    int save_channelconfig(int channelid, int slotCount, int slotLength);

private:
    static InitUnit* instance;
    Channel* Channels;
    ConnectUnit* connect_unit;

public:
    static InitUnit* getInstance();
    int Add_New_Channel(int channelid, int slotCount, int slotLength);
    int reinitChannelById(int channelID);
    void reinitAllChannel();
    ConnectUnit* get_connect_unit();
};

#endif //INITUNITNEW_INITUNIT_H
