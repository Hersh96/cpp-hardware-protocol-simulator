#pragma once
#include "Protocol.h"

class I2C : public Protocol {
public:

    enum class Speed {
        STANDARD   = 100000,
        FAST       = 400000,
        HIGH_SPEED = 3400000
    };

    I2C(uint8_t slaveAddress, Speed speed = Speed::STANDARD);

    void init()    override;
    void close()   override;

    void transmit(const std::vector<uint8_t>& data) override;

    std::vector<uint8_t> receive(size_t numBytes) override;

    std::string name()    const override { return "I2C"; }
    bool        isReady() const override { return ready_; }

    std::vector<uint8_t> writeRead(uint8_t reg, size_t numBytes);

private:
    uint8_t slaveAddress_;
    Speed   speed_;
};
