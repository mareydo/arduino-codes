#pragma once


#include <TSL2591/TSL2591.hpp>
#include <cstdint>

class SensorTSL2591
{
    private:
        uint8_t pinSDA;
        uint8_t pinSCL;

        bool isConnected;

        uint16_t loLim;
        uint16_t hiLim;

        TSL2591 sensor;

    public:
        SensorTSL2591(const uint8_t,
                      const uint8_t,
                      const uint16_t,
                      const uint16_t);
        bool connect();
        void disconnect();
        
        bool enableInterrupt();
        bool clearInterrupt();
};