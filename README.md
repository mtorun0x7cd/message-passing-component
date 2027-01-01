<!--
SPDX-FileCopyrightText: 2026 Mert Torun
SPDX-License-Identifier: MIT
-->

# Message Passing Component (MPC)

> Message passing middleware in C++17: senders and receivers exchange messages through channels, each with a queue and a log file of its own, set up from a JSON file.

[![Code: no licence](https://img.shields.io/badge/Code-no%20licence-1D4ED8?style=flat)](NOTICE) [![Files of 2026: MIT](https://img.shields.io/badge/Files%20of%202026-MIT-1D4ED8?style=flat)](LICENSES/MIT.txt) [![Status: Archived](https://img.shields.io/badge/Status-Archived-1D4ED8?style=flat)](SECURITY.md)

> **Archived.** A record of a completed student team project, kept for reference and not developed further. See [`SECURITY.md`](SECURITY.md) for scope and known limitations.

---

## Overview

A team of six students built this component in a Master's course on the design of complex software systems at TH Köln, in the winter semester 2023/24. Three sub-teams of two built one unit each: the **Init Unit** reads `init.json`, creates the channels and hands them to the Connect Unit; the **Connect Unit** keeps the pool of channels and registers senders and receivers; the **receiver units** are the channels themselves, each with a message queue, a logger and a proxy for either side.

**The share of Mert Torun, who keeps this archive.** He belonged to the sub-team of two that built the Init Unit. The review sheets of the project name him among the developers of sixteen work packages, each time with at least one partner, and as the reviewer of eleven, one of them the work of the whole team. The threads and locks lie in the units of the other two sub-teams and in the test program `main.cpp`, which the design document assigns to none of the three.

**The two gravest defects.** The sources are kept as submitted, so both are still in them:

- **It is too slow.** The assignment asks for 1000 messages per second; the test program took longer than a second for its 1001 in every run, 1.66 s at best.
- **Reinitialising a channel does nothing and reports success.** The channel keeps its old configuration, and the function returns 0. This defect lies in the Init Unit.

[Known defects](#known-defects) gives the cause of both and lists the others. The program builds with a C++17 compiler and one header file; see [Getting Started](#getting-started).

### Known defects

These defects were found by reading the unchanged sources and checked in builds of them with Apple clang 21 on an Apple M4 Max under macOS 27, without optimisation, unless an entry says that it rests on reading. The programs written for these checks are not part of the archive. The list does not claim to be complete. Codes such as S1 are the numbers of the requirements in the assignment.

- **The throughput misses S1.** `main.cpp` took 1.66 to 1.84 s for its 1001 messages in seven runs, and 5.4 to 11.5 s in ten runs on a heavily loaded machine. The Init Unit gives each logger a capacity of 1000 entries; once it is used up, `Logger::storeLog()` of the receiver units rewrites the whole log file for every further entry. With a capacity above the number of entries, in a copy of the sources, it took 5.8 to 9.0 ms on the loaded machine.
- **Reinitialising a channel has no effect and reports success (I1, I2b).** `InitUnit::reinitChannelById()` creates a new channel and offers it to the pool, which refuses an ID it already holds. The old channel stays with its old configuration, and the function returns 0. The discarded channel has meanwhile emptied the log file it shares with the old one. `reinitAllChannel()` takes the same way, and so does `Add_New_Channel()` for an ID in use, which also adds a second entry for it to `init.json`.
- **Shared data is used outside its lock.** ThreadSanitizer reported data races in test programs on the queue in the polling read `Channel::getMessage()`, on the flag `toBeDeleted`, on the registries of the acceptor and on the pool. In `ConnectUnit::addChanneltoPools()` the line meant to take the lock declares a function instead, because `ConnectUnit` has no member `mutex`.
- **The Connect Unit gives no access to a channel (C1).** `connectSenderReceiver()` only returns whether the channel is in the pool, and it records the pair wrongly: for sender 2 and receiver 5 it stored `{5, 5}`. `registerSender()` and `registerReceiver()` ignore the ID they are given. The limited access exists in the proxies `Sender` and `Receiver`, which the caller creates without the Connect Unit.
- **A receiver is recognised by a number alone.** A second `Receiver` created with the ID of the owner read the owner's message.
- **Destruction is incomplete (S5b).** A channel removed through `ConnectUnit::deleteChannel()` still takes messages from a sender that holds it. A receiver waiting in `getMessageSync()` is not woken when the destruction is requested. An unknown ID throws `std::out_of_range`.
- **A queue holds one message more than its slot count.** With a slot count of 3 it accepted 4.
- **A shortened message is logged as another one.** The log gets the oldest message in the queue instead of the one just shortened.
- **A raw pointer gets two owners.** `Sender(Channel*)` and `Receiver(int, Channel*)` each create an owner of their own. A sender and a receiver made this way from one channel free it twice; AddressSanitizer reported it in a test program. `main.cpp` uses the constructors that take a `shared_ptr`, which share one owner.
- **Memory is not always freed.** `ConnectUnit` deletes its acceptor through a base class without a virtual destructor. By reading: registrations that are not taken back, the Init Unit and the objects of `main.cpp` are never freed.
- **Two files do not compile.** `src/Config.cpp` lacks the include of its own header, and `src/Channel/test codes.cpp` calls a function without its argument. Neither is part of the build.
- **Requirements of lower priority are missing.** By reading: multicast (S7b), initialising a channel on a connection request (C2b), replacing the component in operation (S3b) and a log in XML or JSON (R2c).

## Context

| Dimension | Detail |
| :--- | :--- |
| **Institution** | TH Köln (Technische Hochschule Köln) |
| **Programme** | Computer Science & Engineering, M.Sc. |
| **Course** | Qualitätsgesteuerter Entwurf komplexer Softwaresysteme (quality-driven design of complex software systems) |
| **Semester** | Winter 2023/24 |
| **Type** | Team of six |
| **Process** | Five Scrum sprints from November 2023 to January 2024, a backlog of 60 work packages and 54 review sheets |

The other five members are not named here, because that is for each of them to decide. A member who wants to be named, objects to the publication or wants a part removed can write to Mert Torun; the [Contact](https://mtorun0x7cd.com/contact) page of his website says how.

## Features

- **Channels from a file**: the Init Unit creates one channel for each entry of `init.json`, with its ID, slot count and slot length; `Add_New_Channel()` creates a further one and appends it to the file.
- **Bounded queues**: each channel has a first-in, first-out queue; a message longer than the slot length is cut to it, and the sender learns how many bytes were cut.
- **Two ways to receive**: `getMessage()` returns at once, `getMessageSync()` waits on a condition variable until a message arrives.
- **Proxies**: `Sender` and `Receiver` offer only the functions their role needs; a receiver returns a message as an object, a string, a `vector<char>` or a `vector<int>`.
- **Destruction after the last message**: once the receiver has asked for it, the channel refuses new messages, hands out what is left and is freed with its last reference.
- **Status codes**: `0` for a whole message, a positive number for the bytes cut, `-1` for a full or an empty queue, `-2` for a receiver that is not the owner, `-3` when the destruction has been requested and, for a receiver, no message is left.
- **Log file for each channel**: sending, receiving and the request for the destruction are written to `ChannelLogFile_<id>` with their time and outcome, the registration of a receiver is not; the file keeps the last 1000 entries.

## Architecture

The classes and their relations, after the UML model of the project and the sources:

```mermaid
classDiagram
    class InitUnit {
        +getInstance()$ InitUnit
        +Add_New_Channel(channelid, slotCount, slotLength) int
        +reinitChannelById(channelID) int
        +reinitAllChannel()
    }
    class ConnectUnit {
        +unordered_map channelPools
        +registerReceiver(receiverID)
        +registerSender(senderID)
        +addChanneltoPools(channelID, channel)
        +deleteChannel(channelID) bool
        +get_channel_by_id(ChannelID)
    }
    class AcceptorConnector
    class ConcreteAcceptor
    class ConcreteConnector {
        +connectSenderReceiver(senderID, receiverID, channelID) bool
    }
    class Channel {
        +sendMessage(message) int
        +getMessage(receiver) Message
        +getMessageSync(receiver) Message
        +registerReceiver(receiver) int
        +deleteChannel(receiver, connectUnit) int
    }
    InitUnit --> ConnectUnit : creates and fills
    InitUnit ..> Channel : creates
    ConnectUnit o-- Channel : pools
    ConnectUnit --> AcceptorConnector
    AcceptorConnector <|-- ConcreteAcceptor
    AcceptorConnector <|-- ConcreteConnector
    ConcreteConnector --> ConnectUnit
    Channel *-- MessageQueue
    Channel *-- Logger
    MessageQueue o-- Message
    Sender --> Channel : proxy
    Receiver --> Channel : proxy, owner
```

The design document names the patterns each sub-team used:

| Unit | Patterns | Where in the code |
| :--- | :--- | :--- |
| Init Unit | Singleton | `InitUnit::getInstance()` with a private constructor |
| Connect Unit | Acceptor-Connector [3], factory, facade | `ConcreteAcceptor`, `ConcreteConnector`, `ConnectUnit` |
| Receiver units | Proxy, thread mutex guard, Acceptor-Connector | `Sender` and `Receiver`; `std::lock_guard` and `std::unique_lock` on the mutex of the channel |

`main.cpp` takes channel 0 from the pool and starts two threads: one sends 1001 messages, the other receives 1000 of them with the blocking read and then requests the destruction of the channel, so that the last message may be refused. The program prints the time this took. The messages pass through the channel alone, not through the Connect Unit.

## Tech Stack

| Category | Technologies |
| :--- | :--- |
| Language | C++17; the identifiers are English, the comments partly German |
| Concurrency | `std::thread`, `std::mutex`, `std::condition_variable`, `std::shared_ptr` |
| Library | nlohmann/json 3.11.3 [1] |
| Build of the project | CMake 3.27.8, Ninja and GCC 13.1.0 on Windows, in CLion |

## Project Structure

```text
message-passing-component/
├── src/
│   ├── main.cpp                # Test program
│   ├── AllHeader.h             # Init Unit
│   ├── InitUnit.h
│   ├── InitUnit.cpp
│   ├── init.json               # Configuration of the channels
│   ├── Channel/                # Receiver units: channel, queue, logger, proxies
│   ├── ConnectUnit/            # Connect Unit: acceptor, connector, pool of channels
│   ├── Config.h, Config.cpp    # Not part of the build
│   └── CMakeLists.txt
├── docs/social/                # Social card and the script that renders it
├── .github/                    # Workflows, funding
├── CITATION.cff
├── CONTRIBUTING.md
├── LICENSES/
│   └── MIT.txt                 # MIT License of the files written in 2026
├── NOTICE                      # Terms of each path, third-party material
├── README.md
└── SECURITY.md
```

`src/Channel/` also holds `test codes.cpp`, a test of the channel that is not part of the build. The name `Receciver.cpp` is kept as submitted; `CMakeLists.txt` uses it too.

## Getting Started

On macOS, with the compiler of the Command Line Tools, from the root of the repository:

```bash
mkdir -p src/cmake-build-debug/nlohmann
cd src/cmake-build-debug
curl -fsSL -o nlohmann/json.hpp https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp
c++ -std=c++17 -I. -I.. -I../Channel -I../ConnectUnit -o InitUnitNew \
    ../main.cpp ../InitUnit.cpp ../Channel/Channel.cpp ../Channel/Logger.cpp \
    ../Channel/Message.cpp ../Channel/MessageQueue.cpp ../Channel/Receciver.cpp \
    ../Channel/Sender.cpp ../ConnectUnit/connectUnit.cpp
./InitUnitNew
```

The program prints the two channels it creates and the time it took, and writes `ChannelLogFile_0` and `ChannelLogFile_1`. It reads `../init.json`, so it has to run from a folder directly below `src/`.

Two other ways need changes first, because the files are left as submitted:

- **CMake**: `CMakeLists.txt` names include paths on a Windows machine of the project. The CMake build was not run for this archive.
- **A case-sensitive file system**, as Linux has: `connectUnit.cpp` includes its own header as `ConnectUnit.h`, a name such a file system does not find. A build on Linux was not tried.

## Documentation

The assignment, the design document, the UML model, the backlogs, the review sheets and the final presentation are not part of this archive. The review sheets, the sprint backlog and the design document name members of the team, and the assignment is the work of the lecturer. What this README says of the requirements, the patterns and the process is taken from them.

## References

[1] N. Lohmann, "JSON for Modern C++," version 3.11.3. [Online]. Available: <https://github.com/nlohmann/json>

[2] cplusplus.com, "std::thread::join," C++ Reference. [Online]. Available: <https://cplusplus.com/reference/thread/thread/join/> (read 2027-01-01)

[3] D. Schmidt, M. Stal, H. Rohnert and F. Buschmann, *Pattern-Oriented Software Architecture, Volume 2: Patterns for Concurrent and Networked Objects*. Chichester: John Wiley & Sons, 2000.

## Citation

Citation metadata is provided in [`CITATION.cff`](CITATION.cff); GitHub renders a *Cite this repository* action from it.

## Security

See [`SECURITY.md`](SECURITY.md) for the security policy and how to report a vulnerability.

## Licence

The sources under `src/` are the work of the student team. The copyright lies with those who wrote them, and this repository gives no licence for them. A few lines of two files follow the example on the reference page of `std::thread::join` [2]. The files written for this repository in 2026, this README among them, are under the [MIT License](LICENSES/MIT.txt). [`NOTICE`](NOTICE) lists them, maps each path to its terms and names the library the sources rely on.

## Contact

**Mert Torun, M.Sc.**: Verification of Safety-Critical Systems · Information Security

The [Contact](https://mtorun0x7cd.com/contact) page of my website says how to reach me.
