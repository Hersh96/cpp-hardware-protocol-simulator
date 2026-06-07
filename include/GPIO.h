#pragma once
#include "Protocol.h"
#include <functional>

class GPIO : public Protocol {
public:

    enum class Direction { INPUT, OUTPUT };

    enum class InterruptEdge {
        RISING,
        FALLING,
        BOTH
    };

    GPIO(uint8_t pinNumber, Direction dir = Direction::OUTPUT);

    void init()    override;
    void close()   override;

    void transmit(const std::vector<uint8_t>& data) override;

    std::vector<uint8_t> receive(size_t numBytes = 1) override;

    std::string name()    const override { return "GPIO"; }
    bool        isReady() const override { return ready_; }

    void setHigh();
    void setLow();
    bool read() const;

    void attachInterrupt(InterruptEdge edge, std::function<void()> callback);

    void simulateTrigger();

private:
    uint8_t   pin_;
    Direction dir_;
    bool      level_ = false;

    InterruptEdge         intEdge_{ InterruptEdge::RISING };
    std::function<void()> intCallback_;
};
