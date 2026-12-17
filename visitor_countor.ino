#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd (0x27, 16, 2);
const int irPin1 = 2; // Entrance IR sensor
const int irPin2 = 3; // Exit IR sensor
const int voiceEnterPin = 4; // APR33A3 Channel 1 (Entry)
const int voiceExitPin = 5; // APR33A3 Channel 2 (Exit)
int in_count = 0;
int out_count = 0;
int current_count = 0;
const unsigned long timeout = 1000; // Timeout period in ms
void setup () {
    Serial.begin(9600); // For debugging
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("IN: 0 OUT: 0");
    lcd.setCursor(0, 1);
    lcd.print("Current: 0");
    pinMode(irPin1, INPUT_PULLUP);
    pinMode(irPin2, INPUT_PULLUP);
    pinMode(voiceEnterPin, OUTPUT);
    pinMode(voiceExitPin, OUTPUT);
    digitalWrite(voiceEnterPin, HIGH); // Keep voice pins HIG
    digitalWrite(voiceExitPin, HIGH);
}
void loop() {
    // Check for entry (Sensor1 then Sensor2)
    if (digitalRead(irPin1) == LOW) {
        Serial.println("Sensor 1 triggered");
        unsigned long startTime = millis();
        while ((millis() - startTime) < timeout) {
            if (digitalRead(irPin2) == LOW) {
                Serial.println("Entry detected");
                ++in_count;
                updateDisplay();
                playVoice(voiceEnterPin); // Play entry voice
                delay (500); // Prevent double count
                break;
            }
        }
        // Wait for both sensors to reset

        while (digitalRead(irPin1) == LOW || digitalRead(irPin2) == LOW);
        delay (300);
    }

    // Check for exit (Sensor2 then Sensor1)

    else if (digitalRead(irPin2) == LOW) {
        Serial.println("Sensor 2 triggered");
        unsigned long startTime = millis();
        while ((millis() - startTime) < timeout) {
            if (digitalRead(irPin1) == LOW) {
                if (out_count < in_count) {
                    Serial.println("Exit detected");
                    ++out_count;
                    updateDisplay();
                    playVoice(voiceExitPin); // Play exit voice
                    delay(500); // Prevent double count
                }
                break;
            }
        }
        // Wait for both sensors to reset
        while (digitalRead(irPin1) == LOW || digitalRead(irPin2) == LOW);
        delay (300);
    }
}
void updateDisplay() {
    current_count = in_count - out_count;
    lcd.setCursor(4, 0);
    lcd.print(" "); // Clear previous IN
    lcd.setCursor(4, 0);
    lcd.print(in_count);
    lcd.setCursor(13, 0);
    lcd.print(" "); // Clear previous OUT
    lcd.setCursor(13, 0);
    lcd.print(out_count);
    lcd.setCursor(9, 1);
    lcd.print(" "); // Clear previous current count
    lcd.setCursor(9, 1);
    lcd.print(current_count);
}
void playVoice(int pin) {
    digitalWrite(pin, LOW); // Trigger the voice playback
    delay (100);        // Hold LOW for at least 50-100 ms
    digitalWrite(pin, HIGH); // Release the pin
}
