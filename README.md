<div align="center">

# 🔐 KEYPAD SMART LOCK SYSTEM

### Intelligent Password-Based Door Security Using Arduino UNO

**A Smart Embedded Security System with Automated Access Control**

<br>

<img src="https://img.shields.io/badge/ARDUINO-UNO-00979D?style=for-the-badge&logo=arduino&logoColor=white" />
<img src="https://img.shields.io/badge/PROGRAMMING-C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" />
<img src="https://img.shields.io/badge/SIMULATION-WOKWI-orange?style=for-the-badge" />
<img src="https://img.shields.io/badge/DOMAIN-EMBEDDED%20SYSTEMS-8A2BE2?style=for-the-badge" />

<br><br>

**🔒 SECURE ACCESS &nbsp; | &nbsp; ⚡ REAL-TIME CONTROL &nbsp; | &nbsp; 🔔 SMART ALERTS**

</div>

---

## 📌 PROJECT OVERVIEW

The **Keypad Smart Lock System** is an Arduino-based electronic door security system that provides password-protected access using a 4×4 matrix keypad.

The system integrates an Arduino UNO, a 16×2 I2C LCD display, a servo motor, and a buzzer to create an automated locking mechanism.

Users can enter a predefined six-digit PIN through the keypad. The system validates the entered password and responds accordingly.

- ✅ Correct PIN → Door unlocks.
- ❌ Incorrect PIN → Access denied with buzzer alert.
- ⏱️ After 10 seconds → Door automatically locks again.

This project demonstrates the practical implementation of embedded systems, hardware interfacing, password authentication, and automation.

---

## 🎬 LIVE PROJECT DEMONSTRATION

Experience the working mechanism of the smart lock through the following simulations.

### 🔒 01. SYSTEM INITIALIZATION

The system initializes and displays a password-entry prompt on the LCD.

<p align="center">
  <img src="assets/system-start.gif" width="80%" alt="System Initialization">
</p>

### 🔢 02. PASSWORD ENTRY

The user enters a six-digit PIN using the 4×4 matrix keypad. The entered characters are masked with asterisks (`*`).

<p align="center">
  <img src="assets/password-entry.gif" width="80%" alt="Password Entry">
</p>

### ✅ 03. ACCESS GRANTED

When the correct PIN is entered, the LCD displays an access-granted message and the servo motor rotates to unlock the door.

<p align="center">
  <img src="assets/access-granted.gif" width="80%" alt="Access Granted">
</p>

### ❌ 04. ACCESS DENIED

When an incorrect PIN is entered, the system displays an error message and activates the buzzer.

<p align="center">
  <img src="assets/access-denied.gif" width="80%" alt="Access Denied">
</p>

### ⏱️ 05. AUTOMATIC RELOCKING

After 10 seconds, the servo motor returns to its original position, automatically locking the door.

<p align="center">
  <img src="assets/auto-lock.gif" width="80%" alt="Automatic Relocking">
</p>

---

## ✨ KEY FEATURES

| Feature | Description |
|:---|:---|
| 🔢 PIN Authentication | Six-digit password verification |
| 🔐 Password Masking | Displays asterisks instead of actual PIN |
| 📟 LCD Interface | Real-time status and user instructions |
| 🔓 Servo Control | Automatic locking and unlocking |
| 🔔 Security Alert | Buzzer notification for incorrect PIN |
| ⏱️ Auto Relocking | Automatically locks after 10 seconds |
| 🔄 State Management | Three-state system architecture |
| ⚡ Real-Time Operation | Timer-based control using `millis()` |

---

## 🛠️ TECHNOLOGIES & COMPONENTS

### Hardware Requirements

| S.No | Component | Quantity | Function |
|:---:|:---|:---:|:---|
| 1 | Arduino UNO | 1 | Main controller |
| 2 | 4×4 Matrix Keypad | 1 | Password input |
| 3 | 16×2 I2C LCD | 1 | Information display |
| 4 | Servo Motor | 1 | Door locking mechanism |
| 5 | Buzzer | 1 | Audio alert |
| 6 | Jumper Wires | As required | Hardware connections |

### Software Requirements

| Software / Library | Purpose |
|:---|:---|
| Arduino IDE | Code development |
| Embedded C++ | Programming language |
| Wokwi | Circuit simulation |
| Keypad Library | Keypad interfacing |
| LiquidCrystal_I2C | LCD interfacing |
| Servo Library | Servo motor control |
| Wire Library | I2C communication |

---

## 🔌 CIRCUIT CONNECTIONS

### 1. Keypad Connections

| Keypad Pin | Arduino UNO |
|:---|:---|
| R1 | D9 |
| R2 | D8 |
| R3 | D7 |
| R4 | D6 |
| C1 | D5 |
| C2 | D4 |
| C3 | D3 |
| C4 | D2 |

### 2. LCD Connections

| LCD Pin | Arduino UNO |
|:---|:---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

**I2C Address:** `0x27`

### 3. Servo Motor Connections

| Servo Pin | Arduino UNO |
|:---|:---|
| Signal | D10 |
| VCC | 5V |
| GND | GND |

### 4. Buzzer Connections

| Buzzer Pin | Arduino UNO |
|:---|:---|
| Positive | D12 |
| Negative | GND |

### Circuit Visualization

<p align="center">
  <img src="assets/circuit.png" width="90%" alt="Keypad Smart Lock Circuit">
  <br>
  <i>Arduino-based keypad smart lock circuit configuration</i>
</p>

---

## ⚙️ SYSTEM WORKFLOW

The complete system operates through three primary states.

```text
              ┌─────────────────┐
              │   SYSTEM START  │
              └────────┬────────┘
                       │
                       ▼
              ┌─────────────────┐
              │  SYSTEM LOCKED  │
              │   ENTER PIN     │
              └────────┬────────┘
                       │
                       ▼
              ┌─────────────────┐
              │  KEYPAD INPUT   │
              │  SIX DIGITS     │
              └────────┬────────┘
                       │
                       ▼
              ┌─────────────────┐
              │ VERIFY PASSWORD│
              └────────┬────────┘
                       │
                 ┌─────┴─────┐
                 │           │
              CORRECT      WRONG
                 │           │
                 ▼           ▼
          ┌────────────┐ ┌────────────┐
          │   ACCESS   │ │   ACCESS   │
          │  GRANTED   │ │   DENIED   │
          └─────┬──────┘ └─────┬──────┘
                │              │
                ▼              ▼
          ┌────────────┐ ┌────────────┐
          │ SERVO 90°  │ │   BUZZER   │
          │  UNLOCK    │ │   ALERT    │
          └─────┬──────┘ └────────────┘
                │
                ▼
          ┌────────────┐
          │ WAIT 10 SEC│
          └─────┬──────┘
                │
                ▼
          ┌────────────┐
          │ SERVO 0°   │
          │ AUTO LOCK  │
          └─────┬──────┘
                │
                ▼
           SYSTEM LOCKED
```

### System States

| State | Description |
|:---|:---|
| `LOCKED` | System waits for password input |
| `ENTERING` | Collects and validates the entered PIN |
| `UNLOCKED` | Grants access for 10 seconds |

---

## 🧠 WORKING PRINCIPLE

### 🔒 Step 1: System Initialization

- Arduino initializes all connected components.
- LCD displays the password-entry prompt.
- Servo motor moves to the locked position.

### 🔢 Step 2: Password Input

- User enters the PIN using the matrix keypad.
- Each character is displayed as `*`.
- The system collects six characters.

### 🔍 Step 3: Password Verification

The entered PIN is compared with the predefined password.

**If the PIN is correct:**

- LCD displays `Access Granted`.
- Servo rotates to 90 degrees.
- Door unlocks.

**If the PIN is incorrect:**

- LCD displays `Wrong PIN`.
- Buzzer generates an alert.
- System returns to the locked state.

### ⏱️ Step 4: Automatic Relocking

- System records the unlocking time using `millis()`.
- Door remains unlocked for 10 seconds.
- Servo returns to 0 degrees.
- System enters the locked state again.

---

## 💻 SOFTWARE IMPLEMENTATION

### Programming Language

The project is implemented using Embedded C++ in the Arduino IDE.

### Libraries Used

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>
```

### Password Configuration

```cpp
String secretCode = "090407";
String enteredPin = "";
```

### State Management

```cpp
enum State {
    LOCKED,
    ENTERING,
    UNLOCKED
};

State currentState = LOCKED;
```

### Servo Motor Control

```cpp
myServo.write(0);   // Locked position
myServo.write(90);  // Unlocked position
```

### Automatic Relocking

```cpp
if (millis() - unlockTime >= 10000) {
    myServo.write(0);
    currentState = LOCKED;
}
```

---

## 🚀 HOW TO RUN THE PROJECT

### Prerequisites

- Arduino IDE
- Arduino UNO
- Required hardware components
- Wokwi Simulator (for simulation)

### Step 1: Clone the Repository

```bash
git clone https://github.com/ponsankarii09-hue/keypad-smart-lock.git
```

### Step 2: Open the Project

Navigate to the project directory and open `sketch.ino` using Arduino IDE.

### Step 3: Install Required Libraries

Install the following libraries through Arduino IDE Library Manager:

- Keypad
- LiquidCrystal I2C
- Servo

### Step 4: Connect the Components

Connect all hardware components according to the circuit connection table.

### Step 5: Upload the Code

1. Connect Arduino UNO to your computer.
2. Select Arduino UNO in Board Manager.
3. Select the appropriate COM port.
4. Upload the program.

### Step 6: Test the System

1. Enter the predefined six-digit PIN.
2. Observe the LCD display.
3. Test successful authentication.
4. Test incorrect password detection.
5. Observe automatic relocking.

---

## 🧪 WOKWI SIMULATION

The project is also implemented as a virtual circuit using Wokwi.

The simulation allows users to explore the complete hardware configuration and test the system without requiring physical components.

<div align="center">

### ▶️ RUN THE LIVE SIMULATION

[![Wokwi Simulation](https://img.shields.io/badge/OPEN-WOKWI%20SIMULATION-orange?style=for-the-badge&logo=arduino)](https://wokwi.com/projects/483177581139939329)

**Explore the circuit. Enter the PIN. Experience the smart lock!**

</div>

---

## 📂 PROJECT STRUCTURE

```text
keypad-smart-lock/
│
├── assets/
│   ├── banner.png
│   ├── circuit.png
│   ├── system-start.gif
│   ├── password-entry.gif
│   ├── access-granted.gif
│   ├── access-denied.gif
│   └── auto-lock.gif
│
├── sketch.ino
├── diagram.json
├── libraries.txt
├── wokwi-project.txt
├── Statediagram.drawio.png
├── Screen Recording.mp4
│
└── README.md
```

---

## 🔮 FUTURE ENHANCEMENTS

The system can be upgraded with advanced security features.

- 🔑 User-defined password changing.
- 🚨 Alarm after multiple incorrect attempts.
- 📱 Mobile application integration.
- 🌐 IoT-based remote monitoring.
- 📲 OTP-based authentication.
- 🪪 RFID-based access control.
- 📊 Entry history and access logging.
- 🔋 Battery backup support.
- 🔐 Encrypted password storage.

---

## 📚 LEARNING OUTCOMES

Through this project, the following technical concepts were explored:

- Arduino UNO programming.
- Embedded C++ development.
- Matrix keypad interfacing.
- I2C communication.
- LCD interfacing.
- Servo motor control.
- Buzzer interfacing.
- State machine implementation.
- Timer-based automation using `millis()`.
- Circuit design and simulation using Wokwi.

---

## ⚠️ SECURITY DISCLAIMER

This project is an educational prototype demonstrating basic password-based access control.

The current implementation uses a predefined PIN stored in the Arduino source code. It does not provide encrypted credential storage, tamper detection, or protection against physical bypass.

Additional security mechanisms are required before using this design in a real-world security application.

---

## 👩‍💻 AUTHOR

<div align="center">

### PONSANKARI S

**Embedded Systems | Arduino | IoT | Electronics**

[![GitHub](https://img.shields.io/badge/GitHub-ponsankarii09--hue-181717?style=for-the-badge&logo=github)](https://github.com/ponsankarii09-hue)

</div>

---

## ⭐ SUPPORT THE PROJECT

If you find this project interesting:

- ⭐ Star this repository.
- 🍴 Fork the project.
- 💡 Suggest new features.
- 🤝 Contribute to improvements.

Your support is appreciated!

---

<div align="center">

### 🔐 SMART ACCESS. SIMPLE TECHNOLOGY. BETTER SECURITY.

**Built with ❤️ using Arduino UNO and Embedded C++**

</div>
