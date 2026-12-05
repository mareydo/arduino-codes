#pragma once
/// Enumeration for the persistance filter (for interrupts)

enum tsl2591Persist_t
{
    TSL2591_PERSIST_EVERY             = 0x00, // Every ALS cycle generates an interrupt
    TSL2591_PERSIST_ANY               = 0x01, // Any value outside of threshold range
    TSL2591_PERSIST_2                 = 0x02, // 2 consecutive values out of range
    TSL2591_PERSIST_3                 = 0x03, // 3 consecutive values out of range
    TSL2591_PERSIST_5                 = 0x04, // 5 consecutive values out of range
    TSL2591_PERSIST_10                = 0x05, // 10 consecutive values out of range
    TSL2591_PERSIST_15                = 0x06, // 15 consecutive values out of range
    TSL2591_PERSIST_20                = 0x07, // 20 consecutive values out of range
    TSL2591_PERSIST_25                = 0x08, // 25 consecutive values out of range
    TSL2591_PERSIST_30                = 0x09, // 30 consecutive values out of range
    TSL2591_PERSIST_35                = 0x0A, // 35 consecutive values out of range
    TSL2591_PERSIST_40                = 0x0B, // 40 consecutive values out of range
    TSL2591_PERSIST_45                = 0x0C, // 45 consecutive values out of range
    TSL2591_PERSIST_50                = 0x0D, // 50 consecutive values out of range
    TSL2591_PERSIST_55                = 0x0E, // 55 consecutive values out of range
    TSL2591_PERSIST_60                = 0x0F, // 60 consecutive values out of range
};