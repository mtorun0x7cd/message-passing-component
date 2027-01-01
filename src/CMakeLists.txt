cmake_minimum_required(VERSION 3.26)
project(InitUnitNew)

set(CMAKE_CXX_STANDARD 17)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(InitUnitNew main.cpp
        InitUnit.cpp

        Channel/Channel.cpp
        Channel/Channel.h
        Channel/Logger.cpp
        Channel/Logger.h
        Channel/Message.cpp
        Channel/Message.h
        Channel/MessageQueue.cpp
        Channel/MessageQueue.h
        Channel/Receciver.cpp
        Channel/Receiver.h
        Channel/Sender.cpp
        Channel/Sender.h

        ConnectUnit/connectUnit.cpp
        ConnectUnit/connectUnit.h
)
target_link_libraries(InitUnitNew PRIVATE nlohmann_json::nlohmann_json)
include_directories("D:\\Uni TH Koeln\\Uni Project\\SEKM Praktikum\\InitUnitNew\\Channel")
include_directories("D:\\Uni TH Koeln\\Uni Project\\SEKM Praktikum\\InitUnitNew\\ConnectUnit")
include_directories("D:\\Uni TH Koeln\\Uni Project\\SEKM Praktikum\\InitUnitNew")

