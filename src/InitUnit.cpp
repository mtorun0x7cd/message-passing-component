#include "AllHeader.h"
#include "InitUnit.h"


InitUnit* InitUnit::instance = nullptr;

/**
  * @function getInstance
  * @brief    Ein Instance von Klasse InitUnit wird initialisiert
  * @param    void
  * @return   InitUnit* Klasse Instance
  */
InitUnit* InitUnit::getInstance() {
    if (!instance){
        instance = new InitUnit;
        instance->begin_init();
    }
    return instance;
}

/**
  * @function begin_init
  * @brief    call function read_initfile
  * @param   void
  * @return   int -1 wenn Objekt von InitUnit ist ein nullprt. 0 wenn Objekt von InitUnit erfolgreich initialisisert ist
  */
int InitUnit::begin_init() {
    if (nullptr != InitUnit::instance){
        this->read_initfile();
    }
    else {
        cout<< "Objekt by InitUnit is a nullptr"<<endl;
        return -1;
    }
    return 0;
}

/**
  * @function InitUnit
  * @brief    Konstruktor von Klasse InitUnit
  * @param   void
  * @return   void
  */
InitUnit::InitUnit() {
    this->connect_unit = new ConnectUnit;
}

/**
  * @function ~InitUnit
  * @brief    Destruktor von Klasse InitUnit
  * @param   void
  * @return   void
  */
InitUnit::~InitUnit() {
    delete this->connect_unit;
}

/**
  * @function reinitChannelById
  * @brief    Ein bestimmte Channel initialisieren
  * @param   1. channelID: KanalID
  * @return   void
  */
int InitUnit::reinitChannelById(int channelID) {
    nlohmann::json json;

    ifstream jsonfile("../init.json", ios::in);
    if (!jsonfile.is_open()){
        cout << "can not open InitFile" << endl;
        return -1;}
    jsonfile >> json;

    int slotLength, slotCount, ChannelID;

    for (const auto& channelInfo: json["Channel"]) {
        try
        {
            ChannelID = channelInfo.at("ChannelID").get<int>();
            if (channelID == ChannelID)
            {
                slotLength = channelInfo.at("slotLength").get<int>();
                slotCount = channelInfo.at("slotCount").get<int>();
                this->Channels = new Channel(ChannelID, slotLength, (std::size_t)slotCount,1000);
                this->connect_unit->addChanneltoPools(channelID, std::shared_ptr<Channel> (this->Channels));
            }
        } catch (...) {
            cout << "Fehler beim Einlesen der InitFile" << endl;
            return -1;
        }
    }
    return 0;
}

/**
  * @function reinitAllChannel
  * @brief    Alle Kanäle werden mit InitFile initialisiert
  * @param   void
  * @return   void
  */
void InitUnit::reinitAllChannel() {
    this->read_initfile();
}

/**
  * @function read_initfile
  * @brief    Das InitFile in JSON-Format wird einlesen
  * @param    void
  * @return   int -1 wenn das File nicht eingelesen werden kann. 0 wenn eingelesen
  */
int InitUnit::read_initfile() {
    nlohmann::json json;

    ifstream jsonfile("../init.json", ios::in);
    if (!jsonfile.is_open()){
        cout << "can not open InitFile" << endl;
        return -1;}
    jsonfile >> json;

    for (const auto& channelInfo: json["Channel"]) {
        try
        {
            int slotLength, slotCount, ChannelID;
            slotLength = channelInfo.at("slotLength").get<int>();
            slotCount = channelInfo.at("slotCount").get<int>();
            ChannelID = channelInfo.at("ChannelID").get<int>();
            this->Channels = new Channel(ChannelID,slotLength, (std::size_t)slotCount, 1000);
            this->connect_unit->addChanneltoPools(ChannelID, std::shared_ptr<Channel> (this->Channels));

        } catch (...) {
            cout << "Fehler beim Einlesen der InitFile" << endl;
            return -1;
        }
    }
    return 0;
}

/**
  * @function Add_New_Channel
  * @brief    Init a new channel, config will be saved automatically
  * @param    1. ChannelID 2. slotCount 3. slotLength
  * @return   int -1 wenn das File nicht eingelesen werden kann. 0 wenn eingelesen
  */
int InitUnit::Add_New_Channel(int ChannelId, int slotCount, int slotLength) {
    this->Channels = new Channel(ChannelId,slotLength, (std::size_t)slotCount, 1000);
    this->connect_unit->addChanneltoPools(ChannelId, std::shared_ptr<Channel> (this->Channels));
    save_channelconfig(ChannelId, slotCount, slotLength);
    return 0;
}

/**
  * @function  save_channelconfig
  * @brief    Channel Parameter in dem InitFile abspeichern
  * @param    1. channel ID, 2. slotCount, 3. slotLength
  * @return   int -1 wenn die Parameter nicht abgespeichert ist. 0 wenn die Parameter erfolgreich abgespeichert ist
  */
int InitUnit::save_channelconfig(int channelid, int slotCount, int slotLength) {

    time_t now = time(0);
    char* dt = ctime(&now);
    nlohmann::json json;

    ifstream jsonfile("../init.json", ios::in);
    if (!jsonfile.is_open())
    {
        cout << "can not open InitFile" << endl;
        return -1;
    }
    else
    {
        jsonfile >> json;
        jsonfile.close();
    }

    json["Channel"].push_back({{"ChannelID", channelid},
                                   {"slotCount",slotCount},
                                   {"slotLength",slotLength},
                                   {"time", dt}});

    ofstream output_jsonfile("../init.json", ios::out);
    if (!output_jsonfile.is_open())
    {
        cout << "can not open InitFile" << endl;
        return -1;
    }
    else
    {
        output_jsonfile << setw(4) << json << endl;
        output_jsonfile.close();
    }
    return 0;
}

ConnectUnit *InitUnit::get_connect_unit() {
    return this->connect_unit;
}
