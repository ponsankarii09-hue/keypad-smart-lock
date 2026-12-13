# 🔐 Arduino-Based Keypad Smart Lock System

<p align="center">
  <b>A Simple, Secure and Automated Door Locking System Using Arduino UNO</b>
</p>

<p align="center">
  An embedded systems project that provides password-based access control using a 4×4 keypad, LCD display, servo motor and buzzer.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-Arduino%20UNO-00979D?style=for-the-badge&logo=arduino&logoColor=white">
  <img src="https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white">
  <img src="https://img.shields.io/badge/Simulation-Wokwi-orange?style=for-the-badge">
  <img src="https://img.shields.io/badge/Project-IoT%20%26%20Embedded%20Systems-blueviolet?style=for-the-badge">
</p>

---

## 📌 Table of Contents

- [📖 About the Project](#-about-the-project)
- [🎯 Objectives](#-objectives)
- [✨ Features](#-features)
- [🛠️ Technologies and Components](#️-technologies-and-components)
- [🔌 Circuit Connections](#-circuit-connections)
- [⚙️ Working Principle](#️-working-principle)
- [🔄 System State Diagram](#-system-state-diagram)
- [💻 Software Implementation](#-software-implementation)
- [🚀 Getting Started](#-getting-started)
- [🧪 Simulation](#-simulation)
- [📂 Project Structure](#-project-structure)
- [🔮 Future Enhancements](#-future-enhancements)
- [📚 Learning Outcomes](#-learning-outcomes)
- [👩‍💻 Author](#-author)

---

## 📖 About the Project

The **Keypad Smart Lock System** is an Arduino-based electronic door locking system designed to provide controlled access through password authentication.

Traditional mechanical locks rely on physical keys, which can be lost, duplicated or misplaced. This project demonstrates an alternative approach by using a password-based electronic locking mechanism.

The system uses an **Arduino UNO** as its central controller. A user enters a six-digit PIN through a 4×4 matrix keypad. The entered PIN is displayed on a 16×2 LCD as masked characters to maintain basic privacy.

If the entered PIN matches the predefined password:

- The LCD displays an access-granted message.
- The servo motor rotates to the unlocking position.
- The door remains unlocked for 10 seconds.
- The servo automatically returns to the locking position.

If the entered PIN is incorrect:

- The LCD displays an error message.
- The buzzer produces an alert.
- The system returns to the locked state.

The project demonstrates the practical application of embedded systems, hardware interfacing, password authentication and automation.

---

## 🎯 Objectives

The primary objectives of this project are:

- To develop a password-based electronic door locking mechanism.
- To implement keypad interfacing with Arduino UNO.
- To display real-time system messages using an LCD.
- To control a servo motor based on authentication results.
- To generate audio alerts for incorrect password attempts.
- To implement automatic door relocking using timer-based logic.
- To understand state-based programming in embedded systems.

---

## ✨ Features

| Feature | Description |
|---|---|
| 🔢 PIN Authentication | Accepts a six-character password through a 4×4 keypad. |
| 🔒 Password Protection | Compares the entered PIN with the predefined password. |
| 👁️ Password Masking | Displays `*` symbols instead of the actual PIN. |
| 📟 LCD Interface | Displays instructions, access status and error messages. |
| 🔓 Automatic Unlocking | Rotates the servo motor when the correct PIN is entered. |
| ⏱️ Auto Relocking | Automatically locks the system after 10 seconds. |
| 🔔 Audio Alert | Activates the buzzer when an incorrect PIN is entered. |
| 🔄 State Management | Uses three states to manage the system operation. |

---

## 🛠️ Technologies and Components

### Hardware Components

| S.No | Component | Quantity | Purpose |
|---|---|---|---|
| 1 | Arduino UNO | 1 | Main controller |
| 2 | 4×4 Matrix Keypad | 1 | Password input |
| 3 | 16×2 I2C LCD Display | 1 | User interface |
| 4 | Servo Motor | 1 | Locking and unlocking |
| 5 | Buzzer | 1 | Audio alert |
| 6 | Jumper Wires | As required | Circuit connections |

### Software and Libraries

| Technology | Application |
|---|---|
| Arduino IDE | Writing and uploading the program |
| Embedded C++ | Programming the Arduino |
| Wokwi | Circuit simulation |
| Keypad Library | Reading keypad inputs |
| LiquidCrystal_I2C | Controlling the LCD display |
| Servo Library | Controlling the servo motor |
| Wire Library | I2C communication |

---

## 🔌 Circuit Connections

The following table describes the pin connections used in the project.

### 1. Keypad Connections

| Keypad Pin | Arduino UNO Pin |
|---|---|
| R1 | Digital 9 |
| R2 | Digital 8 |
| R3 | Digital 7 |
| R4 | Digital 6 |
| C1 | Digital 5 |
| C2 | Digital 4 |
| C3 | Digital 3 |
| C4 | Digital 2 |

### 2. LCD Connections (I2C)

| LCD Pin | Arduino UNO Pin |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

**I2C Address:** `0x27`

### 3. Servo Motor Connections

| Servo Pin | Arduino UNO Pin |
|---|---|
| Signal (PWM) | Digital 10 |
| VCC | 5V |
| GND | GND |

### 4. Buzzer Connections

| Buzzer Pin | Arduino UNO Pin |
|---|---|
| Positive (+) | Digital 12 |
| Negative (-) | GND |

---

## ⚙️ Working Principle

The system operates through three major states:

### 1. LOCKED State 🔒

- The system starts in the locked condition.
- The servo motor is positioned at 0 degrees.
- The LCD prompts the user to enter the PIN.
- When a key is pressed, the system starts collecting the password.

### 2. ENTERING State 🔢

- The system receives keypad inputs.
- Each entered character is represented by an asterisk (`*`) on the LCD.
- The system collects six characters.
- Once six characters are entered, the password is compared with the predefined PIN.

**If the password is correct:**
- The system transitions to the UNLOCKED state.

**If the password is incorrect:**
- The LCD displays "Wrong PIN".
- The buzzer generates an alert.
- The system clears the entered PIN and returns to the LOCKED state.

**Additional functionality:**

Pressing the `*` key during PIN entry clears the current input and returns the system to the locked state.

### 3. UNLOCKED State 🔓

- The LCD displays "Access Granted".
- The servo motor rotates to 90 degrees.
- The system records the unlocking time using `millis()`.
- The door remains unlocked for 10 seconds.
- After 10 seconds, the servo returns to 0 degrees.
- The system clears the previous PIN and returns to the LOCKED state.

---

## 🔄 System State Diagram

The project uses a simple state machine to control the locking mechanism.

The three states are:

- **LOCKED:** Waiting for user input.
- **ENTERING:** Collecting and validating the PIN.
- **UNLOCKED:** Granting access temporarily.

The state transitions are controlled by keypad inputs and password validation.

### State Diagram

![System State Diagram](Statediagram.drawio.png)

---

## 💻 Software Implementation

The main program is implemented in Arduino C++.

### Important Libraries

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>
```

### PIN Configuration

```cpp
String secretCode = "090407";
String enteredPin = "";
```

The system uses a predefined six-character PIN for authentication.

### State Definitions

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

The system uses Arduino's `millis()` function to measure the unlocking duration.

```cpp
if (millis() - unlockTime >= 10000) {
    myServo.write(0);
    currentState = LOCKED;
}
```

This enables automatic relocking after 10 seconds without requiring continuous blocking delays.

---

## 🚀 Getting Started

Follow these steps to run the project.

### Prerequisites

Install the following software:

1. [Arduino IDE](https://www.arduino.cc/en/software)
2. [Wokwi Simulator](https://wokwi.com/)

### Step 1: Clone the Repository

```bash
git clone https://github.com/ponsankarii09-hue/keypad-smart-lock.git
```

### Step 2: Open the Project

Navigate to the downloaded repository.

Open the `sketch.ino` file using Arduino IDE.

### Step 3: Install Required Libraries

Install the following libraries through Arduino IDE Library Manager:

- Keypad
- LiquidCrystal I2C
- Servo

The Wire library is included with the Arduino platform.

### Step 4: Configure the Hardware

Connect the components according to the circuit connection tables provided above.

Ensure that all components share a common ground.

### Step 5: Upload the Program

1. Connect Arduino UNO to your computer.
2. Select the Arduino UNO board.
3. Choose the appropriate COM port.
4. Upload the `sketch.ino` program.

### Step 6: Test the System

After powering the system:

1. Enter the six-digit PIN using the keypad.
2. Observe the masked characters on the LCD.
3. Enter the correct PIN to unlock the system.
4. Try an incorrect PIN to test the buzzer alert.
5. Observe the automatic relocking after 10 seconds.

---

## 🧪 Simulation

This project also includes a Wokwi simulation.

The simulation allows users to understand the complete circuit arrangement and observe the interaction between the Arduino, keypad, LCD, servo motor and buzzer.

**▶️ Run the Project Simulation:**

[Open Keypad Smart Lock Simulation on Wokwi](https://wokwi.com/projects/483177581139939329)

The repository includes:

- `diagram.json` – Circuit configuration.
- `sketch.ino` – Arduino source code.
- `libraries.txt` – Required simulation libraries.
- `wokwi-project.txt` – Wokwi project reference.

---

## 📂 Project Structure

```text
keypad-smart-lock/
│
├── keypad smart lock/
│
├── sketch.ino
│
├── diagram.json
│
├── libraries.txt
│
├── wokwi-project.txt
│
├── Statediagram.drawio.png
│
├── Screen Recording 2026-12-12 214157.mp4
│
└── README.md
```

### File Description

| File | Description |
|---|---|
| `sketch.ino` | Main Arduino program |
| `diagram.json` | Wokwi circuit configuration |
| `libraries.txt` | Required simulation libraries |
| `wokwi-project.txt` | Wokwi project information |
| `Statediagram.drawio.png` | System state diagram |
| `Screen Recording...mp4` | Project demonstration recording |
| `README.md` | Project documentation |

---

## 🔮 Future Enhancements

The project can be extended with additional security and smart automation features.

Some possible improvements include:

- 🔑 Password change functionality through the keypad.
- 🚨 Alarm activation after multiple incorrect PIN attempts.
- 📱 Mobile application integration.
- 🌐 IoT-based remote door monitoring.
- 📲 OTP-based authentication.
- 🧑‍💻 RFID-based access control.
- 📊 Access history and entry logging.
- 🔋 Battery backup for uninterrupted operation.
- 🔐 Encrypted credential storage.

These improvements can transform the basic keypad locking mechanism into a more advanced smart access control system.

---

## 📚 Learning Outcomes

Through this project, the following concepts can be understood:

- Arduino UNO programming.
- Embedded C++ programming.
- Matrix keypad interfacing.
- I2C communication.
- LCD interfacing.
- Servo motor control.
- Digital output and buzzer interfacing.
- Conditional statements and state machines.
- Timer-based automation using `millis()`.
- Hardware simulation using Wokwi.

---

## ⚠️ Security Note

This project is an educational prototype demonstrating basic password-based access control.

The current implementation uses a predefined PIN stored directly in the Arduino source code. It does not include encrypted credential storage, tamper detection, or protection against physical bypass.

For real-world security applications, additional authentication and hardware protection mechanisms are necessary.

---

## 👩‍💻 Author

**Ponsankari S**

GitHub: [@ponsankarii09-hue](https://github.com/ponsankarii09-hue)

---

## ⭐ Support

If you find this project interesting or useful:

- Give the repository a ⭐ Star.
- Fork the repository.
- Explore the source code.
- Suggest improvements.

Your support and feedback are always appreciated!

---

<p align="center">
  <b>🔐 Smart Access. Simple Technology. Better Security.</b>
  <br>
  <i>Built with Arduino UNO and Embedded C++.</i>
</p>
