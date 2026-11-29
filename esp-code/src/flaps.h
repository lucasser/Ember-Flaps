#include <Arduino.h>
#include <DRV8825.h>
#include "FS.h"
#include "LittleFS.h"
#include "Time.h"
#include "website.h"

class flaps {
	private:
		int Sopen;
		int Sclosed;

		DRV8825 motor;

		bool enabled   = false;
		bool direction = false;	 // false is open

		bool prevStatus = false;  // false is open

	public:
		void init(int dir, int step, int enable, int Sopen, int Sclosed) {
			this->Sopen	  = Sopen;
			this->Sclosed = Sclosed;
			pinMode(Sopen, INPUT);
			pinMode(Sclosed, INPUT);
			motor.begin(dir, step, enable);
		}

		bool active() { return !digitalRead(Sclosed); }

		bool tick() {
			bool toreturn = false;
			bool closed	  = !digitalRead(Sclosed);
			bool open	  = !digitalRead(Sopen);

			if (closed || open) {
				toreturn   = (open) ? prevStatus : !prevStatus;
				prevStatus = !open;
			}

			if (!enabled) {
				if (motor.isEnabled()) motor.disable();
				return toreturn;
			} else if (enabled && !motor.isEnabled()) {
				motor.enable();
			}

			if (direction) {
				if (closed) {
					enabled = false;
				} else {
					motor.setDirection(DRV8825_CLOCK_WISE);
					motor.step();
				}
			} else if (!direction) {
				if (open) {
					enabled = false;
				} else {
					motor.setDirection(DRV8825_COUNTERCLOCK_WISE);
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
			enabled	  = true;
			eventsObject.queueUp("logs");
		}
};