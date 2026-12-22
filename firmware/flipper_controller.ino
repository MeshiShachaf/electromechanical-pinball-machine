
#include <Servo.h>
Servo myservo1;  // create servo object to control a servo
Servo myservo2;  // create servo object to control a servo

const int servo1Pin = 9; // pin to control 1st servo (must be PWM-enabled)
const int servo2Pin = 6; // pin to control 2nd servo (must be PWM-enabled)
const int button1Pin = 3;  // pin for 1st input button (originally 2 - 11/26; swapped 12/1)
const int button2Pin = 2;  // pin for 2nd input button (originally 3 - 11/26; swapped 12/1)
const int coinPin = 4; // pin for the coin sensor
const int commPin = 5; // pin to communicate timeout to the second Arduino

unsigned long startingTime = 0;   
unsigned long currentTime = 0;    
unsigned long timeLimit = 60000; // maximum time limit for the game (changed from 200000 on 12/1)

bool flipper1 = LOW; // will be used to describe state of flipper 1
bool flipper2 = LOW; // will be used to describe state of flipper 1
bool coin = HIGH; // base state of the coin sensor
bool gameActive = LOW; // state variable for the game

void setup() {
  pinMode(button1Pin, INPUT);
  pinMode(button2Pin, INPUT);
  pinMode(coinPin, INPUT);
  pinMode(commPin, OUTPUT);

  myservo1.attach(servo1Pin);  // attaches the servo on the first pin to the servo object
  myservo2.attach(servo2Pin);  // attaches the servo on the second pin to the servo object

  myservo1.write(90); // starting position for servo1
  myservo2.write(5); // starting position for servo2

  Serial.begin(9600); // for debugging
  delay(500);
}



void loop() {

  Serial.println(gameActive);
  
  if (gameActive == LOW) {
    bool coin = digitalRead(coinPin); // bool quirk
    Serial.println("Game Not Active");
    if (coin == LOW) {
      gameActive = HIGH;
      Serial.println("Game Active!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!");
      startingTime = millis();
    }
  }


  if (gameActive == HIGH) {
    Serial.println("We're in the Active branch now");
    currentTime = millis() - startingTime;
    Serial.println(currentTime);
    
    if (currentTime >= timeLimit){
      digitalWrite(commPin, LOW); //originally HIGH
      Serial.println("timeout"); // for debugging
      gameActive = LOW;
      //stop everything
    }
    else {
      Serial.println(currentTime); // for debugging
      digitalWrite(commPin, HIGH); //originally LOW
    
      flipper1 = digitalRead(button1Pin);
      if (flipper1 == HIGH){
        myservo1.write(70); //kick the servo
      } else {
        myservo1.write(5);
      }

      flipper2 = digitalRead(button2Pin);
      if (flipper2 == HIGH){
        myservo2.write(5); //kick the servo
      } else {
        myservo2.write(70);
      }
    }
  }
  
  delay(5);
}