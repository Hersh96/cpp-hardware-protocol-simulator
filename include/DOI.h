#pragma once
#include "Protocol.h"

class DOI : public Protocol {
public:

    enum class VoltageLevel {
        LOGIC_5V,
        INDUSTRIAL_24V
    };

    enum class ChannelMode { INPUT, OUTPUT };

    DOI(uint8_t channelCount, VoltageLevel level = VoltageLevel::LOGIC_5V);

    void init()    override;
    void close()   override;

    void transmit(const std::vector<uint8_t>& data) override;

    std::vector<uint8_t> receive(size_t numBytes) override;

    std::string name()    const override { return "DOI"; }
    bool        isReady() const override { return ready_; }

    void setChannel(uint8_t channel, bool state);
    bool readChannel(uint8_t channel) const;
    void configureChannel(uint8_t channel, ChannelMode mode);

private:
    uint8_t      channelCount_;
    VoltageLevel voltageLevel_;

    std::vector<bool>        channelState_;
    std::vector<ChannelMode> channelMode_;
};
