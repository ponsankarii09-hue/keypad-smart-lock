<div align="center">

# 🔐 Smart Keypad Door Lock

### Arduino Uno · 4x4 Keypad · I2C LCD · Servo · Buzzer

**Brute-force protection ⏱️ · Changeable PIN 🔄 · Power-loss-proof memory 💾**

![Arduino](https://img.shields.io/badge/Arduino-Uno-00979D?logo=arduino&logoColor=white)
![Simulator](https://img.shields.io/badge/Simulated%20on-Wokwi-3b82f6)
![EEPROM](https://img.shields.io/badge/PIN%20Storage-EEPROM-success)
![Lockout](https://img.shields.io/badge/Lockout-30%20seconds-red)

</div>

---

## 🎥 Demo Video

> 📺 **Watch it here:** [▶️ Click to watch the demo video](https://drive.google.com/file/d/14gr6ucSfGd9ejEtWAZlE3CQuJtNtWgSs/view?usp=drivesdk)
>
> The video shows: **3 wrong PINs → 30 s lockout → PIN change → reset button → new PIN still works.**

---

## ✨ What's New in This Version

| # | Feature | How it works |
|---|---------|--------------|
| 1 | ⏱️ **Lockout** | After **3 wrong PINs** the keypad is locked for **30 seconds**. The LCD shows a live countdown and every key press is ignored. |
| 2 | 🔄 **Change PIN** | Press **`D`**, enter the **old PIN**, type a **new PIN**, then confirm it. Wrong old PIN? It counts as a failed attempt too. |
| 3 | 💾 **EEPROM storage** | The PIN is saved in the Arduino's EEPROM, so it survives **power loss and reset**. |

---

## 🎮 How to Use

| Key | Action |
|:---:|--------|
| `0`-`9` | Type PIN digits (6 digits) |
| `*` | Cancel / clear what you typed |
| `D` | Start **PIN change** (from the "Enter PIN" screen) |

**Default PIN:** `090407` (only used the very first time the board runs)

---

## 🧠 How It Works (State Machine)

```mermaid
stateDiagram-v2
    [*] --> LOCKED
    LOCKED --> ENTERING: press 0-9
    LOCKED --> CHANGE_OLD: press D
    ENTERING --> UNLOCKED: correct PIN
    ENTERING --> LOCKED: wrong PIN (tries left)
    ENTERING --> LOCKOUT: 3rd wrong PIN
    UNLOCKED --> LOCKED: after 10 s
    LOCKOUT --> LOCKED: after 30 s
    CHANGE_OLD --> CHANGE_NEW: old PIN correct
    CHANGE_OLD --> LOCKOUT: 3rd wrong PIN
    CHANGE_NEW --> CHANGE_CONFIRM: 6 digits entered
    CHANGE_CONFIRM --> LOCKED: match, saved to EEPROM
    CHANGE_CONFIRM --> CHANGE_NEW: PINs don't match
```

---

## 💾 How the PIN Is Stored (EEPROM)

```
Address :   0      1   2   3   4   5   6
Value   : [0xA5] [ d1  d2  d3  d4  d5  d6 ]
            ↑            ↑
       marker byte    the 6 PIN digits
```

- On startup the code checks for the **marker byte** `0xA5`.
- **Marker found** → the saved PIN is loaded.
- **No marker** (first run) → the default PIN is written to EEPROM.
- `EEPROM.update()` is used instead of `write()`, so a byte is only rewritten if it changed. This protects EEPROM lifespan.

---

## 🔌 Wiring

| Component | Arduino Pin |
|-----------|-------------|
| Keypad rows R1-R4 | `9, 8, 7, 6` |
| Keypad columns C1-C4 | `5, 4, 3, 2` |
| LCD SDA / SCL (I2C, address `0x27`) | `A4` / `A5` |
| Servo signal | `10` |
| Buzzer | `12` |
| **Reset pushbutton** | **between `RESET` and `GND`** |

---

## 🧪 Proving Persistence in the Simulator

Some simulators wipe EEPROM when you **stop and restart** the simulation, so that is not a fair test of persistence.

Instead, I added a **reset pushbutton** (wired between `RESET` and `GND`) and pressed it **while the simulation was still running**. This is a real hardware reset: the Arduino reboots and `setup()` runs again. It then has to read the PIN back from EEPROM, because every variable is wiped.

**What the video shows:**

1. ✅ Change the PIN from `090407` to a new one.
2. 🔴 Press the **reset button** (simulation keeps running).
3. ✅ The **new PIN works**: `Access Granted`.
4. ❌ The **old PIN fails**: `Wrong PIN`.

If the PIN were only stored in a variable, step 3 would fail after the reset. It works, so the PIN is stored in EEPROM.

> On real hardware, unplugging and replugging the USB cable gives the same result.

---

## 📁 Project Files

```
📦 smart-keypad-lock
 ┣ 📜 sketch.ino      → Arduino code
 ┣ 📜 diagram.json    → Wokwi circuit (includes reset button)
 ┣ 📜 libraries.txt   → Libraries needed by Wokwi
 ┗ 📜 README.md       → You are here
```

## ▶️ Run It Yourself

1. Open the project in **[Wokwi](https://wokwi.com)**.
2. Use the provided `sketch.ino`, `diagram.json` and `libraries.txt`.
3. Press **Play** ▶️ and try it.

**Libraries:** `LiquidCrystal I2C`, `Keypad` (`Servo` and `EEPROM` are built in).

---

<div align="center">

Made with ☕ and Arduino by **Ponsankari S**

</div>
