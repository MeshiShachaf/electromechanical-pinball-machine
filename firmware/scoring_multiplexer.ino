// Pin Definitions //
/////////////////////
#include <LiquidCrystal.h>

// initialize the library with the numbers of the interface pins
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const int selectPins[3] = {2, 3, 4}; // S0~2, S1~3, S2~4
//const int zOutput = 5; 
const int zInput = A0; // Connect common (Z) to A0 (analog input)
int VAL0;
int VAL1;
int VAL2;
int VAL3;
int VAL4;
int VAL5;
int VAL6;
int VAL7;

int delayT=50;
int score=0;
int upRange = 502; // originally 700 // changed 12/2
int downRange = 492; // originally 400 // changed 12/2
boolean Trigger1 = true;
boolean Trigger2 = true;
boolean Trigger3 = true;
boolean Trigger4 = true;

const int timePin = 6;
int finalDelay = 10000;


void setup() 
{
  Serial.begin(9600); // Initialize the serial port
  // Set up the select pins as outputs:
  for (int i=0; i<3; i++)
  {
    pinMode(selectPins[i], OUTPUT);
    digitalWrite(selectPins[i], HIGH);
  }
  pinMode(zInput, INPUT); // Set up Z as an input
  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);
  // Print a message to the LCD.
  lcd.print("Player Score:");

  pinMode(timePin, INPUT_PULLUP);
}

void loop() 
{
  lcd.setCursor(0, 1);
  lcd.print(score);
  //read pin values and assign to variables
  selectMuxPin(0); // Select one at a time
  VAL0 = analogRead(zInput); // and read Z
  delay(delayT);

  selectMuxPin(1); // Select one at a time
  VAL1 = analogRead(zInput); // and read Z
  delay(delayT);

  selectMuxPin(2); // Select one at a time
  VAL2 = analogRead(zInput); // and read Z
  delay(delayT);

  selectMuxPin(3); // Select one at a time
  VAL3 = analogRead(zInput); // and read Z
  delay(delayT);

  selectMuxPin(4); // Select one at a time
  VAL4 = analogRead(zInput); // and read Z
  delay(delayT);

  selectMuxPin(5); // Select one at a time
  VAL5 = analogRead(zInput); // and read Z
  delay(delayT);

  selectMuxPin(6); // Select one at a time
  VAL6 = analogRead(zInput); // and read Z
  delay(delayT);

  selectMuxPin(7); // Select one at a time
  VAL7 = analogRead(zInput); // and read Z
  delay(delayT);

//print the current score
//  Serial.print(" Score =");
//  Serial.println(score);

//check if values are in the allowed range
  if (!(VAL0 > downRange && VAL0 < upRange && VAL1 > downRange && VAL1 < upRange)) 
  {
    if (Trigger1 == true) 
    {
      score++;
      Trigger1 = false;
    }
  }
  if (VAL0 > downRange && VAL0 < upRange && VAL1 > downRange && VAL1 < upRange) 
  {
    Trigger1 = true;
  }
  delay(delayT);

  if (!(VAL2 > downRange && VAL2 < upRange && VAL3 > downRange && VAL3 < upRange)) 
  {
    if (Trigger2 == true) 
    {
      score++;
      Trigger2 = false;
    }
  }
  if (VAL2 > downRange && VAL2 < upRange && VAL3 > downRange && VAL3 < upRange) 
  {
    Trigger2 = true;
  }
  delay(delayT);

  if (!(VAL4 > downRange && VAL4 < upRange && VAL5 > downRange && VAL5 < upRange)) 
  {
    if (Trigger3 == true) 
    {
      score++;
      Trigger3 = false;
    }
  }
  if (VAL4 > downRange && VAL4 < upRange && VAL5 > downRange && VAL5 < upRange) 
  {
    Trigger3 = true;
  }
  delay(delayT);

  if (!(VAL6 > downRange && VAL6 < upRange && VAL7 > downRange && VAL7 < upRange)) 
  {
    if (Trigger4 == true) 
    {
      score++;
      Trigger4 = false;
    }
  }
  if (VAL6 > downRange && VAL6 < upRange && VAL7 > downRange && VAL7 < upRange) 
  {
    Trigger4 = true;
  }
  delay(delayT);

  int timeState = digitalRead(timePin);

 if (timeState == HIGH) {
    Serial.println("Pin is HIGH");
  } else {
    Serial.println("Pin is LOW");
  }

if (timeState == LOW && score >= 1)
  {
    lcd.setCursor(0, 1);
    lcd.print(score);
    delay(finalDelay);
    score = 0000;
    lcd.clear(); // added 12/1
  }
  //lcd.setCursor(0, 1);
  //lcd.print(score);
}






// The selectMuxPin function sets the S0, S1, and S2 pins
// accordingly, given a pin from 0-7.
void selectMuxPin(byte pin)
{
  for (int i=0; i<3; i++)
  {
    if (pin & (1<<i))
      digitalWrite(selectPins[i], HIGH);
    else
      digitalWrite(selectPins[i], LOW);
  }
}