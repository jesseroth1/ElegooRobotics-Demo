//2026 South Windsor Robotics club (ROTH)
//Simplest code to detect motion using Ultrasonic Sensor, then light up LED

//LIBRARIES
#include <Arduino.h>
#include "PinDefinitionsAndMore.h"

//PINS IN THE ARDUINO
#define trigPin 7 //Ultrasonic Distance sensor
#define echoPin 8 //Ultrasonic Distance sensor
#define LED 6     //LED light
//Buzzer = pin 4 (defined below)

//VARIABLES
float distance;

void setup() //Initialize Startup
{
    Serial.begin(9600); // Serial communication between the computer and the microcontroller
    Serial.println("STARTING PROGRAM"); //Write to the screen
    pinMode(trigPin, OUTPUT); //Initialize UltraSonic Distance Sensor
    pinMode(echoPin, INPUT);
}

//MAIN PROGRAM
void loop()
{
    //Read distance from UltraSonic Distance Sensor
    digitalWrite(trigPin, LOW); 
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    float distance = (pulseIn(echoPin, HIGH) * .0343) / 2; //speed of light calculation

    //Write out distance reading to the terminal / monitor
    Serial.print("Distance: "); Serial.println(distance); 

    if (distance < 100)
    {
      Serial.println("Too close!"); //Write to screen
      digitalWrite(LED, HIGH); //Turn on light
      delay(2000);              //Wait 2 sec
      digitalWrite(LED, LOW);  //Turn off light
    }
    delay(50); //Small 50ms between readings
}  
//END MAIN LOOP, REPEAT