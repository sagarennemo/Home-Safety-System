#ifndef ALARM_SYSTEM_H
#define ALARM_SYSTEM_H
#include <ChainableLED.h>

extern ChainableLED leds;
void determineSystemState();
void handleAlarmState();

#endif