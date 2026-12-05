#include "WString.h"
#include "esp32-hal.h"
#include <Arduino.h>

#include <config/default.cfg.h>
#include <debug/debugPrint.h>
#include <led/led.hpp>
#include <sd/sd.hpp>
#include <camera/camera.hpp>
#include <sensorTSL2591/sensorTSL2591.hpp>
/////////////////////////////////////////////////////////////////
RTC_DATA_ATTR bool inited = false;

uint8_t errorCode = 0;
#define ERROR_NONE  0b00
#define ERROR_SLEEP 0b01
#define ERROR_TIMER 0b10

#define CLEAR_ERROR errorCode = 0

#define SET_SLEEP_ERROR errorCode |= ERROR_SLEEP
#define SET_TIMER_ERROR errorCode |= ERROR_TIMER


/////////////////////////////////////////////////////////////////
LED led(DEBUG_LED_PIN);
SD sd;
Camera camera;
SensorTSL2591 sensor(PIN_SDA, 
                     PIN_SCL,
                     SENSOR_LOLIM,
                     SENSOR_HILIM);
/////////////////////////////////////////////////////////////////
void esp_awake()
{
  DEBUG_PRINTLN("Awake. Disabling interrupt");
  esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_ALL);
}
void esp_sleep()
{
  //set pin
  pinMode(PIN_INT, INPUT_PULLUP);
  // sleep mcu
  DEBUG_PRINTLN("Going to sleep. Enabling interrupt");
  gpio_pullup_en(PIN_INT);
  esp_sleep_enable_ext0_wakeup(PIN_INT, LOW);
  esp_deep_sleep_start();
}
void esp_timer_sleep()
{
  //TODO
  DEBUG_PRINTLN("Going to timer sleep");
  while(1) {}
}
/////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////
void testLoop();

void setup()
{
  // esp inter init
  delay(2000);
  bool retVal = false;

  #if DEBUG == 1
    Serial.begin(115200);
  #endif /* DEBUG */

  CLEAR_ERROR;
  if(inited)
  {
     DEBUG_PRINTLN("INITED WAKEUP");
     esp_awake();
     sensor.clearInterrupt(); // INT must be high before SD mount
  }
  else
  {
    DEBUG_PRINTLN("NOT INITED WAKEUP");
    if(!sensor.enableInterrupt())
    {
      DEBUG_PRINTLN("NO SENSOR");
      SET_SLEEP_ERROR;
      //esp_timer_sleep();
    }
    inited = true;
    esp_sleep();
  }

  // camera
  retVal = camera.init();
  if(!retVal) { SET_SLEEP_ERROR; }

  DEBUG_PRINTLN("Setup finished");
  DEBUG_PRINTLN("Retval: " + String(errorCode));

  testLoop();
}
void testLoop()
{
  if(errorCode & ERROR_TIMER)
  {
    DEBUG_PRINTLN("ERROR TIMER");
    esp_timer_sleep();
    //return;
  }
  if(errorCode & ERROR_SLEEP)
  {
    DEBUG_PRINTLN("ERROR SLEEP");
    esp_sleep();
    //return;
  }

  // maybe add error fatal ?
  if(!sd.createDirAndConnect())               { errorCode |= ERROR_SLEEP; }

  if(!camera.recordTimelapse([&](uint16_t size, const uint8_t* buf){
    return sd.storeBuffer(size,buf);}))
  { errorCode |= ERROR_SLEEP; }

  sd.closeDirAndDisconnect();
  sensor.enableInterrupt();
  esp_sleep();
}

void loop() {}