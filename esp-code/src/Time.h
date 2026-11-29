#include <Arduino.h>

inline std::pair<String, String> getDateTime() {
	struct tm timeinfo;
	if (!getLocalTime(&timeinfo)) {
		Serial.println("Failed to obtain time");
		return {};
	}
	char date[11];
	strftime(date, 11, "%F", &timeinfo);
	char time[5];
	strftime(time, 5, "%H%M", &timeinfo);
	return {String(date), String(time)};
}