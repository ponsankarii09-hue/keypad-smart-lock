# 🔐 Keypad-Based Smart Door Lock System

<p align="center">
  <b>An Arduino-Based Password Authentication and Smart Door Locking System</b>
  <br>
  <i>Designed and simulated using Arduino Uno and Wokwi</i>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-Arduino%20Uno-00979D?style=for-the-badge&logo=arduino&logoColor=white">
  <img src="https://img.shields.io/badge/Simulation-Wokwi-purple?style=for-the-badge">
  <img src="https://img.shields.io/badge/Language-C%2FC%2B%2B-blue?style=for-the-badge&logo=c%2B%2B">
  <img src="https://img.shields.io/badge/Status-Completed-success?style=for-the-badge">
</p>

---

## 📌 Project Overview

The **Keypad-Based Smart Door Lock System** is an Arduino-based electronic security system that provides controlled access through PIN authentication.

The system uses a 4×4 matrix keypad to receive user input and verifies the entered PIN against the configured password. An I2C LCD provides real-time feedback, a servo motor controls the locking and unlocking mechanism, and a buzzer generates an alert when an incorrect PIN is entered.

The project demonstrates the integration of embedded systems, input validation, actuator control, and user interaction to create a simple smart access-control prototype.

---

## 🎯 Project Objectives

- Develop a password-based electronic door-locking system.
- Implement PIN authentication using a matrix keypad.
- Provide real-time system feedback through an LCD.
- Control door locking and unlocking using a servo motor.
- Generate audible alerts for incorrect authentication attempts.
- Implement automatic relocking after successful access.
- Verify system functionality through structured testing.

---

## ✨ Key Features

| Feature | Description |
|---|---|
| 🔢 PIN Authentication | Password-based access verification using a keypad. |
| ⌨️ Keypad Input | 4×4 matrix keypad for user interaction. |
| 📟 LCD Display | Displays instructions, access status, and error messages. |
| 🔓 Servo Control | Controls the door-locking and unlocking mechanism. |
| 🔔 Buzzer Alert | Generates an audible notification for incorrect PIN entries. |
| ⏱️ Auto Relocking | Automatically locks the system after the configured duration. |
| 🔑 PIN Verification | Supports verification of the updated PIN configuration. |

---

## 🛠️ Hardware Components

| Component | Function |
|---|---|
| Arduino Uno | Main controller responsible for system operations. |
| 4×4 Matrix Keypad | Accepts PIN input from the user. |
| 16×2 I2C LCD | Displays system messages and authentication status. |
| Servo Motor | Simulates the physical door-locking mechanism. |
| Buzzer | Provides an audible alert for incorrect PIN attempts. |

---

## 🔌 Circuit Connections

The following table represents the Arduino pin configuration used in the project.

| Component | Arduino Pin |
|---|---|
| Keypad Row 1 | D9 |
| Keypad Row 2 | D8 |
| Keypad Row 3 | D7 |
| Keypad Row 4 | D6 |
| Keypad Column 1 | D5 |
| Keypad Column 2 | D4 |
| Keypad Column 3 | D3 |
| Keypad Column 4 | D2 |
| Servo Motor | D10 |
| Buzzer | D12 |
| LCD Display | I2C (SDA/SCL) |

---

## ⚙️ Working Principle

The system follows a simple authentication and access-control process.

**1. System Initialization**

When the Arduino starts, the keypad, LCD, servo motor, and buzzer are initialized. The system enters the locked state and displays the PIN-entry prompt.

**2. PIN Entry**

The user enters the password using the 4×4 matrix keypad. The Arduino collects the entered characters and processes the input.

**3. Authentication**

The entered PIN is compared with the configured PIN.

- **If the PIN is correct:** Access is granted, the LCD displays a success message, and the servo motor moves to the unlocked position.
- **If the PIN is incorrect:** Access is denied, the LCD displays an error message, and the buzzer is activated.

**4. Automatic Relocking**

After the configured unlocking duration, the servo motor automatically returns to its original locked position.

---

## 🔄 System States

The system operates through the following logical states:

| State | Description |
|---|---|
| 🔒 LOCKED | The door remains locked while waiting for user input. |
| ⌨️ PIN ENTRY | The system collects the PIN entered through the keypad. |
| 🔓 UNLOCKED | The door is unlocked after successful authentication. |
| ⚠️ ERROR | An incorrect PIN is rejected and an alert is generated. |

The state diagram illustrates the transitions between these operating states.

---

## 🧪 Testing and Validation

The project was evaluated using **10 functional test scenarios** to verify the correct operation of its major components and authentication process.

The test scenarios cover:

- Initial system state and initialization.
- Correct PIN authentication.
- Servo-based door unlocking.
- Automatic door relocking.
- Incorrect PIN handling.
- Partial PIN entry.
- PIN clearing functionality.
- Multiple incorrect authentication attempts.
- Successful authentication after failed attempts.
- Verification of the updated PIN and rejection of the previous PIN.

📋 **Detailed Test Documentation:**

➡️ [View TEST_CHECKLIST.md](TEST_CHECKLIST.md)

The checklist contains the test procedures, expected results, actual observations, and execution status.

---

## 🎥 Project Demonstration

<p align="center">
  <b>▶ WATCH THE PROJECT DEMONSTRATION</b>
  <br><br>
  <a href="https://drive.google.com/file/d/1Gdc25W7JIZuIl5F1APf4PpsTv18xz_FY/view?usp=drivesdk">
    <img src="https://img.shields.io/badge/Watch%20Demo-Google%20Drive-blue?style=for-the-badge&logo=googledrive&logoColor=white">
  </a>
</p>

The demonstration video showcases the system simulation, keypad interactions, PIN authentication, LCD responses, servo motor operation, buzzer alerts, and functional testing.

---

## 🚀 Future Enhancements

The project can be further improved by introducing:

- 🔐 Maximum incorrect PIN attempt restrictions.
- ⏳ Temporary lockout after repeated failed authentication attempts.
- 🔑 PIN modification through the keypad interface.
- 💾 EEPROM-based PIN storage.
- 📱 IoT integration for remote monitoring and control.
- 🚨 Additional security alerts and tamper detection.

---

## 💻 Technologies Used

| Technology | Purpose |
|---|---|
| Arduino IDE | Embedded programming |
| C/C++ | Program development |
| Wokwi | Circuit simulation and testing |
| GitHub | Source code management and project documentation |

---

## 📂 Repository Structure

```text
keypad-smart-lock/
│
├── sketch.ino
├── diagram.json
├── libraries.txt
├── wokwi-project.txt
├── Statediagram.drawio.png
├── README.md
├── TEST_CHECKLIST.md
│
└── demo/
    └── smart-lock-demo.mp4
```

*The repository structure may include additional project files.*

---

## 📖 Conclusion

The Keypad-Based Smart Door Lock System demonstrates the practical implementation of an electronic access-control mechanism using an Arduino microcontroller.

By integrating keypad-based authentication, LCD feedback, servo motor control, and buzzer alerts, the project provides a functional prototype of a smart locking system.

The implementation and functional testing demonstrate the interaction between hardware components and embedded programming in developing an automated security application.

---

<p align="center">
  <b>🔐 Keypad-Based Smart Door Lock System</b>
  <br>
  <i>Smart Access. Simple Authentication. Automated Security.</i>
</p>
