#include <Arduino.h>
#include <DRV8825.h>
#include "FS.h"
#include "LittleFS.h"
#include "Time.h"
#include "esp32-hal-gpio.h"
#include "esp32-hal-log.h"
#include "esp32-hal.h"
#include "website.h"

class flaps {
	private:
		int Sopen;
		int Sclosed;

		int relay1;
		int relay2;

		DRV8825 motor;

		bool enabled   = false;
		bool direction = false;	 // false is open

		bool prevStatus = false;  // false is open

		unsigned long lastRunTime;

	public:
		void init(int dir,
				  int step,
				  int enable,
				  int Sopen,
				  int Sclosed,
				  int relay1,
				  int relay2) {
			this->Sopen	  = Sopen;
			this->Sclosed = Sclosed;

			this->relay1 = relay1;
			this->relay2 = relay2;

			pinMode(relay1, OUTPUT);
			pinMode(relay2, OUTPUT);

			pinMode(Sopen, INPUT);
			pinMode(Sclosed, INPUT);
			motor.begin(dir, step, enable);
		}

		bool active() { return prevStatus; }

		bool tick() {
			bool toreturn = false;
			bool closed	  = !digitalRead(Sclosed);
			bool open	  = !digitalRead(Sopen);

			if (closed || open) {
				toreturn   = (open) ? prevStatus : !prevStatus;
				prevStatus = !open;
			}

			if (!enabled) {
				if (motor.isEnabled()) disable();
				return toreturn;
			} else if (enabled && !motor.isEnabled()) {
				enable();
			}

			if (millis() - lastRunTime < 5) { return toreturn; }
			lastRunTime = millis();

			if (direction) {
				if (closed) {
					enabled = false;
				} else {
					motor.step();
				}
			} else if (!direction) {
				if (open) {
					enabled = false;
				} else {
					motor.step();
				}
			}
			return toreturn;
		}

		void activate(String trigger, bool close = true) {
			auto date = getDateTime();
			Serial.println(date.first);
			Serial.println(date.second);
			File logs = LittleFS.open("/logs.csv", "a");
			logs.println(date.first + "," + date.second + ","
						 + ((close) ? "true" : "false") + "," + trigger);
			logs.close();
			direction = close;
			motor.setDirection(close);
			enabled = true;
			eventsObject.queueUp("logs");
		}

	private:
		void enable() {
			motor.enable();
			digitalWrite(relay1, HIGH);
			digitalWrite(relay2, HIGH);
		}

		void disable() {
			motor.disable();
			digitalWrite(relay1, LOW);
			digitalWrite(relay2, LOW);
		}
};