#pragma once
// Enumeration for the sensor gain
enum tsl2591Gain_t
{
    TSL2591_GAIN_LOW                  = 0x00,    /// low gain (1x)
    TSL2591_GAIN_MED                  = 0x10,    /// medium gain (25x)
    TSL2591_GAIN_HIGH                 = 0x20,    /// medium gain (428x)
    TSL2591_GAIN_MAX                  = 0x30,    /// max gain (9876x)
};