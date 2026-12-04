#include "Arduino.h"

#include "credentials.h"
#include "controller.h"

void setup() {

	Serial.begin(115200);
	Serial.println("\n\n\n+++++++++++  DEVICE BOOT  ++++++++++++++++++++++++++++++++++\n");

	controller.setup(WIFI_SSID, WIFI_PASS, MQTT_USER, MQTT_PASS);

}

void loop() {

	controller.loop();

	if (mqtt.is_connected) {

		static unsigned long last_publish_ms = 0;

		if (millis() - last_publish_ms >= 10000) {
			last_publish_ms = millis();
			// this is just a test topic and doesn't feed a graph
			mqtt.publish("~/~/test", "hello");
		}

	}

}
