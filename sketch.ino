#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>

// State definitions
enum State { LOCKED, ENTERING, UNLOCKED };
State currentState = LOCKED;

// Credentials and timers
String secretCode = "090407";
String enteredPin = "";
unsigned long unlockTime = 0;

// Hardware setup
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo myServo;

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6}; 
byte colPins[COLS] = {5, 4, 3, 2}; 
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  lcd.init();
  lcd.backlight();
  myServo.attach(10);
  myServo.write(0); // Start locked
  
  // Initialize your buzzer pin here (pin 12)
  pinMode(12, OUTPUT);
}

void loop() {
  switch (currentState) {
    
        case LOCKED:
      lcd.setCursor(0, 0);
      lcd.print("Enter PIN:     ");
      {
        char key = keypad.getKey();
        if (key) {
          enteredPin = "";      // Clear old PIN
          enteredPin += key;    // Add first digit
          currentState = ENTERING;
          
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Enter PIN:");
          lcd.setCursor(0, 1);
          lcd.print('*');       // Show first star
        }
      }
      break;

    case ENTERING:
      {
        char key = keypad.getKey();
        if (key) {
          if (key == '*') {
            enteredPin = "";
            lcd.clear();
            currentState = LOCKED;
          } else {
            enteredPin += key;
            
            // Clear line 1 and redraw all stars based on current length
            lcd.setCursor(0, 1);
            lcd.print("                "); // Clear line
            lcd.setCursor(0, 1);
            for (int i = 0; i < enteredPin.length(); i++) {
              lcd.print('*');
            }
            
            if (enteredPin.length() == 6) {
              if (enteredPin == secretCode) {
                currentState = UNLOCKED;
                lcd.clear();
                lcd.print("Access Granted");
              } else {
                lcd.clear();
                lcd.print("Wrong PIN");
                tone(12, 1000, 500);
                delay(1000);
                enteredPin = "";
                lcd.clear();
                currentState = LOCKED;
              }
            }
          }
        }
      }
      break;

     case UNLOCKED:
      {
        // Run this code only once when we first enter UNLOCKED
        static bool unlockedInitialized = false;
        static unsigned long unlockTime = 0;
        
        if (!unlockedInitialized) {
          myServo.write(90); // Rotate servo to unlock position
          unlockTime = millis(); // Record the start time
          unlockedInitialized = true;
        }
        
        // Check if 10 seconds (10000 milliseconds) have passed
        if (millis() - unlockTime >= 10000) {
          myServo.write(0);  // Lock the servo back
          enteredPin = "";
          lcd.clear();
          unlockedInitialized = false; // Reset for next time
          currentState = LOCKED;
        }
      }
      break;
  }
}