#include "DOI.h"
#include <iostream>
#include <stdexcept>

DOI::DOI(uint8_t channelCount, VoltageLevel level)
    : channelCount_(channelCount), voltageLevel_(level),
      channelState_(channelCount, false),
      channelMode_(channelCount, ChannelMode::OUTPUT) {}

void DOI::init() {
    std::cout << "[DOI] Initializing " << static_cast<int>(channelCount_) << " channels @ "
              << (voltageLevel_ == VoltageLevel::LOGIC_5V ? "5V logic" : "24V industrial") << "\n";
    ready_ = true;
}

void DOI::close() {
    for (size_t i = 0; i < channelState_.size(); ++i) channelState_[i] = false;
    std::cout << "[DOI] All channels OFF. Closed.\n";
    ready_ = false;
}

void DOI::configureChannel(uint8_t channel, ChannelMode mode) {
    if (channel >= channelCount_) throw std::out_of_range("DOI channel out of range");
    channelMode_[channel] = mode;
    std::cout << "[DOI] Channel " << static_cast<int>(channel)
              << " = " << (mode == ChannelMode::OUTPUT ? "OUTPUT" : "INPUT") << "\n";
}

void DOI::setChannel(uint8_t channel, bool state) {
    if (!ready_) throw std::runtime_error("DOI not initialized");
    if (channel >= channelCount_) throw std::out_of_range("DOI channel out of range");
    if (channelMode_[channel] != ChannelMode::OUTPUT)
        throw std::runtime_error("Channel is configured as INPUT");
    channelState_[channel] = state;
    std::cout << "[DOI] Channel " << static_cast<int>(channel)
              << " = " << (state ? "ON" : "OFF") << "\n";
}

bool DOI::readChannel(uint8_t channel) const {
    if (channel >= channelCount_) throw std::out_of_range("DOI channel out of range");
    bool v = channelState_[channel];
    return v;
}

void DOI::transmit(const std::vector<uint8_t>& data) {
    for (size_t i = 0; i < data.size() && i < channelCount_; ++i)
        setChannel(static_cast<uint8_t>(i), data[i] != 0);
}

std::vector<uint8_t> DOI::receive(size_t numBytes) {
    std::vector<uint8_t> result;
    for (size_t i = 0; i < numBytes && i < channelCount_; ++i) {
        bool v = channelState_[i];
        result.push_back(v ? 1u : 0u);
    }
    return result;
}
