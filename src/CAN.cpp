#include "CAN.h"
#include <iostream>
#include <stdexcept>

CAN::CAN(uint32_t bitRate, FrameType frameType)
    : bitRate_(bitRate),
      frameType_(frameType)
{}

void CAN::init() {
    std::cout << "[CAN] Initializing: " << bitRate_ << " bps, "
              << (frameType_ == FrameType::STANDARD ? "standard (11-bit ID)" : "extended (29-bit ID)")
              << "\n";
    ready_ = true;
}

void CAN::close() {
    std::cout << "[CAN] Bus off.\n";
    ready_ = false;
}

void CAN::printFrame(const CANFrame& frame) const {
    std::cout << "[CAN] Frame ID=0x" << std::hex << frame.id << std::dec
              << " (" << frame.data.size() << " bytes): ";
    for (uint8_t b : frame.data)
        std::cout << std::hex << "0x" << static_cast<int>(b) << " ";
    std::cout << std::dec << "\n";
}

void CAN::sendFrame(const CANFrame& frame) {
    if (!ready_) throw std::runtime_error("CAN not initialized");
    if (frame.data.size() > 8)
        throw std::invalid_argument("CAN frame payload must be <= 8 bytes");
    printFrame(frame);
}

void CAN::transmit(const std::vector<uint8_t>& data) {
    if (!ready_) throw std::runtime_error("CAN not initialized");
    for (size_t offset = 0; offset < data.size(); offset += 8) {
        CANFrame frame;
        frame.id   = messageId_;
        frame.type = frameType_;
        frame.data = std::vector<uint8_t>(
            data.begin() + offset,
            data.begin() + std::min(offset + 8, data.size())
        );
        sendFrame(frame);
    }
}

std::vector<uint8_t> CAN::receive(size_t numBytes) {
    if (!ready_) throw std::runtime_error("CAN not initialized");
    std::vector<uint8_t> buf(numBytes, 0xFF);
    std::cout << "[CAN] RX (" << numBytes << " bytes): simulated\n";
    return buf;
}
