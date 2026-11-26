
/*
 * Project: Electric Vehicle Wireless Charging Station
 * Controller: ATmega328P
 * IDE: Arduino IDE
 *
 * Main functions:
 * 1. Vehicle detection using ultrasonic sensor.
 * 2. Transmitter activation using relay.
 * 3. Charging status display using 16x2 LCD.
 * 4. Serial monitoring for debugging.
 *
 * Wireless power transfer is handled by the
 * external transmitter and receiver power circuits.
 */

#include <LiquidCrystal.h>

// LCD pin configuration
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Ultrasonic sensor
#define TRIG_PIN 9
#define ECHO_PIN 10

// Transmitter relay
#define RELAY_PIN 7

// Vehicle detection distance
#define DETECTION_LIMIT 20.0

// Relay logic (change if active LOW module)
#define RELAY_ON HIGH
#define RELAY_OFF LOW

bool chargingStatus = false;

unsigned long lastDisplayUpdate = 0;

// Measure distance using HC-SR04
float getDistance()
{
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);

    digitalWrite(TRIG_PIN, LOW);

    unsigned long duration =
        pulseIn(ECHO_PIN, HIGH, 30000UL);

    // No valid echo received
    if (duration == 0)
    {
        return -1;
    }

    float distance = duration * 0.0343 / 2.0;

    return distance;
}

// Enable wireless transmitter
void startCharging()
{
    digitalWrite(RELAY_PIN, RELAY_ON);

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Vehicle Detected");

    lcd.setCursor(0, 1);
    lcd.print("Charging ON");

    Serial.println("Vehicle Detected");
    Serial.println("Wireless Charging ON");

    chargingStatus = true;
}

// Disable wireless transmitter
void stopCharging()
{
    digitalWrite(RELAY_PIN, RELAY_OFF);

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("No Vehicle");

    lcd.setCursor(0, 1);
    lcd.print("Charging OFF");

    Serial.println("Vehicle Not Detected");
    Serial.println("Wireless Charging OFF");

    chargingStatus = false;
}

void setup()
{
    // Configure GPIO
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);

    pinMode(RELAY_PIN, OUTPUT);

    // Keep transmitter disabled initially
    digitalWrite(RELAY_PIN, RELAY_OFF);

    // Initialize serial communication
    Serial.begin(9600);

    // Initialize LCD
    lcd.begin(16, 2);

    lcd.setCursor(0, 0);
    lcd.print("EV Wireless");

    lcd.setCursor(0, 1);
    lcd.print("Charging Station");

    delay(2000);

    stopCharging();

    Serial.println("System Initialized");
}

void loop()
{
    float distance = getDistance();

    Serial.print("Measured Distance: ");

    if (distance < 0)
    {
        Serial.println("No Echo");
    }
    else
    {
        Serial.print(distance);
        Serial.println(" cm");
    }

    // Check vehicle presence
    bool vehiclePresent =
        (distance > 0 &&
         distance <= DETECTION_LIMIT);

    // Activate transmitter when vehicle arrives
    if (vehiclePresent && !chargingStatus)
    {
        startCharging();
    }

    // Deactivate transmitter when vehicle leaves
    else if (!vehiclePresent && chargingStatus)
    {
        stopCharging();
    }

    delay(200);
}

