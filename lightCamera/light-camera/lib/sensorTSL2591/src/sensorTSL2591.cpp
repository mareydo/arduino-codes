#include "esp32-hal-gpio.h"
#include <sensorTSL2591/sensorTSL2591.hpp>

#include <debug/debugPrint.h>

SensorTSL2591::SensorTSL2591(const uint8_t SDA,
                             const uint8_t SCL,
                             const uint16_t lolim,
                             const uint16_t hilim)
                : pinSDA{SDA}
                , pinSCL{SCL}
                , isConnected{false}
                , loLim{lolim}
                , hiLim{hilim}
                {}

bool SensorTSL2591::connect()
{
    if(isConnected) { return true; }
    isConnected = false;
    if(!sensor.begin(pinSDA, pinSCL))
    {
        DEBUG_PRINTLN("[Sensor]: Sensor begin failed");
        return false;
    }
    if(!sensor.ping())
    {
        DEBUG_PRINTLN("[Sensor]: Sensor ping failed");
        return false;
    }
    isConnected = true;
    DEBUG_PRINTLN("[Sensor]: Sensor Connected");
    return true;
}

void SensorTSL2591::disconnect()
{
    if(!isConnected) { return; }
    sensor.end();
    isConnected = false;
    DEBUG_PRINTLN("[Sensor]: Sensor Disconnected");
}

bool SensorTSL2591::enableInterrupt()
{
    if(!connect()) { return false; }
    sensor.enable();
    sensor.enableOscilator();
    sensor.setALSInterruptThreshold(loLim, hiLim, TSL2591_PERSIST_5);
    sensor.enableALSInterrupt();
    sensor.sleepAfterInterrupt();
    disconnect();
    return true;
}

// Releases INT (GPIO13 = SD DAT3). Held low, the card enters SPI mode -> mount 0x107.
bool SensorTSL2591::clearInterrupt()
{
    if(!connect()) { return false; }
    sensor.clearAllInterrupts();
    sensor.end();
    disconnect();
    return true;
}
















// void SensorTSL2591::disconnect()
// {
//     if(!isConnected) { return;}
//     sensor.end();
//     isConnected = false;
//     DEBUG_PRINTLN("[Sensor]: Sensor Disconnected");
// }

// void SensorTSL2591::disable()
// {
//     if(!isConnected) { return; }
//     sensor.disable();
// }

// bool SensorTSL2591::enableInterrupt()
// {
//     if(!connected()) { return false; }
//     sensor.enable();
//     sensor.setALSInterruptThreshold(loLim, hiLim)
//     sensor.enableALSInterrupt();
//     DEBUG_PRINTLN("[Sensor]: Interrupt enabled for" + String(loLim) + " " + String(hiLim));
//     return true;
// }



// bool SensorTSL2591::isOutsideBounds()
// {
//     // TODO
//     if(!connect()) { return false; }
//     uint32_t raw = sensor.getLuminosity(TSL2591_FULLSPECTRUM);

//     uint16_t lb = raw & 0xFFFF;
//     if((lb == 0xFFFF)||(lb == 0x0)) 
//     {
//         DEBUG_PRINTLN("[Sensor]: Invalid Bounds reading value");
//         return false;
//     }
//     //DEBUG_PRINTLN(lb);
//     DEBUG_PRINTLN("[Sensor]: Is outside bound " + String(lb <= loLim || lb >= hiLim));
//     return lb <= loLim || lb >= hiLim;
// }

// bool SensorTSL2591::ping()
// {
//     return sensor.ping();
// }





// // void SensorTSL2591::printLux()
// // {
// //     uint32_t raw = sensor.getLuminosity(TSL2591_FULLSPECTRUM);
// //     uint16_t lb = raw & 0xFFFF;
// //     uint16_t ub = raw >> 16;
// //     DEBUG_PRINTLN("[Sensor]: lux: " + String(sensor.calculateLux(lb,ub)));
// //     DEBUG_PRINTLN("[Sensor]: lb,ub:" +String(lb) + " " + String(ub));
// // }
