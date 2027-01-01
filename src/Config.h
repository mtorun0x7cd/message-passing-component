#ifndef INITUNITNEW_CONFIG_H
#define INITUNITNEW_CONFIG_H

#include "nlohmann/json.hpp"


class Config {

public:
    int read_configfile();
    void save_channelconfig();


private:
    struct Channel{
        int ChannelID;
        int SlotCount;
        int SlotLength;
    } *Channel;
};


#endif //INITUNITNEW_CONFIG_H
