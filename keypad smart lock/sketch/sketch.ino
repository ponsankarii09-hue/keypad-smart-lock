#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>
#include <EEPROM.h>

// ---------------- Settings ----------------
const byte  PIN_LENGTH     = 6;
const byte  MAX_ATTEMPTS   = 3;
const unsigned long LOCKOUT_MS = 30000UL;  // 30 s lockout
const unsigned long UNLOCK_MS  = 10000UL;  // door stays open 10 s
const byte  BUZZER_PIN     = 12;
const byte  SERVO_PIN      = 10;

// EEPROM layout: [0] = magic marker, [1..6] = PIN digits
const int  MAGIC_ADDR  = 0;
const int  PIN_ADDR    = 1;
const byte MAGIC_VALUE = 0xA5;
const char DEFAULT_PIN[] = "090407";

// ---------------- State ----------------
enum State {
  LOCKED,
  ENTERING,
  UNLOCKED,
  LOCKOUT,
  CHANGE_OLD,
  CHANGE_NEW,
  CHANGE_CONFIRM
};
State currentState = LOCKED;

String secretCode = "";   // loaded from EEPROM in setup()
String enteredPin = "";
String newPin = "";

byte failedAttempts = 0;
unsigned long lockoutStart = 0;
unsigned long lastShownSecs = 0;
unsigned long unlockTime = 0;

// ---------------- Hardware ----------------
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

// ---------------- EEPROM helpers ----------------
void savePin(const String &pin) {
  EEPROM.update(MAGIC_ADDR, MAGIC_VALUE);
  for (byte i = 0; i < PIN_LENGTH; i++) {
    EEPROM.update(PIN_ADDR + i, pin[i]);   // update() only writes if changed
  }
}

void loadPin() {
  bool valid = (EEPROM.read(MAGIC_ADDR) == MAGIC_VALUE);
  String p = "";
  if (valid) {
    for (byte i = 0; i < PIN_LENGTH; i++) {
      char c = (char)EEPROM.read(PIN_ADDR + i);
      if (c < '0' || c > '9') { valid = false; break; }
      p += c;
    }
  }
  if (!valid) {                // first run or corrupted data
    p = DEFAULT_PIN;
    savePin(p);
  }
  secretCode = p;
}

// ---------------- LCD helpers ----------------
void showPrompt(const char *title) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(title);
}

void showLockedScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter PIN:");
  lcd.setCursor(0, 1);
  lcd.print("D = Change PIN");
}

void showMessage(const char *l1, const char *l2, unsigned long ms) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(l1);
  lcd.setCursor(0, 1);
  lcd.print(l2);
  delay(ms);
}

void drawStars() {
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  for (byte i = 0; i < enteredPin.length(); i++) lcd.print('*');
}

// ---------------- Logic helpers ----------------
// Returns 0 = still typing, 1 = PIN complete, 2 = cancelled with '*'
byte collectPin(char key) {
  if (key == '*') {
    enteredPin = "";
    return 2;
  }
  if (key >= '0' && key <= '9' && enteredPin.length() < PIN_LENGTH) {
    enteredPin += key;
    drawStars();
    if (enteredPin.length() == PIN_LENGTH) return 1;
  }
  return 0;
}

void goLocked() {
  enteredPin = "";
  showLockedScreen();
  currentState = LOCKED;
}

void goUnlocked() {
  failedAttempts = 0;
  enteredPin = "";
  myServo.write(90);
  unlockTime = millis();
  lcd.clear();
  lcd.print("Access Granted");
  currentState = UNLOCKED;
}

// Called for every wrong PIN (normal entry or old-PIN check)
void registerFailure() {
  failedAttempts++;
  enteredPin = "";
  tone(BUZZER_PIN, 1000, 500);

  if (failedAttempts >= MAX_ATTEMPTS) {
    lockoutStart = millis();
    lastShownSecs = 0;
    lcd.clear();
    currentState = LOCKOUT;
  } else {
    char buf[17];
    snprintf(buf, sizeof(buf), "Tries left: %d", MAX_ATTEMPTS - failedAttempts);
    showMessage("Wrong PIN", buf, 1500);
    goLocked();
  }
}

// ---------------- Arduino ----------------
void setup() {
  lcd.init();
  lcd.backlight();
  myServo.attach(SERVO_PIN);
  myServo.write(0);               // start locked
  pinMode(BUZZER_PIN, OUTPUT);

  loadPin();                      // PIN survives power loss / reset
  showLockedScreen();
}

void loop() {
  switch (currentState) {

    case LOCKED: {
      char key = keypad.getKey();
      if (key == 'D') {                       // start PIN change
        enteredPin = "";
        showPrompt("Old PIN:");
        currentState = CHANGE_OLD;
      } else if (key >= '0' && key <= '9') {  // start normal entry
        enteredPin = "";
        showPrompt("Enter PIN:");
        collectPin(key);
        currentState = ENTERING;
      }
      break;
    }

    case ENTERING: {
      char key = keypad.getKey();
      if (key) {
        byte r = collectPin(key);
        if (r == 2) {
          goLocked();
        } else if (r == 1) {
          if (enteredPin == secretCode) goUnlocked();
          else registerFailure();
        }
      }
      break;
    }

    case UNLOCKED: {
      if (millis() - unlockTime >= UNLOCK_MS) {
        myServo.write(0);                     // lock again
        goLocked();
      }
      break;
    }

    case LOCKOUT: {
      keypad.getKey();                        // ignore all keys
      unsigned long elapsed = millis() - lockoutStart;
      if (elapsed >= LOCKOUT_MS) {
        failedAttempts = 0;
        goLocked();
      } else {
        unsigned long secs = (LOCKOUT_MS - elapsed + 999) / 1000;
        if (secs != lastShownSecs) {
          lastShownSecs = secs;
          lcd.setCursor(0, 0);
          lcd.print("LOCKED OUT      ");
          lcd.setCursor(0, 1);
          lcd.print("Wait ");
          lcd.print(secs);
          lcd.print("s       ");
        }
      }
      break;
    }

    case CHANGE_OLD: {
      char key = keypad.getKey();
      if (key) {
        byte r = collectPin(key);
        if (r == 2) {
          goLocked();
        } else if (r == 1) {
          if (enteredPin == secretCode) {
            enteredPin = "";
            showPrompt("New PIN:");
            currentState = CHANGE_NEW;
          } else {
            registerFailure();                // counts toward lockout
          }
        }
      }
      break;
    }

    case CHANGE_NEW: {
      char key = keypad.getKey();
      if (key) {
        byte r = collectPin(key);
        if (r == 2) {
          showMessage("Change cancelled", "", 1000);
          goLocked();
        } else if (r == 1) {
          newPin = enteredPin;
          enteredPin = "";
          showPrompt("Confirm PIN:");
          currentState = CHANGE_CONFIRM;
        }
      }
      break;
    }

    case CHANGE_CONFIRM: {
      char key = keypad.getKey();
      if (key) {
        byte r = collectPin(key);
        if (r == 2) {
          showMessage("Change cancelled", "", 1000);
          goLocked();
        } else if (r == 1) {
          if (enteredPin == newPin) {
            savePin(newPin);                  // write to EEPROM
            secretCode = newPin;
            tone(BUZZER_PIN, 1500, 200);
            showMessage("PIN Changed!", "Saved to EEPROM", 2000);
            goLocked();
          } else {
            showMessage("PINs don't match", "Try again", 1500);
            enteredPin = "";
            showPrompt("New PIN:");
            currentState = CHANGE_NEW;
          }
        }
      }
      break;
    }
  }
}
