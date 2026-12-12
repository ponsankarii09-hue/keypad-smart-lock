#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Initialize LCD (Address 0x27, 16 cols, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Initialize Servo object
Servo lockServo;

// Keypad configuration
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6}; // Connect to R1, R2, R3, R4
byte colPins[COLS] = {5, 4, 3, 2}; // Connect to C1, C2, C3, C4
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  lcd.init();                      // Start the LCD
  lcd.backlight();                 // Turn on LCD backlight
  lockServo.attach(10);            // Attach servo to D10
  
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
}

void loop() {
  char key = keypad.getKey();      // Check if any key is pressed
  
  if (key) {                       // If a key was pressed
    lcd.setCursor(0, 1);
    lcd.print("Pressed: ");
    lcd.print(key);
    
    // Correct C++ syntax for multiple conditions:
    if (key == '#') {
      lockServo.write(90);         // Rotate to 90 degrees
    } 
    else if (key == '*') {
      lockServo.write(0);          // Rotate back to 0 degrees
    }
  }
}