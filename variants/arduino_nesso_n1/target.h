#pragma once

#define RADIOLIB_STATIC_ONLY 1
#include <RadioLib.h>
#include <helpers/radiolib/RadioLibWrappers.h>
#include <helpers/radiolib/CustomSX1262Wrapper.h>
#include <helpers/AutoDiscoverRTCClock.h>
#ifdef ENV_SENSORS
  #include <helpers/sensors/EnvironmentSensorManager.h>
#else
  #include <helpers/SensorManager.h>
#endif
#include "NessoN1Board.h"

#ifdef DISPLAY_CLASS
  #include "NessoDisplay.h"
  #include "NessoExpander.h"
  #ifdef HAS_UI_TASK
    #include <UITask.h>
  #endif
#endif

extern NessoN1Board board;
extern WRAPPER_CLASS radio_driver;
extern AutoDiscoverRTCClock rtc_clock;
#ifdef ENV_SENSORS
  extern EnvironmentSensorManager sensors;
#else
  extern SensorManager sensors;
#endif

#ifdef DISPLAY_CLASS
  extern DISPLAY_CLASS display;
  extern NessoExpanderButton user_btn;
  #ifdef HAS_UI_TASK
    extern UITask ui_task;
  #endif
#endif

bool radio_init();
mesh::LocalIdentity radio_new_identity();
