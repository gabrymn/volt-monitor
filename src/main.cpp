#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include "../include/config.h"

const uint16_t kIrLed = 4; // Pin DAT del modulo trasmettitore IR
IRsend irsend(kIrLed);

const char* topic_cmd = "home/stove/cmd";
const char* topic_state   = "home/stove/state";

uint16_t TOGGLE[21] = {6708, 2494, 3372, 1692, 848, 830, 850, 1658, 1682, 800, 840, 1660, 840, 836, 840, 1688, 1684, 798, 1676, 1658, 1676}; // UNKNOWN 9EB58962
uint16_t P_UP[19] = {6778, 2336,  3446, 1510,  938, 712,  938, 1556,  4270, 686,  936, 716,  938, 1540,  3438, 692,  936, 714,  1774};  // UNKNOWN 2B890461
uint16_t P_DN[21] = {6700, 2406,  3366, 1580,  892, 756,  892, 1598,  2562, 732,  918, 726,  922, 696,  948, 1544,  2544, 1558,  904, 734,  1728};  // UNKNOWN BD1A8437
uint16_t T_UP[23] = {6710, 2352,  3422, 1562,  894, 732,  918, 1572,  1746, 758,  1720, 758,  892, 734,  924, 1554,  1744, 756,  892, 756,  892, 756,  1736};  // UNKNOWN 4B3AB9D1
uint16_t T_DN[19] = {6726, 2390,  3394, 1536,  944, 734,  916, 1576,  3394, 1538,  942, 736,  918, 1534,  4246, 1536,  190, 86,  1602};  // UNKNOWN 56631A11

WiFiClientSecure espClient;
PubSubClient client(espClient);

void callback(char* topic, byte* payload, unsigned int length) {
	
	String message;
	
	for (unsigned int i = 0; i < length; i++) {
		
		message += (char)payload[i];
	
	}
	
	message.trim();

	Serial.print("Received on [");
	Serial.print(topic);
	Serial.print("]: ");
	Serial.println(message);

	if (message == "TOGGLE") {
		
		Serial.println("Sending IR signal Micronova...");
		irsend.sendRaw(TOGGLE, sizeof(TOGGLE) / sizeof(TOGGLE[0]), 38);
		client.publish(topic_state, "Cmd TOGGLE sent");
	
	}else if (message == "POWER_UP") {
	
		Serial.println("Sending IR signal Micronova...");
		irsend.sendRaw(P_UP, sizeof(P_UP) / sizeof(P_UP[0]), 38);
		client.publish(topic_state, "Cmd POWER_UP sent");
  
	}else if (message == "POWER_DOWN") {
	
		Serial.println("Sending IR signal Micronova...");
		irsend.sendRaw(P_DN, sizeof(P_DN) / sizeof(P_DN[0]), 38);
		client.publish(topic_state, "Cmd POWER_DOWN sent");
  
	}else if (message == "TEMP_UP") {
	
		Serial.println("Sending IR signal Micronova...");
		irsend.sendRaw(T_UP, sizeof(T_UP) / sizeof(T_UP[0]), 38);
		client.publish(topic_state, "Cmd TEMP_UP sent");
	  
	}else if (message == "TEMP_DOWN") {
	
		Serial.println("Sending IR signal Micronova...");
		irsend.sendRaw(T_DN, sizeof(T_DN) / sizeof(T_DN[0]), 38);
		client.publish(topic_state, "Cmd TEMP_DOWN sent");
  		
	}else{
  		
		Serial.println("UNKNOWN COMMAND...");
		client.publish(topic_state, "UNKNOWN COMMAND");
	}
  
}


void setup() {
  Serial.begin(115200);
  irsend.begin();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi connected!");

  // Abilita TLS saltando la verifica del certificato root
  espClient.setInsecure();

  client.setServer(MQTT_HOST_E, MQTT_PORT_E);
  client.setCallback(callback);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Connection to MQTT (TLS)...");
    // Client ID univoco
    String clientId = "ESP32-Stove-" + String(random(0xffff), HEX);
    
    if (client.connect(clientId.c_str(), MQTT_USER_E, MQTT_PASS_E)) {
      Serial.println(" Connected!");
      client.subscribe(topic_cmd);
      client.publish(topic_state, "ESP32 Online");
    } else {
      Serial.print(" Failed, rc=");
      Serial.print(client.state());
      Serial.println(" — Retrying in 5 seconds...");
      delay(5000);
    }
  }
}


void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}

