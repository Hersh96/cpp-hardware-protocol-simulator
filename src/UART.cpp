#include "UART.h"
#include <iostream>
#include <stdexcept>

UART::UART(uint32_t baudRate, uint8_t dataBits, Parity parity, uint8_t stopBits)
    : baudRate_(baudRate),
      dataBits_(dataBits),
      parity_(parity),
      stopBits_(stopBits)
{}

void UART::init() {

    std::cout << "[UART] Initializing: " << baudRate_ << " baud, "
              << static_cast<int>(dataBits_) << "N"
              << static_cast<int>(stopBits_) << "\n";
    ready_ = true;
}

void UART::close() {
    std::cout << "[UART] Closing connection.\n";
    ready_ = false;
}

void UART::transmit(const std::vector<uint8_t>& data) {
    if (!ready_) throw std::runtime_error("UART not initialized");
    std::cout << "[UART] TX (" << data.size() << " bytes): ";
    for (uint8_t b : data)
        std::cout << std::hex << "0x" << static_cast<int>(b) << " ";
    std::cout << std::dec << "\n";
}

std::vector<uint8_t> UART::receive(size_t numBytes) {
    if (!ready_) throw std::runtime_error("UART not initialized");
    std::vector<uint8_t> buf(numBytes, 0xAB);
    std::cout << "[UART] RX (" << numBytes << " bytes): simulated\n";
    return buf;
}
