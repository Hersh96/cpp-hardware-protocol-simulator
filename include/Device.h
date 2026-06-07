#pragma once
#include "Protocol.h"
#include "DataBuffer.h"
#include <memory>
#include <string>

class Device {
public:

    Device(std::string name, std::unique_ptr<Protocol> protocol, size_t bufferSize = 256);

    void begin();
    void end();
    void send(const std::vector<uint8_t>& data);
    std::vector<uint8_t> fetch(size_t numBytes);

    void poll(size_t numBytes);

    DataBuffer<uint8_t>& buffer() { return rxBuffer_; }
    const std::string&   name()   const { return name_; }

    Protocol& protocol() { return *protocol_; }

    friend std::ostream& operator<<(std::ostream& os, const Device& d) {
        os << "Device[" << d.name_ << "] via " << *d.protocol_;
        return os;
    }

private:
    std::string               name_;
    std::unique_ptr<Protocol> protocol_;
    DataBuffer<uint8_t>       rxBuffer_;
};
