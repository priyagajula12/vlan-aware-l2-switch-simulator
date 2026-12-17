# VLAN-Aware Layer 2 Switch Simulator in C

![Language](https://img.shields.io/badge/Language-C-blue)
![Networking](https://img.shields.io/badge/Domain-Computer%20Networking-green)
![Status](https://img.shields.io/badge/Project-Learning%20Simulator-orange)

## Overview

The VLAN-Aware Layer 2 Switch Simulator is a C-based software project that demonstrates the fundamental operations of an Ethernet Layer 2 switch.

It simulates how a switch learns source MAC addresses, maintains a MAC address table, validates VLAN membership, and makes forwarding decisions based on destination MAC addresses.

The project combines C programming concepts with practical networking fundamentals.

## Objectives

- Understand Layer 2 Ethernet switching.
- Implement MAC address learning and lookup.
- Understand VLAN-based network segmentation.
- Simulate unicast forwarding and unknown-unicast flooding.
- Practise C structures, arrays, pointers, and functions.
- Apply input validation and fixed-size memory management.

## Features

1. **MAC Address Learning:** Learns the source MAC address and associates it with the incoming switch port and VLAN.
2. **MAC Address Lookup:** Searches the forwarding table using the destination MAC address and VLAN ID.
3. **VLAN Validation:** Checks whether an incoming port belongs to the frame's VLAN.
4. **Unicast Forwarding:** Simulates forwarding to a known destination port.
5. **Unknown-Unicast Flooding:** Simulates flooding to eligible ports in the same VLAN, excluding the incoming port.
6. **MAC Movement Handling:** Updates an existing entry when a learned MAC address is observed on another port in the same VLAN.
7. **Table Management:** Displays and clears the MAC address table.
8. **Capacity Handling:** Prevents inserting entries beyond the configured table size.

## Network Configuration

The simulator uses four access ports:

| Switch Port | VLAN |
|---|---|
| Port 1 | VLAN 10 |
| Port 2 | VLAN 10 |
| Port 3 | VLAN 20 |
| Port 4 | VLAN 20 |

The MAC address table supports a maximum of 10 entries.

## Project Structure

```text
vlan-aware-l2-switch-simulator/
│
├── main.c
├── README.md
├── .gitignore
└── .github/
    └── workflows/
        └── build.yml
```

## C Concepts Used

- Structures and `typedef`
- Arrays and arrays of structures
- Pointers and `const`
- Functions and modular programming
- Fixed-width integer types (`uint8_t`, `uint16_t`)
- Conditional statements and loops
- Input validation
- Fixed-size table management

## Networking Concepts Used

- OSI Model – Data Link Layer
- Ethernet frames
- Source and destination MAC addresses
- MAC address learning
- MAC forwarding table
- VLAN segmentation
- Unicast forwarding
- Unknown-unicast flooding

## Demonstration Scenarios

The program demonstrates four scenarios:

1. Computer A sends a frame to an unknown Computer B. The source MAC is learned, and the frame is flooded within VLAN 10.
2. Computer B replies to Computer A. The switch learns B and identifies A's port, resulting in a unicast forwarding decision.
3. Computer A sends a frame to an unknown destination. The frame is flooded to eligible ports in VLAN 10.
4. A frame arrives on Port 1 with VLAN 20. It is rejected because Port 1 belongs to VLAN 10.

## Build and Run

The program uses standard C library headers and can be compiled with a C compiler supporting C99 or later.

Example compilation:

```bash
gcc -std=c99 -Wall -Wextra -pedantic main.c -o switch_simulator
```

Run:

```bash
./switch_simulator
```

On Windows, the executable can be run as:

```bash
switch_simulator.exe
```

## Automated Build

A GitHub Actions workflow is included to compile and execute the C program whenever changes are pushed to the main branch or a pull request is opened.

The workflow helps verify that the project builds successfully.

## Limitations

This is a software-based educational simulator, not a physical network switch or embedded firmware implementation.

It currently uses:
- A fixed-size MAC address table.
- Four statically configured access ports.
- One VLAN assignment per port.
- Simulated Ethernet frame information.

It does not implement actual packet capture, physical Ethernet communication, trunk ports, inter-VLAN routing, MAC aging, or hardware-level switching.

## Future Improvements

- Implement MAC address aging.
- Add dynamic VLAN configuration.
- Add trunk-port support.
- Implement hash-based MAC table lookup.
- Extend the simulator to process captured packet data.

## Author

Developed as a C programming and computer networking learning project.
