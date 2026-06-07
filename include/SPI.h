#pragma once
#include "Protocol.h"

class SPI : public Protocol {
public:

    enum class Mode {
        MODE0 = 0,
        MODE1,
        MODE2,
        MODE3
    };

    SPI(uint8_t csPin, uint32_t clockHz = 1000000, Mode mode = Mode::MODE0);

    void init()    override;
    void close()   override;

    void transmit(const std::vector<uint8_t>& data) override;

    std::vector<uint8_t> receive(size_t numBytes) override;

    std::string name()    const override { return "SPI"; }
    bool        isReady() const override { return ready_; }

    std::vector<uint8_t> transferFull(const std::vector<uint8_t>& txData);

private:
    uint8_t  csPin_;
    uint32_t clockHz_;
    Mode     mode_;

    void chipSelect(bool active);
};
