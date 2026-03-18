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
// the physical hardware GPS module (NEO 6M GPS Module)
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
// it will remain stuck forever. We need to add a "watchdog" timer to prevent this.
void loop() {
    // this while loop checks if there are bytes available to consume
    // in the gpsSerial buffer. It will keep iterating until all are read().
    while (gpsSerial.available()) {
        // reads and consumes an individual character from the buffer/data stream
        // provided by the GPS module
        char c = gpsSerial.read();
        // We then feed each read character into TinyGPSPluse. 
        // TinyGPSPlus builds up the NMEA sentence internally character by character,
        // and once it receives a complete sentence it parses it 
        // this allows us to easily extract the speed, coordinates etc. so they become 
        // available through methods like gps.speed.kmph(), gps.location.lat() etc. which
        // we will use below.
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