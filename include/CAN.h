#pragma once
#include "Protocol.h"

class CAN : public Protocol {
public:

    enum class FrameType { STANDARD, EXTENDED };

    struct CANFrame {
        uint32_t id;
        FrameType type;
        std::vector<uint8_t> data;
        bool isRemoteFrame = false;
    };

    CAN(uint32_t bitRate = 500000, FrameType frameType = FrameType::STANDARD);

    void init()    override;
    void close()   override;

    void transmit(const std::vector<uint8_t>& data) override;

    std::vector<uint8_t> receive(size_t numBytes) override;

    std::string name()    const override { return "CAN"; }
    bool        isReady() const override { return ready_; }

    void sendFrame(const CANFrame& frame);

    void setMessageId(uint32_t id) { messageId_ = id; }

private:
    uint32_t  bitRate_;
    FrameType frameType_;
    uint32_t  messageId_ = 0x100;

    void printFrame(const CANFrame& frame) const;
};
