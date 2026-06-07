#pragma once
#include "Protocol.h"

class UART : public Protocol {
public:

    enum class Parity { NONE, EVEN, ODD };

    UART(uint32_t baudRate = 9600,
         uint8_t  dataBits = 8,
         Parity   parity   = Parity::NONE,
         uint8_t  stopBits = 1);

    void init()    override;
    void close()   override;

    void transmit(const std::vector<uint8_t>& data) override;

    std::vector<uint8_t> receive(size_t numBytes) override;

    std::string name()    const override { return "UART"; }
    bool        isReady() const override { return ready_; }

private:

    uint32_t baudRate_;
    uint8_t  dataBits_;
    Parity   parity_;
    uint8_t  stopBits_;
};
