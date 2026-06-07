#include <iostream>
#include <memory>

#include "include/Bus.h"
#include "include/Device.h"
#include "include/UART.h"
#include "include/I2C.h"
#include "include/SPI.h"
#include "include/GPIO.h"
#include "include/CAN.h"
#include "include/DOI.h"
#include "include/DataBuffer.h"

int main() {
    std::cout << "=== Hardware Protocol Simulator ===\n\n";

    auto tempSensor = std::make_unique<Device>(
        "TempSensor",
        std::make_unique<I2C>(0x48, I2C::Speed::FAST)
    );

    auto spiFlash = std::make_unique<Device>(
        "SPIFlash",
        std::make_unique<SPI>(4, 8000000, SPI::Mode::MODE0)
    );

    auto canNode = std::make_unique<Device>(
        "CANNode",
        std::make_unique<CAN>(500000)
    );

    auto debugPort = std::make_unique<Device>(
        "DebugUART",
        std::make_unique<UART>(115200)
    );

    auto relayBank = std::make_unique<Device>(
        "RelayBank",
        std::make_unique<DOI>(8, DOI::VoltageLevel::INDUSTRIAL_24V)
    );

    auto dataReadyPin = std::make_unique<GPIO>(5, GPIO::Direction::INPUT);
    dataReadyPin->init();

    dataReadyPin->attachInterrupt(GPIO::InterruptEdge::RISING, []() {
        std::cout << "  >> Interrupt: new sensor data ready!\n";
    });

    Bus systemBus("SystemBus");
    systemBus.addDevice(std::move(tempSensor));
    systemBus.addDevice(std::move(spiFlash));
    systemBus.addDevice(std::move(canNode));
    systemBus.addDevice(std::move(debugPort));
    systemBus.addDevice(std::move(relayBank));

    systemBus.initAll();

    systemBus.listDevices();

    std::cout << "\n--- Sensor Read Cycle ---\n";

    dataReadyPin->simulateTrigger();

    auto* sensor = systemBus.getDevice("TempSensor");
    if (sensor) {

        auto& i2c = static_cast<I2C&>(sensor->protocol());
        auto rawTemp = i2c.writeRead(0x00, 2);
        std::cout << "  Raw temp bytes: 0x" << std::hex
                  << static_cast<int>(rawTemp[0]) << " 0x"
                  << static_cast<int>(rawTemp[1]) << std::dec << "\n";
    }

    auto* flash = systemBus.getDevice("SPIFlash");
    if (flash) flash->send({0x02, 0x00, 0x00, 0x00, 0xAB, 0xCD});

    auto* can = systemBus.getDevice("CANNode");
    if (can) {
        static_cast<CAN&>(can->protocol()).setMessageId(0x200);
        can->send({0xAB, 0xCD});
    }

    auto* uart = systemBus.getDevice("DebugUART");
    if (uart) uart->send({'O', 'K', '\n'});

    std::cout << "\n--- DataBuffer<uint8_t> demo ---\n";
    DataBuffer<uint8_t> buf(16);
    buf.pushAll({0x01, 0x02, 0x03, 0x04});
    std::cout << buf << "\n";
    auto popped = buf.popAll();
    std::cout << "Popped " << popped.size() << " bytes.\n";

    std::cout << "\n--- Industrial Relay Control (DOI) ---\n";
    auto* relays = systemBus.getDevice("RelayBank");
    if (relays) relays->send({1, 0, 1, 0, 0, 0, 0, 1});

    systemBus.closeAll();
    dataReadyPin->close();

    std::cout << "\n=== Simulation complete ===\n";
    return 0;
}
