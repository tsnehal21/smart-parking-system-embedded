#include <Arduino.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>

// ---------- PARKING SLOT SENSORS ----------

#define S1_TRIG 2
#define S1_ECHO 3

#define S2_TRIG 4
#define S2_ECHO 5

#define S3_TRIG 6
#define S3_ECHO 7

#define S4_TRIG 8
#define S4_ECHO 9

// ---------- ENTRY SENSOR ----------

#define ENTRY_TRIG 10
#define ENTRY_ECHO 11

// ---------- SERVOS ----------

#define ENTRY_SERVO 12
#define EXIT_SERVO 13

// ---------- EXIT SENSOR ----------

#define EXIT_TRIG A0
#define EXIT_ECHO A1

// ---------- BUZZER ----------

#define BUZZER A2

// ---------- SETTINGS ----------

#define OCCUPIED_DISTANCE 20
#define VEHICLE_DISTANCE 15

// ---------- OBJECTS ----------

Servo entryBarrier;
Servo exitBarrier;

LiquidCrystal_I2C lcd(0x27, 16, 2);


// ---------- ULTRASONIC FUNCTION ----------

long getDistance(int trigPin, int echoPin)
{
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 30000);

    if (duration == 0)
    {
        return 999;
    }

    return duration * 0.034 / 2;
}


// ---------- SETUP ----------

void setup()
{
    Serial.begin(9600);

    // Slot sensors
    pinMode(S1_TRIG, OUTPUT);
    pinMode(S1_ECHO, INPUT);

    pinMode(S2_TRIG, OUTPUT);
    pinMode(S2_ECHO, INPUT);

    pinMode(S3_TRIG, OUTPUT);
    pinMode(S3_ECHO, INPUT);

    pinMode(S4_TRIG, OUTPUT);
    pinMode(S4_ECHO, INPUT);

    // Entry
    pinMode(ENTRY_TRIG, OUTPUT);
    pinMode(ENTRY_ECHO, INPUT);

    // Exit
    pinMode(EXIT_TRIG, OUTPUT);
    pinMode(EXIT_ECHO, INPUT);

    // Buzzer
    pinMode(BUZZER, OUTPUT);

    // Servos
    entryBarrier.attach(ENTRY_SERVO);
    exitBarrier.attach(EXIT_SERVO);

    entryBarrier.write(0);
    exitBarrier.write(0);

    // LCD
    lcd.init();
    lcd.backlight();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SMART PARKING");

    lcd.setCursor(0, 1);
    lcd.print("SYSTEM READY");

    delay(2000);

    lcd.clear();

    Serial.println("==============================");
    Serial.println("     SMART PARKING SYSTEM");
    Serial.println("==============================");
    Serial.println("System Ready");
}


// ---------- MAIN LOOP ----------

void loop()
{
    // Read parking slots

    long d1 = getDistance(S1_TRIG, S1_ECHO);
    delay(40);

    long d2 = getDistance(S2_TRIG, S2_ECHO);
    delay(40);

    long d3 = getDistance(S3_TRIG, S3_ECHO);
    delay(40);

    long d4 = getDistance(S4_TRIG, S4_ECHO);
    delay(40);

    // Determine slot status

    bool slot1 = d1 < OCCUPIED_DISTANCE;
    bool slot2 = d2 < OCCUPIED_DISTANCE;
    bool slot3 = d3 < OCCUPIED_DISTANCE;
    bool slot4 = d4 < OCCUPIED_DISTANCE;

    // Count available spaces

    int available = 0;

    if (!slot1)
        available++;

    if (!slot2)
        available++;

    if (!slot3)
        available++;

    if (!slot4)
        available++;


    // ---------- LCD ----------

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Available: ");
    lcd.print(available);

    lcd.setCursor(0, 1);

    if (available == 0)
    {
        lcd.print("PARKING FULL");

        tone(BUZZER, 1000, 300);
    }
    else
    {
        lcd.print("Slots Available");
    }


    // ---------- SERIAL MONITOR ----------

    Serial.println("------------------------------");

    Serial.print("Slot 1: ");
    Serial.println(slot1 ? "OCCUPIED" : "AVAILABLE");

    Serial.print("Slot 2: ");
    Serial.println(slot2 ? "OCCUPIED" : "AVAILABLE");

    Serial.print("Slot 3: ");
    Serial.println(slot3 ? "OCCUPIED" : "AVAILABLE");

    Serial.print("Slot 4: ");
    Serial.println(slot4 ? "OCCUPIED" : "AVAILABLE");

    Serial.print("Available Spaces: ");
    Serial.println(available);


    // ---------- ENTRY ----------

    long entryDistance = getDistance(ENTRY_TRIG, ENTRY_ECHO);

    if (entryDistance < VEHICLE_DISTANCE)
    {
        if (available > 0)
        {
            Serial.println("Vehicle detected at ENTRY");
            Serial.println("Opening ENTRY barrier");

            entryBarrier.write(90);

            delay(3000);

            entryBarrier.write(0);

            Serial.println("ENTRY barrier closed");
        }
        else
        {
            Serial.println("PARKING FULL");
            Serial.println("ENTRY barrier remains closed");

            tone(BUZZER, 1200, 500);
        }
    }


    // ---------- EXIT ----------

    long exitDistance = getDistance(EXIT_TRIG, EXIT_ECHO);

    if (exitDistance < VEHICLE_DISTANCE)
    {
        Serial.println("Vehicle detected at EXIT");
        Serial.println("Opening EXIT barrier");

        exitBarrier.write(90);

        delay(3000);

        exitBarrier.write(0);

        Serial.println("EXIT barrier closed");
    }

    delay(500);
}