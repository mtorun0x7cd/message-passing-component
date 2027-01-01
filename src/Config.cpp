#include "AllHeader.h"


int Config::read_configfile() {
    std::cout << "read_configfile function" << std::endl;
    nlohmann::json json;

    ifstream jsonfile("../init.json", ios::in);
    if (!jsonfile.is_open()){
        cout << "can not read InitFile" << endl;
        return -1;}
    jsonfile >> json;

    for (const auto& channelInfo: json["Channel"]) {
        this->Channel->ChannelID = channelInfo.at("ChannelID").get<int>();
        this->Channel->SlotCount = channelInfo.at("slotCount").get<int>();
        this->Channel->SlotLength = channelInfo.at("slotLength").get<int>();
        cout << this->Channel->ChannelID << " " << this->Channel->SlotCount  << " " << this->Channel->SlotLength << endl;
    }
    return 0;
}

void Config::save_channelconfig() {

}




