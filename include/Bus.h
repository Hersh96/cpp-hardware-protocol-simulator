#pragma once
#include "Device.h"
#include <vector>
#include <memory>
#include <string>

class Bus {
public:

    explicit Bus(std::string name);

    void addDevice(std::unique_ptr<Device> device);

    void initAll();

    void closeAll();

    void broadcast(const std::vector<uint8_t>& data);

    Device* getDevice(const std::string& name);

    void listDevices() const;

private:
    std::string                          name_;
    std::vector<std::unique_ptr<Device>> devices_;
};
