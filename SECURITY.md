# Security policy

## Scope

This repository holds the sources of a student team project of 2023/24, a message passing component in C++ with its test driver, with documentation and workflows written in 2026. It is archived and not developed further, and no version receives security updates. The sources were written as coursework; do not use them, or code from them, to pass messages in a system that others rely on.

## What to report privately

- A secret, a credential or personal data committed to this repository by mistake, in a file or in the history.
- A weakness in the workflows under `.github/` or in the hook under `.githooks/` that could let someone change what this repository runs or publishes.

## How to report

Write to [info@mtorun0x7cd.com](mailto:info@mtorun0x7cd.com), naming the file, the problem and how to see it. E-mail is the only route for a report.

## Known limitations

The weaknesses below are known and will not be fixed, because the code is kept as submitted:

- A receiver is identified by an integer ID it chooses itself, and a channel trusts any caller that presents the ID of its owner; nothing authenticates senders or receivers.
- The polling read checks the queue outside the channel's lock, the flag that marks a channel for destruction is written and read without the lock, the acceptor looks up its registries before it locks them, and adding a channel to the pool takes no lock. Concurrent use races on all four; ThreadSanitizer reported each of them in a test program.
- A channel that is removed through the Connect Unit still takes messages from a sender that holds it, and a receiver that waits for a message is not woken when the destruction is requested, so it can wait without end.
- The program reads `../init.json` and writes its log files relative to its working directory, and stops with an uncaught exception when the file is missing.
- The log files hold the messages in plain text.
- A sender and a receiver made from the same raw pointer free the channel twice, because each constructor that takes such a pointer creates an owner of its own.
- Memory is allocated with `new` in several places and not always freed, and the acceptor is deleted through a base class without a virtual destructor.

The README describes the defects of the sources under [Known defects](README.md#known-defects).

## What to expect

I will confirm receipt as soon as I have read your report. A fix is not guaranteed, because the project is archived.
