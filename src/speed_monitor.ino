#include <TinyGPSPlus.h>
#include <HardwareSerial.h>

#define SPEED_LIMIT_KMH 15
#define GPS_RX_PIN 16
#define GPS_TX_PIN 17
#define GPS_BAUD 9600

TinyGPSPlus gps;
HardwareSerial gpsSerial(2);  // UART2

void setup() {
    Serial.begin(115200);
    gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
    Serial.println("Speed monitor started.");
}

void loop() {
    while (gpsSerial.available()) {
        char c = gpsSerial.read();
        Serial.print(c);  // print every byte received from the GPS chip
        gps.encode(c);
    }

    if (gps.speed.isUpdated()) {
        float speed = gps.speed.kmph();
        Serial.print("Speed: ");
        Serial.print(speed);
        Serial.println(" km/h");

        if (speed > SPEED_LIMIT_KMH) {
            Serial.print("SPEED EXCEEDED: ");
            Serial.print(speed);
            Serial.print(" km/h at (");
            Serial.print(gps.location.lat(), 6);
            Serial.print(", ");
            Serial.print(gps.location.lng(), 6);
            Serial.println(")");
        }
    }
}