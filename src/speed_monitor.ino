// we need to import external libraries that we will use in our code
#include <TinyGPSPlus.h>
#include <HardwareSerial.h>

// here we set the threshold for the speed. If it is exceeded, we will send an alert.
#define SPEED_LIMIT_KMH 15
// This is one of the pins on the physical board that we plug the gps module into.
// This one is the receive pin.
#define GPS_RX_PIN 16
// This is one of the pins on the physical board that we plug the gps module into.
// This one is the transmit or send pin.
#define GPS_TX_PIN 17
// The speed at which data is transmitted between the ESP32 and the GPS module. 
// 9600 means 9600 bits per second. Both devices have to use the same value or they 
// can't communicate. The GPS module uses a baud rate of 9600 by default. 
#define GPS_BAUD 9600

// This library just makes it easy to parse the data stream coming from
// the physical hardware GPS module (NEO 6M GPS Module).
// Documentation: https://docs.arduino.cc/libraries/tinygpsplus/
TinyGPSPlus gps;

// This is the physical gps module hardware connection to our board (ESP32 Development Board). 
// From this port, we receive the data stream from the hardware GPS module.
HardwareSerial gpsSerial(2);  // UART2

// a function that runs once when the board powers on, before the main loop starts.
void setup() {
    // opens the serial connection between the ESP32 and your PC over USB 
    // at 115200 baud, so you can see printed output in the Serial Monitor.
    Serial.begin(115200);
    // opens the serial connection to the GPS module on UART2, at 9600 baud, using GPIO16 and GPIO17.
    gpsSerial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
    // this is just a print statement logging that we will start loop() below
    Serial.println("Initiating infinite program loop...");
}

// this loop will run repeatedly forever whenever the board is powered on.
// TODO: Currently, if the program gets stuck in the loop for some reason,
// it will remain stuck forever. We need to add a "watchdog" timer to prevent this
// which I will explain later.
void loop() {
    // the data received from the GPS module is in the form of
    // NMEA-0183 Sentences for GPS Receivers. You can see how these sentences look
    // and what the contain here: https://w3.cs.jmu.edu/bernstdh/web/common/help/nmea-sentences.php

    // so here we are extracting the NMEA sentence from the gps data stream
    String sentence = gpsSerial.readStringUntil('\n');

    // we only care about the GPRMC sentences because those are the ones that
    // contain the speed data. Check the documentation in the link above.
    if (sentence.startsWith("$GPRMC")) {
        Serial.println(sentence);
        // we can only encode it into the gps library one character
        // at a time. Not the full sentence all at once.. So we have to
        // loop through the characters of the sentence and encode them individually.
        for (int i = 0; i < sentence.length(); i++) {
            gps.encode(sentence[i]);
        }

        // we then extract the speed from the encoded sentence in kmph (it is originally in knots per hour)
        float speed = gps.speed.kmph();
        // then we check if it exceeds our defined speed limit, and if it does
        // we need to notify the driver & the admin.
        if (speed > SPEED_LIMIT_KMH) {
            Serial.print("SPEED LIMIT EXCEEDED!:");
            Serial.print(speed);
            Serial.println();
            
            // TODO: Logic to notify driver & admin goes HERE -- Leamor & Vina will do this part :)

        }
    }
}
