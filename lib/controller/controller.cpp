

#include "Arduino.h"

#include "controller.h"

#include "ca_cert.h"
#include "device_id.h"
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









void Controller::setup(const char * wifi_ssid, const char * wifi_pass, const char * mqtt_user, const char * mqtt_pass) {

    char deviceID[DEVICE_ID_LEN];
    device_id.get_or_set(deviceID);

	wifi_tools.begin(wifi_ssid, wifi_pass);

	mqtt.setup(MQTT_HOST, MQTT_PORT, mqtt_user, mqtt_pass, deviceID, CA_CERT); 

}


static bool namespaces_sent = false;

void Controller::loop() {

	if (wifi_tools.is_connected) {

		mqtt.maintain();

		if (mqtt.is_connected) {

			if (!namespaces_sent) {
				mqtt.publish_namespaces();
				namespaces_sent = true;
			}

		}

	} else {
		
		wifi_tools.reconnect();
		mqtt.report_disconnect();

	}


}


