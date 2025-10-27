#include <LiquidCrystal.h>
#include <ESP32Servo.h>

LiquidCrystal lcd(23, 22, 21, 19, 18, 5);
Servo myServo;

const int buttonPins[4] = {12, 13, 14, 27};       // physical buttons 1–4
const int durations[4]  = {3, 4, 1, 2};           // button -> seconds of spinning
int stopServoValue = 92;                           // adjust to your servo stop value

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  myServo.setPeriodHertz(50);
  myServo.attach(15);

  for(int i = 0; i < 4; i++){
    pinMode(buttonPins[i], INPUT_PULLUP);         // buttons connected to GND
  }

  myServo.write(stopServoValue);                  // servo stops at start
  lcd.setCursor(0,0);
  lcd.print("No signal.......");
}

void loop() {
  bool buttonPressed = false;

  for(int i = 0; i < 4; i++){
    if(digitalRead(buttonPins[i]) == LOW){
      buttonPressed = true;

      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Button ");
      lcd.print(durations[i]);                     // number of seconds
      lcd.print(" pressed...");

      for(int t = durations[i]; t > 0; t--){
        lcd.setCursor(0,1);
        lcd.print("Countdown: ");
        lcd.print(t);
        lcd.print(" s  ");
        myServo.write(180);                        // rotate forward
        delay(1000);
      }

      myServo.write(stopServoValue);              // stop servo
      delay(200);                                  // debounce
    }
  }

  // No button pressed → display "No signal..."
  if(!buttonPressed){
    myServo.write(stopServoValue);
    lcd.setCursor(0,0);
    lcd.print("No signal...");
    lcd.setCursor(0,1);
    lcd.print("                ");               // clear second line
  }
}
