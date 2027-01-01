#include "AllHeader.h"
#include "connectUnit.h"
#include "Channel.h"
#include "Logger.h"
#include "Message.h"
#include "MessageQueue.h"
#include "Receiver.h"
#include "Sender.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <utility>
#include <queue>


// Test Funktionen
void senderThread(Sender *sender, bool connection_ok)
{
    int counter{0};
    int status{0};
    while (counter < 1000 && connection_ok)
    {
        status = sender->sendMessage(std::to_string(counter));
//        std::cout << "Send message - Value: " + std::to_string(counter) + '\n';
//        std::cout << "Send message - Status: " + std::to_string(status) + '\n';
//        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        counter++;
    }
    status = sender->sendMessage(std::to_string(counter));
//    std::cout << "Send message Deletion - Value: " + std::to_string(counter) + '\n';
//    std::cout << "Send message Deletion - Status: " + std::to_string(status) + '\n';
}

void receiverThread(ConnectUnit *connectUnit, Receiver *recv, bool connection_ok)
{
    int counter{0};
    while (counter < 1000 && connection_ok)
    {
        auto msg = recv->getMessageSync();
//        std::string s1{"Get message - value: " + msg.getValue() + " !" + '\n'};
//        std::string s2{"Get message - status: " + std::to_string(msg.getStatus()) + " !" + '\n'};
//        std::cout << s1 + s2;
        counter++;
    }
    recv->deleteChannel(connectUnit);
    auto msg = recv->getMessageSync();
//    std::string s1{"Get message Deletion - value: " + msg.getValue() + " !" + '\n'};
//    std::string s2{"Get message Deletion - status: " + std::to_string(msg.getStatus()) + " !" + '\n'};
//    std::cout << s1 + s2;
}


int main() {

    //InitUnit  ConnectUnit
    InitUnit* test_InitUnit = InitUnit::getInstance();
    ConnectUnit* test_ConnectUnit = test_InitUnit->get_connect_unit();


    std::shared_ptr<Channel> test_channel = test_ConnectUnit->get_channel_by_id(0);

    // Erstellen Obj von Sender und Receiver
    Sender *test_sender = new Sender(test_channel);
    Receiver *test_receiver = new Receiver(0, test_channel);


    ConcreteAcceptor *test_Acceptor = new ConcreteAcceptor;
    test_Acceptor->acceptReceiver(test_receiver->getId());
    test_Acceptor->acceptSender(0);


    ConcreteConnector *test_Connector = new ConcreteConnector(test_ConnectUnit);
    bool connection_ok = test_Connector->connectSenderReceiver(0, test_receiver->getId(), test_channel->getID());


    auto start = std::chrono::high_resolution_clock::now();
//    std::cout << "Spawning 2 threads...\n";
    std::thread t1(senderThread, test_sender, connection_ok);
    std::thread t2(receiverThread, test_ConnectUnit, test_receiver,connection_ok);
//    std::cout << "Done spawning threads. Now waiting for them to join:\n";
    t1.join();
    t2.join();
//    std::cout << "All threads joined!\n";

    // Laufzeit Messung
//    int test_message = test_channel->sendMessage("test");
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
    std::string s2{"Time needed:" + std::to_string(duration.count()) + " micro sec"};
    std::cout << s2 << std::endl;

    return 0;
}
