#include "I2C.h"
#include <iostream>
#include <stdexcept>

I2C::I2C(uint8_t slaveAddress, Speed speed)
    : slaveAddress_(slaveAddress),
      speed_(speed)
{}

void I2C::init() {
    std::cout << "[I2C] Initializing: slave=0x" << std::hex
              << static_cast<int>(slaveAddress_) << std::dec
              << ", speed=" << static_cast<int>(speed_) << " Hz\n";
    ready_ = true;
}

void I2C::close() {
    std::cout << "[I2C] Releasing bus.\n";
    ready_ = false;
}

void I2C::transmit(const std::vector<uint8_t>& data) {
    if (!ready_) throw std::runtime_error("I2C not initialized");
    std::cout << "[I2C] TX to 0x" << std::hex << static_cast<int>(slaveAddress_)
              << " (" << std::dec << data.size() << " bytes): ";
    for (uint8_t b : data)
        std::cout << std::hex << "0x" << static_cast<int>(b) << " ";
    std::cout << std::dec << "\n";
}

std::vector<uint8_t> I2C::receive(size_t numBytes) {
    if (!ready_) throw std::runtime_error("I2C not initialized");
    std::vector<uint8_t> buf(numBytes, 0xCC);
    std::cout << "[I2C] RX from 0x" << std::hex << static_cast<int>(slaveAddress_)
              << std::dec << " (" << numBytes << " bytes): simulated\n";
    return buf;
}

std::vector<uint8_t> I2C::writeRead(uint8_t reg, size_t numBytes) {
    transmit({reg});
    return receive(numBytes);
}
