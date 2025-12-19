#ifndef __TINY_ML__
#define __TINY_ML__

#ifndef ANALOG_MONITOR_H
#define ANALOG_MONITOR_H

#include <Arduino.h>

#include "dht_anomaly_model.h"
#include "global.h"

#include <ESP32Servo.h>
#include <Wire.h>
#include "LiquidCrystal_I2C.h"

// Global variables
extern float glob_analog_raw;
extern float glob_analog_voltage;


#include <TensorFlowLite_ESP32.h>
#include "tensorflow/lite/micro/all_ops_resolver.h"
#include "tensorflow/lite/micro/micro_error_reporter.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/system_setup.h"
#include "tensorflow/lite/schema/schema_generated.h"

void setupTinyML();
void tiny_ml_task(void *pvParameters);

// Task function
void analog_monitor(void *pvParameters);

#endif
#endif