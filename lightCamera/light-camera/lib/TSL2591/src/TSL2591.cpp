
#if defined(ESP8266) || defined(ESP32)
#include <pgmspace.h>
#else
#include <avr/pgmspace.h>
#endif
#if defined(__AVR__)
#include <util/delay.h>
#endif
#include <stdlib.h>

#include "TSL2591/TSL2591.hpp"

#include "TSL2591/values.h"
#include "TSL2591/register_map.h"

TSL2591::TSL2591()
    : isConnected{false}
    , isEnabled{false}
    , isMeassuring{false}
    , integration{TSL2591_INTEGRATIONTIME_100MS}
    , gain{TSL2591_GAIN_MED}
    , i2c(&Wire)
{}
TSL2591::TSL2591(TwoWire *theWire)
    : isConnected{false}
    , isEnabled{false}
    , isMeassuring{false}
    , integration{TSL2591_INTEGRATIONTIME_100MS}
    , gain{TSL2591_GAIN_MED}
    , i2c(theWire)
{}

bool TSL2591::begin()
{
  // pins defined in Wire.h
  return begin(SDA, SCL);
}

bool TSL2591::begin( const uint8_t sda, const uint8_t scl )
{
  if(isConnected) { return true; }
  isConnected = false;
  if(!i2c->begin(sda, scl))
  {
    return false;
  }
  isConnected = true;

  // Set default integration time and gain
  setTiming(integration);
  setGain(gain);

  // Note: by default, the device is in power down mode on bootup
  // disable();
  // you can enable it with
  // enable();

  return true;  
}

void TSL2591::end()
{
  if(!isConnected) { return; }
  i2c->end();
  isConnected = false;
}

bool TSL2591::ping()
{
  return readRegister8(TSL2591_REGISTER_DEVICE_ID) == TSL2591_ID;
}

void TSL2591::enable(void)
{
  if(isEnabled) { return; }
  isEnabled = false;
  // Enable the device by setting the control bit to 0x01
  uint8_t regVal = readRegister8(TSL2591_REGISTER_ENABLE);
  writeRegister(TSL2591_REGISTER_ENABLE, regVal | TSL2591_ENABLE_POWERON);
  
  isEnabled = true;
}

void TSL2591::enableOscilator(void)
{
  if(!isEnabled) { enable(); } // prevents invalid combination of states
  if(isMeassuring) { return; }
  isMeassuring = false;
  
  uint8_t regVal = readRegister8(TSL2591_REGISTER_ENABLE);
  writeRegister(TSL2591_REGISTER_ENABLE, regVal | TSL2591_ENABLE_AEN);

  // Wait x ms for ADC to complete
  for (uint8_t d = 0; d <= integration; d++)
  {
    delay(120);
  }
  
  isMeassuring = true;
}

void TSL2591::disable(void)
{
  if(!isEnabled) { return; }
  
  // Disable the device by setting the control bit to 0x00
  uint8_t regVal = readRegister8(TSL2591_REGISTER_ENABLE);
  writeRegister(TSL2591_REGISTER_ENABLE, regVal & ~TSL2591_ENABLE_POWERON);
  
  isEnabled = false;

  if(isMeassuring) { disableOscilator(); } // prevents invalid combination of states
}

void TSL2591::disableOscilator(void)
{
  if(!isMeassuring) { return; }

  // Disable the device by setting the control bit to 0x00
  uint8_t regVal = readRegister8(TSL2591_REGISTER_ENABLE);
  writeRegister(TSL2591_REGISTER_ENABLE, regVal & ~TSL2591_ENABLE_AEN);
  
  isMeassuring = false;
}

/************************************************************************/
/*!
    @brief  Setter for sensor light gain
    @param  gain {@link tsl2591Gain_t} gain value
*/
/**************************************************************************/
void TSL2591::setGain(tsl2591Gain_t newGain)
{
  gain = newGain;
  writeRegister(TSL2591_REGISTER_CONTROL, integration | gain);  
}

/************************************************************************/
/*!
    @brief  Getter for sensor light gain
    @returns {@link tsl2591Gain_t} gain value
*/
/**************************************************************************/
tsl2591Gain_t TSL2591::getGain()
{
  return gain;
}

/************************************************************************/
/*!
    @brief  Setter for sensor integration time setting
    @param integration {@link tsl2591IntegrationTime_t} integration time setting
*/
/**************************************************************************/
void TSL2591::setTiming(tsl2591IntegrationTime_t newIntegration)
{
  integration = newIntegration;
  writeRegister(TSL2591_REGISTER_CONTROL, integration | gain);
  
}

/************************************************************************/
/*!
    @brief  Getter for sensor integration time setting
    @returns {@link tsl2591IntegrationTime_t} integration time
*/
/**************************************************************************/
tsl2591IntegrationTime_t TSL2591::getTiming()
{
  return integration;
}

/************************************************************************/
/*!
    @brief  Calculates the visible Lux based on the two light sensors
    @param  ch0 Data from channel 0 (IR+Visible)
    @param  ch1 Data from channel 1 (IR)
    @returns Lux, based on AMS coefficients (or < 0 if overflow)
*/
/**************************************************************************/
float TSL2591::calculateLux(uint16_t ch0, uint16_t ch1)
{
  float atime, again;
  float cpl, lux1, lux2, lux;
  uint32_t chan0, chan1;

  // Check for overflow conditions first
  if ((ch0 == 0xFFFF) || (ch1 == 0xFFFF))
  {
    // Signal an overflow
    return -1;
  }

  // Note: This algorithm is based on preliminary coefficients
  // provided by AMS and may need to be updated in the future

  switch (integration)
  {
  case TSL2591_INTEGRATIONTIME_100MS:
    atime = 100.0F;
    break;
  case TSL2591_INTEGRATIONTIME_200MS:
    atime = 200.0F;
    break;
  case TSL2591_INTEGRATIONTIME_300MS:
    atime = 300.0F;
    break;
  case TSL2591_INTEGRATIONTIME_400MS:
    atime = 400.0F;
    break;
  case TSL2591_INTEGRATIONTIME_500MS:
    atime = 500.0F;
    break;
  case TSL2591_INTEGRATIONTIME_600MS:
    atime = 600.0F;
    break;
  default: // 100ms
    atime = 100.0F;
    break;
  }

  switch (gain)
  {
  case TSL2591_GAIN_LOW:
    again = 1.0F;
    break;
  case TSL2591_GAIN_MED:
    again = 25.0F;
    break;
  case TSL2591_GAIN_HIGH:
    again = 428.0F;
    break;
  case TSL2591_GAIN_MAX:
    again = 9876.0F;
    break;
  default:
    again = 1.0F;
    break;
  }

  // cpl = (ATIME * AGAIN) / DF
  cpl = (atime * again) / TSL2591_LUX_DF;

  // Original lux calculation (for reference sake)
  // lux1 = ( (float)ch0 - (TSL2591_LUX_COEFB * (float)ch1) ) / cpl;
  // lux2 = ( ( TSL2591_LUX_COEFC * (float)ch0 ) - ( TSL2591_LUX_COEFD * (float)ch1 ) ) / cpl;
  // lux = lux1 > lux2 ? lux1 : lux2;

  // Alternate lux calculation 1
  // See: https://github.com/adafruit/Adafruit_TSL2591_Library/issues/14
  lux = (((float)ch0 - (float)ch1)) * (1.0F - ((float)ch1 / (float)ch0)) / cpl;

  // Alternate lux calculation 2
  // lux = ( (float)ch0 - ( 1.7F * (float)ch1 ) ) / cpl;

  // Signal I2C had no errors
  return lux;
}

/************************************************************************/
/*!
    @brief  Reads the raw data from both light channels
    @returns 32-bit raw count where high word is IR, low word is IR+Visible
*/
/**************************************************************************/
uint32_t TSL2591::getFullLuminosity(void)
{

  // CHAN0 must be read before CHAN1
  // See: https://forums.adafruit.com/viewtopic.php?f=19&t=124176
  uint32_t x;
  uint16_t y;
  y = readRegister16(TSL2591_REGISTER_CHAN0_LOW);
  x = readRegister16(TSL2591_REGISTER_CHAN1_LOW);
  x <<= 16;
  x |= y;  

  return x;
}

/************************************************************************/
/*!
    @brief  Reads the raw data from the channel
    @param  channel Can be 0 (IR+Visible, 1 (IR) or 2 (Visible only)
    @returns 16-bit raw count, or 0 if channel is invalid
*/
/**************************************************************************/
uint16_t TSL2591::getLuminosity(uint8_t channel)
{
  uint32_t x = getFullLuminosity();

  if (channel == TSL2591_FULLSPECTRUM)
  {
    // Reads two byte value from channel 0 (visible + infrared)
    return (x & 0xFFFF);
  }
  else if (channel == TSL2591_INFRARED)
  {
    // Reads two byte value from channel 1 (infrared)
    return (x >> 16);
  }
  else if (channel == TSL2591_VISIBLE)
  {
    // Reads all and subtracts out just the visible!
    return ((x & 0xFFFF) - (x >> 16));
  }

  // unknown channel!
  return 0;
}

/************************************************************************/
/*!
    @brief  Set up the interrupt to go off when light level is outside the lower/upper range.
    @param  lowerThreshold Raw light data reading level that is the lower value threshold for interrupt
    @param  upperThreshold Raw light data reading level that is the higher value threshold for interrupt
    @param  persist How many counts we must be outside range for interrupt to fire, default is any single value
*/
/**************************************************************************/
void TSL2591::setALSInterruptThreshold(uint16_t lowerThreshold, uint16_t upperThreshold, tsl2591Persist_t persist = TSL2591_PERSIST_ANY)
{
  // CLEAR interrupt flags first
  clearAllInterrupts();
  delay(10);

  writeRegister(TSL2591_REGISTER_PERSIST_FILTER, persist);
  writeRegister(TSL2591_REGISTER_THRESHOLD_AILTL, lowerThreshold);
  writeRegister(TSL2591_REGISTER_THRESHOLD_AILTH, lowerThreshold >> 8);
  writeRegister(TSL2591_REGISTER_THRESHOLD_AIHTL, upperThreshold);
  writeRegister(TSL2591_REGISTER_THRESHOLD_AIHTH, upperThreshold >> 8);
  
}

void TSL2591::setNPInterruptThreshold(uint16_t lowerThreshold, uint16_t upperThreshold)
{
  // CLEAR interrupt flags first
  clearAllInterrupts();
  delay(10);

  writeRegister(TSL2591_REGISTER_THRESHOLD_NPAILTL, lowerThreshold);
  writeRegister(TSL2591_REGISTER_THRESHOLD_NPAILTH, lowerThreshold >> 8);
  writeRegister(TSL2591_REGISTER_THRESHOLD_NPAIHTL, upperThreshold);
  writeRegister(TSL2591_REGISTER_THRESHOLD_NPAIHTH, upperThreshold >> 8);
  
}

/************************************************************************/
/*!
    @brief  Clear interrupt status
*/
/**************************************************************************/
void TSL2591::enableNPInterrupt()
{
  uint8_t regVal = readRegister8(TSL2591_REGISTER_ENABLE);
  writeRegister(TSL2591_REGISTER_ENABLE, regVal | TSL2591_ENABLE_NPIEN);
}
void TSL2591::enableALSInterrupt()
{
  uint8_t regVal = readRegister8(TSL2591_REGISTER_ENABLE);
  writeRegister(TSL2591_REGISTER_ENABLE, regVal | TSL2591_ENABLE_AIEN);
}

void TSL2591::disableNPInterrupt()
{
  uint8_t regVal = readRegister8(TSL2591_REGISTER_ENABLE);
  writeRegister(TSL2591_REGISTER_ENABLE, regVal & ~TSL2591_ENABLE_NPIEN);
}
void TSL2591::disableALSInterrupt()
{
  uint8_t regVal = readRegister8(TSL2591_REGISTER_ENABLE);
  writeRegister(TSL2591_REGISTER_ENABLE, regVal & ~TSL2591_ENABLE_AIEN);
}

void TSL2591::sleepAfterInterrupt()
{
  uint8_t regVal = readRegister8(TSL2591_REGISTER_ENABLE);
  writeRegister(TSL2591_REGISTER_ENABLE, regVal | TSL2591_ENABLE_SAI);
}

void TSL2591::clearAllInterrupts()
{
  write8(TSL2591_CLEAR_INT);
}

/************************************************************************/
/*!
    @brief  Gets the most recent sensor event from the hardware status register.
    @return Sensor status as a byte. Bit 0 is ALS Valid. Bit 4 is ALS Interrupt. Bit 5 is No-persist Interrupt.
*/
/**************************************************************************/
uint8_t TSL2591::getStatus(void)
{
  uint8_t x;
  x = readRegister8(TSL2591_REGISTER_DEVICE_STATUS);
  
  return x;
}

uint8_t TSL2591::read8(uint8_t reg)
{
  uint8_t x;

  i2c->beginTransmission(TSL2591_ADDR);
  i2c->write(reg);
  i2c->endTransmission();

  i2c->requestFrom(TSL2591_ADDR, 1);
  x = i2c->read();

  return x;
}

uint16_t TSL2591::read16(uint8_t reg)
{
  uint16_t x;
  uint16_t t;

  i2c->beginTransmission(TSL2591_ADDR);
  i2c->write(reg);
  i2c->endTransmission();

  i2c->requestFrom(TSL2591_ADDR, 2);
  t = i2c->read();
  x = i2c->read();

  x <<= 8;
  x |= t;
  return x;
}

void TSL2591::write8(uint8_t reg, uint8_t value)
{
  i2c->beginTransmission(TSL2591_ADDR);
  i2c->write(reg);
  i2c->write(value);
  i2c->endTransmission();
}

void TSL2591::write8(uint8_t reg)
{
  i2c->beginTransmission(TSL2591_ADDR);
  i2c->write(reg);
  i2c->endTransmission();
}

uint8_t TSL2591::readRegister8(const uint8_t cmd)
{
  return read8(TSL2591_COMMAND_BIT | cmd);
}

uint16_t TSL2591::readRegister16(const uint8_t cmd)
{
  return read16(TSL2591_COMMAND_BIT | cmd);
}

void TSL2591::writeRegister(const uint8_t regName, const uint8_t val)
{
  write8(TSL2591_COMMAND_BIT | regName, val);
}
