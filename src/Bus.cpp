#include "Bus.h"
#include <iostream>
#include <algorithm>

Bus::Bus(std::string name) : name_(std::move(name)) {}

void Bus::addDevice(std::unique_ptr<Device> device) {
    std::cout << "[Bus:" << name_ << "] Adding device '" << device->name() << "'\n";
    devices_.push_back(std::move(device));
}

void Bus::initAll() {
    std::cout << "\n[Bus:" << name_ << "] Initializing all devices...\n";
    for (auto& d : devices_)
        d->begin();
}

void Bus::closeAll() {
    std::cout << "\n[Bus:" << name_ << "] Shutting down all devices...\n";
    for (auto& d : devices_)
        d->end();
}

void Bus::broadcast(const std::vector<uint8_t>& data) {
    std::cout << "[Bus:" << name_ << "] Broadcasting " << data.size() << " bytes...\n";
    for (auto& d : devices_)
        d->send(data);
}

Device* Bus::getDevice(const std::string& name) {
    auto it = std::find_if(
        devices_.begin(), devices_.end(),
        [&](const std::unique_ptr<Device>& d) { return d->name() == name; }
    );
    return (it != devices_.end()) ? it->get() : nullptr;
}

void Bus::listDevices() const {
    std::cout << "[Bus:" << name_ << "] Connected devices:\n";
    for (const auto& d : devices_)
        std::cout << "  - " << *d << "\n";
}
