// example for thread::join
#include <iostream> // std::cout
#include <thread>   // std::thread, std::this_thread::sleep_for
#include <chrono>   // std::chrono::seconds
#include <utility>
#include <queue>
#include "Sender.h"
#include "Receiver.h"
#include "Message.h"
#include "MessageQueue.h"
#include "Channel.h"


std::shared_ptr<Channel> channel{new Channel(0, 3, 3)};

void senderThread()
{
   int counter{0};
   Sender sender{channel};
   int status{0};
   while (counter < 10)
   {
      status = sender.sendMessage(std::to_string(counter));
      std::cout << "Send message - Value: " + std::to_string(counter) + '\n';
      std::cout << "Send message - Status: " + std::to_string(status) + '\n';
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
      counter++;
   }
   status = sender.sendMessage(std::to_string(counter));
   std::cout << "Send message Deletion - Value: " + std::to_string(counter) + '\n';
   std::cout << "Send message Deletion - Status: " + std::to_string(status) + '\n';
}

void receiverThread()
{
   Receiver recv{0, channel};
   int counter{0};
   while (counter < 5)
   {
      auto msg = recv.getMessageSync();
      std::string s1{"Get message - value: " + msg.getValue() + " !" + '\n'};
      std::string s2{"Get message - status: " + std::to_string(msg.getStatus()) + " !" + '\n'};

      std::cout << s1 + s2;
      counter++;
   }
   recv.deleteChannel();
   auto msg = recv.getMessageSync();
   std::string s1{"Get message Deletion - value: " + msg.getValue() + " !" + '\n'};
   std::string s2{"Get message Deletion - status: " + std::to_string(msg.getStatus()) + " !" + '\n'};
   std::cout << s1 + s2;
}


/*
int main()
{

   std::cout << "Spawning 3 threads...\n";
   std::thread t1(senderThread);
   // std::thread t2(senderThread);
   std::thread t3(receiverThread);
   std::cout << "Done spawning threads. Now waiting for them to join:\n";
   t1.join();
   // t2.join();
   t3.join();
   std::cout << "All threads joined!\n";
   int test = channel->sendMessage("test");
   std::cout << test;
   return 0;
}
*/