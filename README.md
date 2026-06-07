# C++ Hardware Protocol Simulator

A C++ project demonstrating object-oriented programming concepts through implementations of six hardware communication protocols: **UART, I2C, SPI, GPIO, CAN, and DOI**.

## Overview

This project models real embedded hardware peripherals using core OOP principles — abstract base classes, polymorphism, composition, templates, and RAII — to build a clean, extensible protocol simulation framework.

Each protocol driver inherits from a common `Protocol` abstract base class and implements the same six-method interface, mirroring how firmware drivers work in practice on microcontrollers like the STM32.

## Architecture

```
Bus
 └── vector<unique_ptr<Device>>
       └── Device
             ├── unique_ptr<Protocol>   ← UART / I2C / SPI / GPIO / CAN / DOI
             └── DataBuffer<uint8_t>    ← software receive FIFO
```

| Class | Role |
|---|---|
| `Protocol` | Abstract base — 6 pure virtual methods |
| `Device` | Composition layer — owns a Protocol + DataBuffer |
| `Bus` | Top-level manager — owns all Devices |
| `DataBuffer<T>` | Generic FIFO template with overflow/underflow protection |
| `UART` | Async serial (baud rate, parity, stop bits) |
| `I2C` | 2-wire multi-slave (ACK/NACK, Repeated START, writeRead) |
| `SPI` | 4-wire full-duplex (CS pin, CPOL/CPHA modes, transferFull) |
| `GPIO` | Single pin (EXTI interrupt, std::function callback) |
| `CAN` | Differential multi-master (CANFrame, 11/29-bit IDs, arbitration) |
| `DOI` | Industrial 24V discrete I/O (relay channels, IEC 61131-2) |

## OOP Concepts Demonstrated

- **Abstract classes & pure virtual functions** (`= 0`) — `Protocol` cannot be instantiated directly
- **Runtime polymorphism** — `Bus::broadcast()` calls `transmit()` on UART, I2C, SPI, CAN, and DOI through a single vtable dispatch loop
- **Composition (HAS-A)** — `Device` owns `Protocol` and `DataBuffer` via `unique_ptr`; `Bus` owns all `Device` objects
- **RAII & move semantics** — `std::unique_ptr` transfers ownership; destructors automatically release hardware resources
- **Class templates** — `DataBuffer<T>` generates type-safe FIFO code at compile time
- **Scoped enums** — `Parity::NONE`, `I2C::Speed::FAST`, `SPI::Mode::MODE0` prevent value pollution
- **Virtual destructor** — ensures correct destruction when deleting through a `Protocol*` base pointer

## Project Structure

```
.
├── include/
│   ├── Protocol.h       # Abstract base class
│   ├── UART.h
│   ├── I2C.h
│   ├── SPI.h
│   ├── GPIO.h
│   ├── CAN.h
│   ├── DOI.h
│   ├── DataBuffer.h     # Template FIFO
│   ├── Device.h
│   └── Bus.h
├── src/
│   ├── Device.cpp
│   └── Bus.cpp
├── main.cpp
├── CMakeLists.txt
└── OOP_Guide.html       # Interactive annotated documentation
```

## Build

```bash
mkdir build && cd build
cmake ..
make
./simulator
```

Requires C++17 and CMake 3.15+.

## Interactive Documentation

Open `OOP_Guide.html` in any browser for a fully annotated walkthrough of every protocol and OOP concept. Click any highlighted line of code for a three-part annotation: **what the line does**, **why it exists from an OOP perspective**, and **its hardware register-level relevance**.

## Hardware Relevance

Each class maps directly to real embedded firmware patterns:

| C++ Concept | Hardware Equivalent |
|---|---|
| `init()` | RCC clock enable + GPIO alternate function config + peripheral enable |
| `transmit()` | Poll TXE/BSY flag → write to data register (DR/TXDR) |
| `receive()` | Poll RXNE flag → read from data register |
| `close()` | Disable peripheral → gate clock → reset GPIO to analog |
| `DataBuffer<uint8_t>` | Hardware receive FIFO (UART RX FIFO, CAN mailbox, I2C shift register) |
| Virtual dispatch | Hardware interrupt vector table (NVIC) — address resolved at runtime |
