#include "mainserver.h"
#include "web_ui.h"
#include <WiFi.h>
#include <WebServer.h>

bool isAPMode = true;

WebServer server(80);

unsigned long connect_start_ms = 0;
bool connecting = false;

String mainPage()
{
	float temperature = glob_temperature;
	float humidity = glob_humidity;
	String led1 = is_task_1_running ? "ON" : "OFF";
	String led2 = is_task_2_running ? "ON" : "OFF";

  	return mainPageUI(led1, led2, temperature, humidity);
}

String settingsPage()
{
  	return settingsPageUI();
}

// ========== Handlers ==========
void handleRoot() { server.send(200, "text/html", mainPage()); }

void handleToggle()
{
  	int led = server.arg("led").toInt();
	if (led == 1)
	{
		is_task_1_running = !is_task_1_running;
		Serial.println("LED1 is now " + String(is_task_1_running ? "ON" : "OFF"));
	}
	else if (led == 2)
	{
		is_task_2_running = !is_task_2_running;
		Serial.println("LED2 is now " + String(is_task_2_running ? "ON" : "OFF"));
	}
	server.send(200, "application/json",
				"{\"led1\":\"" + String(is_task_1_running ? "ON" : "OFF") +
					"\",\"led2\":\"" + String(is_task_2_running ? "ON" : "OFF") + "\"}");
}

void handleSensors()
{
	float t = glob_temperature;
	float h = glob_humidity;
	String json = "{\"temp\":" + String(t) + ",\"hum\":" + String(h) + "}";
	server.send(200, "application/json", json);
}

void handleSettings() { server.send(200, "text/html", settingsPage()); }

void handleConnect()
{
	wifi_ssid = server.arg("ssid");
	wifi_password = server.arg("pass");
	server.send(200, "text/plain", "Connecting....");
	isAPMode = false;
	connecting = true;
	connect_start_ms = millis();
	connectToWiFi();
}

// ========== WiFi ==========
void setupServer()
{
	server.on("/", HTTP_GET, handleRoot);
	server.on("/toggle", HTTP_GET, handleToggle);
	server.on("/sensors", HTTP_GET, handleSensors);
	server.on("/settings", HTTP_GET, handleSettings);
	server.on("/connect", HTTP_GET, handleConnect);
	server.begin();
}

void startAP()
{
	WiFi.mode(WIFI_AP);
	WiFi.softAP(ssid.c_str(), password.c_str());
	Serial.print("AP IP address: ");
	Serial.println(WiFi.softAPIP());
	isAPMode = true;
	connecting = false;
}

void connectToWiFi()
{
	WiFi.mode(WIFI_STA);
	if (wifi_password.isEmpty())
	{
		WiFi.begin(wifi_ssid.c_str());
	}
	else
	{
		WiFi.begin(wifi_ssid.c_str(), wifi_password.c_str());
	}
	Serial.print("Connecting to: ");
	Serial.print(wifi_ssid.c_str());

	Serial.print(" Password: ");
	Serial.print(wifi_password.c_str());
}

// ========== Main task ==========
void main_server_task(void *pvParameters)
{
  	pinMode(BOOT_PIN, INPUT_PULLUP);

	startAP();
	setupServer();

	while (1)
	{
		server.handleClient();

		// BOOT Button to switch to AP Mode
		if (digitalRead(BOOT_PIN) == LOW)
		{
			vTaskDelay(100);
			if (digitalRead(BOOT_PIN) == LOW)
			{
				if (!isAPMode)
				{
					startAP();
					setupServer();
				}
			}
		}

		// STA Mode
		if (connecting)
		{
			if (WiFi.status() == WL_CONNECTED)
			{
				Serial.print("STA IP address: ");
				Serial.println(WiFi.localIP());
				isWifiConnected = true; // Internet access

				xSemaphoreGive(xBinarySemaphoreInternet);

				isAPMode = false;
				connecting = false;
			}
			else if (millis() - connect_start_ms > 10000)
			{ // timeout 10s
				Serial.println("WiFi connect failed! Back to AP.");
				startAP();
				setupServer();
				connecting = false;
				isWifiConnected = false;
			}
		}

		vTaskDelay(20); // avoid watchdog reset
	}
}