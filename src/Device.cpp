#include "Device.h"
#include <iostream>

Device::Device(std::string name, std::unique_ptr<Protocol> protocol, size_t bufferSize)
    : name_(std::move(name)),
      protocol_(std::move(protocol)),
      rxBuffer_(bufferSize)
{}

void Device::begin() {
    std::cout << "=== Device '" << name_ << "' starting ===\n";
    protocol_->init();
}

void Device::end() {
    std::cout << "=== Device '" << name_ << "' stopping ===\n";
    protocol_->close();
}

void Device::send(const std::vector<uint8_t>& data) {
    protocol_->transmit(data);
}

std::vector<uint8_t> Device::fetch(size_t numBytes) {
    return protocol_->receive(numBytes);
}

void Device::poll(size_t numBytes) {
    auto data = protocol_->receive(numBytes);
    rxBuffer_.pushAll(data);
}
