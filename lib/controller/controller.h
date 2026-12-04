

#pragma once

#include <stdint.h>

#include "mqtt.h"
#include "router.h"


class Controller {

	public:

		Controller();

		void setup(const char *, const char *, const char *, const char *);				

		void loop();

	private:

		void _handle_ota_reporting();
		void _report_boot_ota_outcome();
		bool _boot_outcome_reported = false;


};


extern Controller controller;
