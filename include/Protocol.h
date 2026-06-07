#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <iostream>

class Protocol {
public:

    virtual void init() = 0;

    virtual void close() = 0;

    virtual void transmit(const std::vector<uint8_t>& data) = 0;

    virtual std::vector<uint8_t> receive(size_t numBytes) = 0;

    virtual std::string name() const = 0;

    virtual bool isReady() const = 0;

    virtual ~Protocol() = default;

    friend std::ostream& operator<<(std::ostream& os, const Protocol& p) {
        os << "[" << p.name() << "] ready=" << (p.isReady() ? "true" : "false");
        return os;
    }

protected:

    bool ready_ = false;
};
