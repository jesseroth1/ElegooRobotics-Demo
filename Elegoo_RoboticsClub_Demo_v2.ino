//2026 South Windsor Robotics club (ROTH)
//When motion detected using Ultrasonic Sensor, light up LED, and play sound on buzzer.

//////////////////////////////////////////////////
//               LIBRARIES                      //
//////////////////////////////////////////////////
#include <Arduino.h>
#include "PinDefinitionsAndMore.h"
#include "pitches.h"

//////////////////////////////////////////////////
//            PINS AND PARAMETERS               //
//////////////////////////////////////////////////
//Ultrasonic Distance sensor
#define trigPin 7
#define echoPin 8

//LED lights#D6
#define LED 6

// notes in the melody:   //Buzzer pin is defined below within the function = Pin 4
int melody[] = {
  NOTE_C5, NOTE_D5, NOTE_E5, NOTE_F5, NOTE_G5, NOTE_A5, NOTE_B5, NOTE_C6};
int duration = 500;  // 500 miliseconds

//Ultrasonic sensor variables
float timeduration, distance;
float armedDistanceThreshold = 100;

//////////////////////////////////////////////////
//         S E T U P - START UP                 //
//////////////////////////////////////////////////
void setup() 
{
    Serial.begin(9600); // initializes the Serial communication between the computer and the microcontroller
    Serial.println("STARTING PROGRAM");
    
    pinMode(LED, OUTPUT);  //Initialize LED
    digitalWrite(LED, LOW); //Start off
    
    pinMode(trigPin, OUTPUT); //Initialize UltraSonic Distance Sensor
    pinMode(echoPin, INPUT);  //Initialize UltraSonic Distance Sensor
}

////////////////////////////////////////////////
//            L O O P - MAIN PROGRAM          //
////////////////////////////////////////////////

void loop()  //MAIN
{
      //If UltraSonic Distance Sensor identifies disance is now less threshold distance, sound alarm
      float distance = getDistance();
      Serial.print("Distance: "); Serial.println(distance); 
      //if (distance < 100)
      if (distance < armedDistanceThreshold)
      {
        Alarm(); //Turn on LED and play melody
        quickbuzzer();  //BUZZ Sound
        delay(500);
      }
    delay(5);
}  
//END MAIN LOOP

//////////////////////////////////////////////////
//       REPEATABLE FUNCTIONS                   //
//////////////////////////////////////////////////

//Read distance from UltraSonic Distance Sensor
float getDistance() {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    return (pulseIn(echoPin, HIGH) * .0343) / 2; //speed of light calculation
}


void Alarm() //Flash LED light and play sound 
{ 
    Serial.println("Too close!");
    
    //on and off to look like flickering
    for (int i = 0; i < 5; i++)  //repeat 5x times
    { 
      digitalWrite(LED, HIGH); //Turn on
      delay(100); 
      digitalWrite(LED, LOW); //Turn off
      delay(100); 
      digitalWrite(LED, HIGH); //Turn on
      delay(100); 
    }
    longbuzzer();  //Play sound

    delay(500); 
}

void quickbuzzer() 
{  
    Serial.println("BUZZ");
    tone(4, NOTE_C5, 500);  //pin 4
    delay(10);
}

void longbuzzer() 
{  
    Serial.println("Melody");
    for (int thisNote = 0; thisNote < 8; thisNote++) 
    {
      // pin 4 output the sound, every scale is 0.5 sencond
      tone(4, melody[thisNote], duration);  //melody array defined at top
      delay(1000);
    }
  // restart after two seconds 
  delay(2000);
}
