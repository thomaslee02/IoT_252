#include "global.h"

float glob_temperature = 0;
float glob_humidity = 0;
int glob_var = 0;
bool is_task_1_running = true;
bool is_task_2_running = true;

String ssid = "ESP32-YOUR NETWORK HERE!!!";
String password = "12345678";
String wifi_ssid = "abcde";
String wifi_password = "123456789";
boolean isWifiConnected = false;
SemaphoreHandle_t xBinarySemaphoreInternet = xSemaphoreCreateBinary();