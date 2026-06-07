#include "SPI.h"
#include <iostream>
#include <stdexcept>

SPI::SPI(uint8_t csPin, uint32_t clockHz, Mode mode)
    : csPin_(csPin),
      clockHz_(clockHz),
      mode_(mode)
{}

void SPI::init() {
    std::cout << "[SPI] Initializing: CS=pin" << static_cast<int>(csPin_)
              << ", clock=" << clockHz_ << " Hz"
              << ", mode=" << static_cast<int>(mode_) << "\n";
    ready_ = true;
}

void SPI::close() {
    std::cout << "[SPI] Closing.\n";
    ready_ = false;
}

void SPI::chipSelect(bool active) {
    std::cout << "[SPI] CS pin" << static_cast<int>(csPin_)
              << (active ? " LOW (selected)" : " HIGH (deselected)") << "\n";
}

void SPI::transmit(const std::vector<uint8_t>& data) {
    if (!ready_) throw std::runtime_error("SPI not initialized");
    chipSelect(true);
    std::cout << "[SPI] TX (" << data.size() << " bytes): ";
    for (uint8_t b : data)
        std::cout << std::hex << "0x" << static_cast<int>(b) << " ";
    std::cout << std::dec << "\n";
    chipSelect(false);
}

std::vector<uint8_t> SPI::receive(size_t numBytes) {
    if (!ready_) throw std::runtime_error("SPI not initialized");
    chipSelect(true);
    std::vector<uint8_t> buf(numBytes, 0xDD);
    std::cout << "[SPI] RX (" << numBytes << " bytes): simulated\n";
    chipSelect(false);
    return buf;
}

std::vector<uint8_t> SPI::transferFull(const std::vector<uint8_t>& txData) {
    if (!ready_) throw std::runtime_error("SPI not initialized");
    chipSelect(true);
    std::vector<uint8_t> rxData(txData.size(), 0xEE);
    std::cout << "[SPI] Full-duplex transfer (" << txData.size() << " bytes each way)\n";
    chipSelect(false);
    return rxData;
}
