#include "arduino.h"

#define SONIC_NONE 812
#define SONIC_THRESHOLD 20
#define VEHICLE_THRESHOLD 2
#define ECHO_PIN 13
#define TRIG_PIN 12
#define IR_PIN 11
#define GR_BB 10
#define WH_BB 9
#define BL_BB 8
#define YY_BB 7
#define LDR_PIN A0

bool g_EnteringFnt = false, g_EnteringBck = false;
unsigned int g_VehicleCount = 0;
float g_duration = 0.00, g_distance = 0.00;

bool readUltraSonic()
{
    // ultrasonic
    bool IsEntering = false;
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    g_duration = pulseIn(ECHO_PIN, HIGH);
    g_distance = (g_duration * .0343) / 2;
    Serial.print("g_distance: ");
    Serial.println(g_distance);
    if (g_distance == SONIC_NONE || g_distance == 0)
    {
        IsEntering = false;
        Serial.println("Error : Ultrasonic sensor blocked by obstacle.");
        return false;
    }
    else if (g_distance < SONIC_THRESHOLD)
    {
        IsEntering = true;
    }
    else
    {
        IsEntering = false;
    }
    if (IsEntering && IsEntering != g_EnteringFnt)
    {
        g_VehicleCount++;
    }
    g_EnteringFnt = IsEntering;
    return true;
}

void readIR()
{
    int l_IR = digitalRead(IR_PIN);
    Serial.print("l_IR : ");
    Serial.println(l_IR);
    bool IsEntering = !l_IR;
    if (g_EnteringBck != IsEntering)
    {
        if (IsEntering)
        {
            Serial.println("Obstacle detected → setting g_PassingBy = true");
            if (g_VehicleCount)
            {
                g_VehicleCount--;
            }
        }
        else
        {
            Serial.println("No obstacle → setting g_PassingBy = false");
        }
    }
    g_EnteringBck = IsEntering;
}

void setup()
{
    // Led Pins
    pinMode(GR_BB, OUTPUT);
    pinMode(WH_BB, OUTPUT);
    pinMode(BL_BB, OUTPUT);
    pinMode(YY_BB, OUTPUT);

    // Turn On Leds
    digitalWrite(GR_BB, HIGH);

    // Ir Pin
    pinMode(IR_PIN, INPUT_PULLUP);

    // Ultrasonic Pin
    pinMode(ECHO_PIN, INPUT);
    pinMode(TRIG_PIN, OUTPUT);

    pinMode(LDR_PIN, INPUT);
    Serial.begin(9600);
}

void loop()
{
    float LDR = analogRead(LDR_PIN);
    Serial.print("LDR : ");
    Serial.println(LDR);
    if (!readUltraSonic())
    {
        digitalWrite(GR_BB, LOW);
        digitalWrite(WH_BB, HIGH);
        digitalWrite(BL_BB, HIGH);
        Serial.println("Error : Issue with ultrasonic sensor.");
        return;
    }

    readIR();

    if (LDR <= 990)
    {
        digitalWrite(YY_BB, HIGH);
    }
    else
    {
        digitalWrite(YY_BB, LOW);
    }

    if (g_VehicleCount)
    {
        digitalWrite(WH_BB, HIGH);
        if (g_VehicleCount >= VEHICLE_THRESHOLD)
        {
            digitalWrite(GR_BB, LOW);
            digitalWrite(BL_BB, HIGH);
        }
        else
        {
            digitalWrite(GR_BB, HIGH);
            digitalWrite(BL_BB, LOW);
        }
    }
    else
    {
        digitalWrite(GR_BB, HIGH);
        digitalWrite(BL_BB, LOW);
        digitalWrite(WH_BB, LOW);
    }

    Serial.print("g_VehicleCount : ");
    Serial.println(g_VehicleCount);
    Serial.print("g_EnteringFnt : ");
    Serial.println(g_EnteringFnt);
    Serial.print("g_EnteringBck : ");
    Serial.println(g_EnteringBck);
    Serial.print("GR_BB : ");
    Serial.println(digitalRead(GR_BB));
    Serial.print("BL_BB : ");
    Serial.println(digitalRead(BL_BB));
    Serial.print("WH_BB : ");
    Serial.println(digitalRead(WH_BB));
    Serial.print("YY_BB : ");
    Serial.println(digitalRead(YY_BB));
    delay(300);
}