# 🔐 Keypad-Based Smart Door Lock System
## Functional Test Checklist & Execution Report

---

## 1. Testing Overview

### Objective

The objective of this testing is to verify the functionality, reliability, and expected behaviour of the Keypad-Based Smart Door Lock System.

The system is tested to ensure that PIN authentication, keypad input handling, LCD feedback, servo motor operation, buzzer alerts, automatic relocking, and updated PIN verification function as intended.

### Testing Environment

| Parameter | Details |
|---|---|
| Project | Keypad-Based Smart Door Lock System |
| Microcontroller | Arduino Uno |
| Simulation Platform | Wokwi |
| Programming Language | C/C++ |
| Input Device | 4×4 Matrix Keypad |
| Display | 16×2 I2C LCD |
| Locking Mechanism | Servo Motor |
| Alert Mechanism | Buzzer |
| Testing Type | Functional Testing |

---

## 2. Test Scenarios

The following ten test scenarios are designed to verify the major functionalities of the smart door lock system.

### TC01 – Initial System State

| Parameter | Description |
|---|---|
| Test ID | TC01 |
| Test Scenario | System Initialization |
| Objective | Verify that all components initialize correctly when the system starts. |
| Preconditions | Wokwi simulation is ready to run. |
| Test Procedure | Start the simulation and observe the LCD and servo motor. |
| Expected Result | LCD displays the PIN-entry prompt and the servo remains in the locked position. |
| Actual Result | The system starts and displays the PIN-entry prompt while the servo remains locked. |
| Status | PASS |

### TC02 – Correct PIN Verification

| Parameter | Description |
|---|---|
| Test ID | TC02 |
| Test Scenario | Valid PIN Authentication |
| Objective | Verify that the system accepts the correct PIN. |
| Preconditions | System is in the locked state. |
| Test Procedure | Enter the currently configured correct PIN using the keypad. |
| Expected Result | The system accepts the PIN and displays an access-granted message on the LCD. |
| Actual Result | The correct PIN is accepted and access is granted. |
| Status | PASS |

### TC03 – Door Unlocking

| Parameter | Description |
|---|---|
| Test ID | TC03 |
| Test Scenario | Servo Motor Unlocking |
| Objective | Verify that the servo motor operates after successful authentication. |
| Preconditions | System is running in the locked state. |
| Test Procedure | Enter the correct PIN and observe the servo motor. |
| Expected Result | The servo motor rotates to the configured unlocked position. |
| Actual Result | The servo motor moves to the unlocked position after successful authentication. |
| Status | PASS |

### TC04 – Automatic Relocking

| Parameter | Description |
|---|---|
| Test ID | TC04 |
| Test Scenario | Automatic Door Relocking |
| Objective | Verify that the door automatically returns to the locked state. |
| Preconditions | The door has been successfully unlocked. |
| Test Procedure | Wait for the configured unlocking duration without further input. |
| Expected Result | The servo motor automatically returns to its original locked position. |
| Actual Result | The servo motor returns to the locked position after the configured duration. |
| Status | PASS |

### TC05 – Incorrect PIN Verification

| Parameter | Description |
|---|---|
| Test ID | TC05 |
| Test Scenario | Invalid PIN Authentication |
| Objective | Verify that the system rejects an incorrect PIN. |
| Preconditions | System is in the locked state. |
| Test Procedure | Enter an incorrect PIN using the keypad. |
| Expected Result | LCD displays an error message and the buzzer generates an alert. The door remains locked. |
| Actual Result | The incorrect PIN is rejected and the buzzer alert is activated. |
| Status | PASS |

### TC06 – Partial PIN Entry

| Parameter | Description |
|---|---|
| Test ID | TC06 |
| Test Scenario | Incomplete PIN Input |
| Objective | Verify that incomplete PIN input does not grant access. |
| Preconditions | System is displaying the PIN-entry prompt. |
| Test Procedure | Enter only a portion of the required PIN. |
| Expected Result | System waits for the remaining PIN characters and does not unlock the door. |
| Actual Result | The system waits for the remaining PIN input without granting access. |
| Status | PASS |

### TC07 – PIN Clearing Functionality

| Parameter | Description |
|---|---|
| Test ID | TC07 |
| Test Scenario | Clear PIN Input |
| Objective | Verify that previously entered PIN characters can be cleared. |
| Preconditions | System is in the PIN-entry process. |
| Test Procedure | Enter a few PIN characters and press the `*` key. |
| Expected Result | Previously entered characters are cleared and the system allows fresh PIN entry. |
| Actual Result | The entered PIN characters are cleared using the `*` key. |
| Status | PASS |

### TC08 – Multiple Incorrect PIN Attempts

| Parameter | Description |
|---|---|
| Test ID | TC08 |
| Test Scenario | Consecutive Invalid PIN Attempts |
| Objective | Verify that the system consistently rejects multiple incorrect PIN entries. |
| Preconditions | System is in the locked state. |
| Test Procedure | Enter different incorrect PINs consecutively. |
| Expected Result | Each incorrect attempt is rejected, the buzzer provides an alert, and the door remains locked. |
| Actual Result | Multiple incorrect PIN attempts are rejected and the buzzer alert is activated. |
| Status | PASS |

### TC09 – Correct PIN After Failed Authentication

| Parameter | Description |
|---|---|
| Test ID | TC09 |
| Test Scenario | Authentication Recovery |
| Objective | Verify that the system accepts a valid PIN after an unsuccessful authentication attempt. |
| Preconditions | System is in the locked state. |
| Test Procedure | First enter an incorrect PIN, followed by the currently configured correct PIN. |
| Expected Result | The incorrect PIN is rejected, but the subsequent correct PIN is accepted and the door unlocks. |
| Actual Result | The system rejects the incorrect PIN and successfully accepts the correct PIN. |
| Status | PASS |

### TC10 – Updated PIN Verification

| Parameter | Description |
|---|---|
| Test ID | TC10 |
| Test Scenario | PIN Modification and Verification |
| Objective | Verify that the newly configured PIN works and the previous PIN is no longer accepted. |
| Preconditions | The original PIN has been replaced with the new PIN in the project configuration. |
| Test Procedure | 1. Enter the previous PIN. 2. Observe the response. 3. Enter the newly configured PIN. 4. Observe the response and servo motor. |
| Expected Result | The previous PIN is rejected, while the newly configured PIN is accepted and the servo motor unlocks the door. |
| Actual Result | The previous PIN is rejected and the newly configured PIN successfully grants access. |
| Status | PASS |

---

## 3. Test Execution Summary

| Metric | Result |
|---|---:|
| Total Test Scenarios | 10 |
| Tests Executed | 10 |
| Tests Passed | 10 |
| Tests Failed | 0 |
| Overall Test Status | PASS |

---

## 4. Testing Coverage

The following functional areas were covered during testing.

| Functional Area | Test Cases |
|---|---|
| System Initialization | TC01 |
| Valid PIN Authentication | TC02 |
| Servo Motor Operation | TC03 |
| Automatic Relocking | TC04 |
| Invalid PIN Handling | TC05 |
| Partial Input Handling | TC06 |
| PIN Clearing | TC07 |
| Repeated Invalid Attempts | TC08 |
| Authentication Recovery | TC09 |
| Updated PIN Verification | TC10 |

---

## 5. Test Evidence

The project demonstration video serves as visual evidence of the system's operation and functional testing.

**Demo Video:**  
[Watch Keypad Smart Door Lock Demonstration](https://drive.google.com/file/d/1Gdc25W7JIZuIl5F1APf4PpsTv18xz_FY/view?usp=drivesdk)

The demonstration includes the keypad interactions, LCD responses, authentication process, servo motor operation, buzzer alerts, and PIN verification.

---

## 6. Final Testing Conclusion

The Keypad-Based Smart Door Lock System was evaluated using ten functional test scenarios in the Wokwi simulation environment.

The testing covers system initialization, valid and invalid PIN authentication, keypad input handling, PIN clearing, servo motor operation, automatic relocking, buzzer notifications, authentication recovery, and updated PIN verification.

The test scenarios provide a structured evaluation of the system's major functions and demonstrate the interaction between the hardware components and embedded software.

The project successfully demonstrates the implementation of a keypad-based electronic access-control prototype.

---

<p align="center">
  <b>🔐 Keypad-Based Smart Door Lock System</b>
  <br>
  <i>Functional Testing and Validation Report</i>
</p>
