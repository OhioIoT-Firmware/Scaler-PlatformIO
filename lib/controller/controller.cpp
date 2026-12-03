

#include "Arduino.h"

#include "controller.h"

#include "ca_cert.h"
#include "device_id.h"
#include "events.h"
#include "router.h"
#include "metrics.h"
#include "monitor.h"
#include "mqtt.h"
#include "wifi_tools.h"



#ifndef CA_CERT
    #define CA_CERT OHIOIOT_CA_CERT
#endif


#ifndef MQTT_HOST
    #define MQTT_HOST "mqtt.ohioiot.com"
#endif


#ifndef MQTT_PORT
    #define MQTT_PORT 8883
#endif


char wifi_ssid[WIFI_SSID_LEN];	// defined in wifi_tools.h
char wifi_pass[WIFI_PASS_LEN];


Controller::Controller() {}

Controller controller;


static const char * std_subscription_list[] = {
	"~/~/command/+",
	"~/~/clear_counters",
	"~/~/restart",
	nullptr
};







void Controller::setup(const char * wifi_ssid, const char * wifi_pass, const char * mqtt_user, const char * mqtt_pass) {

    char deviceID[DEVICE_ID_LEN];
    device_id.get_or_set(deviceID);

	wifi_tools.begin(wifi_ssid, wifi_pass);

	mqtt.setup(MQTT_HOST, MQTT_PORT, mqtt_user, mqtt_pass, deviceID, CA_CERT); 

	monitor.setup(8000);

	if (strcmp(metrics.reset_reason, "BROWNOUT") == 0) {
		events.increment("wifi_brown_outs");
	}

	mqtt.set_std_subscriptions(std_subscription_list);

	router.set_clear_counter_handler([](const char* code) {
		events.reset_all();   // wipes everything including starts and brown_outs
		monitor.refresh_counters();
	});

	router.set_restart_handler([](const char* code) {
		Serial.println("\n\t### RESTARTING ###\n");
		events.flush();
		WiFi.disconnect();
		delay(100);
		ESP.restart();
	});
	mqtt.set_std_callback(router.main_handler);

}


static bool namespaces_sent = false;

void Controller::loop() {

	if (wifi_tools.is_connected) {

		mqtt.maintain();

		if (mqtt.is_connected) {

			monitor.send_heartbeat();

			if (!namespaces_sent) {
				mqtt.publish_namespaces();
				namespaces_sent = true;
			}

		}

	} else {
		
		wifi_tools.reconnect();
		if (wifi_tools.reconnect_attempted) events.increment_ram("wifi_retries");
		mqtt.report_disconnect();

	}

	static bool wifi_was_connected = false;
	static bool mqtt_was_connected = false;
	static bool mqtt_has_connected = false;

	if (wifi_was_connected && !wifi_tools.is_connected) {
		Serial.println("\n\twifi disconnected...\n");
		events.increment_ram("wifi_drops");
	}

	if (!wifi_was_connected && wifi_tools.is_connected) {
		events.flush();
	}

	if (mqtt_was_connected && !mqtt.is_connected) {
		events.increment("mqtt_drops");
	}

	if (!mqtt_was_connected && mqtt.is_connected) {
		if (mqtt_has_connected) events.increment("mqtt_reconnects");
		mqtt_has_connected = true;
	}
	
	wifi_was_connected = wifi_tools.is_connected;
	mqtt_was_connected = mqtt.is_connected;
	

}


