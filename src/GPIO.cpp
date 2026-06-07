#include "GPIO.h"
#include <iostream>
#include <stdexcept>

GPIO::GPIO(uint8_t pinNumber, Direction dir)
    : pin_(pinNumber),
      dir_(dir)
{}

void GPIO::init() {
    std::cout << "[GPIO] Pin " << static_cast<int>(pin_)
              << " configured as " << (dir_ == Direction::OUTPUT ? "OUTPUT" : "INPUT") << "\n";
    ready_ = true;
}

void GPIO::close() {
    std::cout << "[GPIO] Pin " << static_cast<int>(pin_) << " released.\n";
    ready_ = false;
}

void GPIO::setHigh() {
    if (!ready_ || dir_ != Direction::OUTPUT)
        throw std::runtime_error("GPIO pin not configured as output");
    level_ = true;
    std::cout << "[GPIO] Pin " << static_cast<int>(pin_) << " = HIGH\n";
}

void GPIO::setLow() {
    if (!ready_ || dir_ != Direction::OUTPUT)
        throw std::runtime_error("GPIO pin not configured as output");
    level_ = false;
    std::cout << "[GPIO] Pin " << static_cast<int>(pin_) << " = LOW\n";
}

bool GPIO::read() const {
    return level_;
}

void GPIO::transmit(const std::vector<uint8_t>& data) {
    if (data.empty()) return;
    data[0] ? setHigh() : setLow();
}

std::vector<uint8_t> GPIO::receive(size_t ) {
    return {static_cast<uint8_t>(level_ ? 1 : 0)};
}

void GPIO::attachInterrupt(InterruptEdge edge, std::function<void()> callback) {
    intEdge_     = edge;
    intCallback_ = callback;
    std::cout << "[GPIO] Interrupt attached on pin " << static_cast<int>(pin_) << "\n";
}

void GPIO::simulateTrigger() {
    if (intCallback_) {
        std::cout << "[GPIO] Interrupt triggered on pin " << static_cast<int>(pin_) << "\n";
        intCallback_();
    }
}
