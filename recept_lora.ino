#include <HardwareSerial.h>

#define E220_RX 16    
#define E220_TX 17    
#define PINO_GND 19
#define PINO_GND2 18
#define LED_PIN 2

HardwareSerial e220Serial(2);

void setup() {
    Serial.begin(9600);       
    e220Serial.begin(9600, SERIAL_8N1, E220_RX, E220_TX);
    
    pinMode(PINO_GND, OUTPUT);
    digitalWrite(PINO_GND, LOW); 
    pinMode(PINO_GND2, OUTPUT);
    digitalWrite(PINO_GND2, LOW); 

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);
}

void loop() {
    if (e220Serial.available() > 0) {
        delay(50); 
        
        uint8_t data[128]; 
        int len = 0;

        while (e220Serial.available() > 0) {
            data[len++] = e220Serial.read();
        }

        if (len > 6 && data[0] == 'C' && data[1] == 'A' && data[2] == 'P' && data[3] == 'I') {
            digitalWrite(LED_PIN, HIGH);

            String payload = "";
            for (int i = 5; i < len - 3; i++) { 
                payload += (char)data[i]; 
            }

            uint8_t rssi = data[len - 1];
            int rssi_dbm = -(256 - rssi);
            
            int vel, ntc, cvt, odo, vib, rpm;
            sscanf(payload.c_str(), "%d,%d,%d,%d,%d,%d", &vel, &ntc, &cvt, &odo, &vib, &rpm);

            String saidaBox = String(vel) + "," + 
                              String(ntc) + "," + 
                              String(cvt) + "," + 
                              String(odo) + "," + 
                              String(vib) + "," + 
                              String(rssi_dbm) + "," + 
                              String(rpm);
            
            Serial.println(saidaBox); 

            delay(50); 
            digitalWrite(LED_PIN, LOW);
        }
    }
}