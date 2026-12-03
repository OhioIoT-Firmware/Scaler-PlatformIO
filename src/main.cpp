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

	}

}
