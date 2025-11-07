/*
HC-SR04 ultrasonic distance meter is connected on the following pins:
Trigger: D5
Echo: D4 via 1k resistor for protection

RGB LED is external:
Red is connected to pin D9
Green is connected to pin D10
Blue is connected to pin D11
Button is external, and is connected to pin D2.

aim
have a distance sensor output as a colour graident between red and green 
the colors should go from green at 1m or 1000mm be a yellow colour at 500mm and be red at 100mm
blue will be used to signify out side these numbers solid blue for above 1000mm and flashing blue if the sensor doesn't get a reading
the button will trigger an on and off state 
*/
#include <HCSR04.h>  //
#define LED_R 9
#define LED_G 10
#define LED_B 11
#define BUTTON 2

int nButtonState = 0;  //buton states for latching
int oButtonState = 0;
int rw = 0;  // red bulb state for colour gradient
int gw = 0; // green bulb state for colour gradient
bool runstate = LOW;  // bool for working state
const byte triggerPin = 5;
const byte echoPin = 4;

void setup() {
  //setting up leds
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  //setting up button
  pinMode(BUTTON, INPUT_PULLUP);
  //set up the distance meter
  HCSR04.begin(triggerPin, echoPin);
  //set up serial port
  Serial.begin(9600);
}

void loop() {

  nButtonState = digitalRead(BUTTON);  //get button state
  if (nButtonState != oButtonState)    // if its diffrent than last loop
  {
    oButtonState = nButtonState;  //make note of the state for next loop

    if (nButtonState == LOW)  //if button is pressed
    {
    runstate = !runstate; //switch runstate bool
    }
  }
  if (runstate == 1) { //if runstate is true high
    double* distance = HCSR04.measureDistanceMm(); //set distance to input from sensor
    Serial.print(distance[0]); //print input from sensor on serial port

    Serial.println(" mm"); //print milli meters 
    if (distance[0] >= 0 && distance[0] <= 1000) { //if distance is inbetween 0 and 1000mm
      rw = map(distance[0], 700, 0, 0, 255); //using number in distance create intesity numbers for red 700mm = 0 intensity 0mm = 255 or full
      gw = map(distance[0], 100, 1000, 0, 255); //create intesity numbers for green 100mm = 0 intensity 1000mm = 255 or full
      gw = constrain(gw, 0, 255); //stop roll over 
      rw = constrain(rw, 0, 255); //stop roll over
      //Serial.print( gw ); 
      analogWrite(LED_R, rw); //send rw intesity to red led
      analogWrite(LED_G, gw);
      digitalWrite(LED_B, LOW); //make sure blue is off
      delay(200); //delay before reset

    } else if (distance[0] > 1000) { // over 1000mm but can still see something
      digitalWrite(LED_B, HIGH); // solid blue only
      digitalWrite(LED_R, LOW);
      digitalWrite(LED_G, LOW);
      delay(200); //delay before reset
    } else { //if the sensor cant see anything it seems to give back a negative number

      digitalWrite(LED_B, HIGH); //flashing blue only
      digitalWrite(LED_R, LOW);
      digitalWrite(LED_G, LOW);
      delay(100); //delay to make flashing 
      digitalWrite(LED_B, LOW);
      delay(100);
      digitalWrite(LED_B, HIGH);
    }
  } else { //if runstate is off
    Serial.print("off \n"); //print off on serial port and stop it from printing offoff...
    digitalWrite(LED_B, LOW); //make sure led is off
    digitalWrite(LED_R, LOW);
    digitalWrite(LED_G, LOW);
    delay(200); //delay before reset
  }
}
