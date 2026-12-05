/**************************************************************************/
/*!
    @file     Adafruit_TSL2591.h
    @author   KT0WN (adafruit.com)

    This is a library for the Adafruit TSL2591 breakout board
    This library works with the Adafruit TSL2591 breakout
    ----> https://www.adafruit.com/products/1980

    Check out the links above for our tutorials and wiring diagrams
    These chips use I2C to communicate

    Adafruit invests time and resources providing this open source code,
    please support Adafruit and open-source hardware by purchasing
    products from Adafruit!
*/
/**************************************************************************/

#pragma once

#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif
#include <Wire.h>

#include "TSL2591/integration_time.h"
#include "TSL2591/persistance_filter.h"
#include "TSL2591/gain.h"

/**************************************************************************/
/*!
    @brief  Class that stores state and functions for interacting with TSL2591 Light Sensor
*/
/**************************************************************************/
class TSL2591
{
public:
    TSL2591();
    TSL2591(TwoWire *theWire);

    boolean begin(void);
    boolean begin(const uint8_t sda, const uint8_t scl);
    void end(void);

    bool ping(void);

    void enable(void);
    void enableOscilator(void);

    void disable(void);
    void disableOscilator(void);

    float calculateLux(uint16_t ch0, uint16_t ch1);
    void setGain(tsl2591Gain_t gain);
    void setTiming(tsl2591IntegrationTime_t integration);
    uint16_t getLuminosity(uint8_t channel);
    uint32_t getFullLuminosity();

    tsl2591IntegrationTime_t getTiming();
    tsl2591Gain_t getGain();

    // Interrupt
    void enableNPInterrupt(void);
    void enableALSInterrupt(void);
    
    void disableNPInterrupt(void);
    void disableALSInterrupt(void);

    void clearAllInterrupts(void);

    void setALSInterruptThreshold(uint16_t lowerThreshold, uint16_t upperThreshold, tsl2591Persist_t persist);
    void setNPInterruptThreshold(uint16_t lowerThreshold, uint16_t upperThreshold);

    void sleepAfterInterrupt();

    uint8_t getStatus();

private:
    bool isConnected;
    bool isEnabled;
    bool isMeassuring;

    tsl2591IntegrationTime_t integration;
    tsl2591Gain_t gain;

    TwoWire *i2c;

    uint8_t read8(uint8_t reg);
    uint16_t read16(uint8_t reg);
    void write8(uint8_t r, uint8_t v);
    void write8(uint8_t r);
    uint8_t readRegister8(const uint8_t cmd);
    uint16_t readRegister16(const uint8_t cmd);
    void writeRegister(const uint8_t regName, const uint8_t val);
};
