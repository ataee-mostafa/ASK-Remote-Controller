<!-- PROJECT LOGO -->
<br />
<div align="center">
  <img src="https://img.icons8.com/external-flatart-icons-flat-flatarticons/64/000000/external-remote-control-device-flatart-icons-flat-flatarticons.png" alt="Remote Logo" width="80" height="80"/>
  <h1 align="center">📡 ASK Remote Controller (STM32 Blue Pill)</h1>
  <p align="center">
    A 433 MHz ASK wireless remote with code‑learning, EEPROM storage, LCD & relay control
    <br />
    <a href="https://github.com/ataee-mostafa/ASK-Remote-Controller"><strong>Explore the docs »</strong></a>
    <br />
    <br />
    <a href="#-demo">View Demo</a>
    ·
    <a href="https://github.com/ataee-mostafa/ASK-Remote-Controller/issues">Report Bug</a>
    ·
    <a href="https://github.com/ataee-mostafa/ASK-Remote-Controller/issues">Request Feature</a>
  </p>
</div>

<!-- BADGES -->
<p align="center">
  <img src="https://img.shields.io/badge/MCU-STM32F103C8T6-blue?style=for-the-badge&logo=stmicroelectronics" alt="STM32"/>
  <img src="https://img.shields.io/badge/Framework-HAL%20Library-olive?style=for-the-badge" alt="HAL"/>
  <img src="https://img.shields.io/badge/IDE-Keil%20MDK--ARM%205-green?style=for-the-badge" alt="Keil"/>
  <img src="https://img.shields.io/badge/License-ST%20Microelectronics-lightgrey?style=for-the-badge" alt="License"/>
  <img src="https://img.shields.io/badge/Build-Passing-brightgreen?style=for-the-badge" alt="Build"/>
</p>

---

## 🧠 Overview

The **ASK Remote Controller** is an embedded project built around the **STM32F103C8T6 (Blue Pill)**.  
It receives OOK/ASK 433 MHz RF signals, identifies up to **four unique codes** (two ON, two OFF), and controls a relay and indicator LED.  

A **code‑learning mode** lets you store new remotes without reprogramming – all settings are kept in the **MCU’s internal Flash (emulated EEPROM)**.  

Feedback is given through a **16x2 character LCD** and an audible **buzzer**.

---

## ✨ Key Features

- ✅ **433 MHz ASK/OOK wireless reception & decoding**  
- 📥 **Intelligent code learning** – store **ON1, ON2, OFF1, OFF2**  
- 💾 **Flash‑based EEPROM emulation** – codes survive power cycles  
- 🔌 **Relay output** (PA12) + **On‑board LED** (PC13)  
- 📟 **LCD display** (HD44780 parallel interface)  
- 🔊 **Buzzer feedback** during reception  
- 🕹️ **Dedicated “Save” button** to enter learning mode  
- ⏱️ **Precise timing** using TIM1 microsecond delays (ASK decoding)  
- 🔧 **Developed with STM32CubeMX & Keil MDK‑ARM 5**

---

## 🔌 Hardware Pinout

| Function         | Pin      | Direction | Description                     |
|------------------|----------|-----------|---------------------------------|
| **LED**          | PC13     | Output    | On‑board LED (active LOW)       |
| **Buzzer**       | PC15     | Output    | Piezo buzzer                    |
| **Relay**        | PA12     | Output    | External relay module           |
| **Save Button**  | PC14     | Input     | Button to enter code‑learning   |
| **LCD D0–D7**    | PA0–PA7  | Output    | LCD 8‑bit data bus              |
| **LCD RS/E**     | (PD/PE)  | Output    | *See note below*                |
| **RF Transmitter**| PB8     | Output    | TX_RF (ASK modulator)           |
| **RF Receiver**  | PB9      | Input(IT) | RX_RF (interrupt on rising edge)|

> **Note:** LCD control lines (RS, E) and R/W are configured inside `lcd.c`.  
> You may need to adjust them to match your schematic (e.g., PD0, PD1).  
> The current code assumes `send_command` directly drives the full bus.

---

## 📐 Wiring Diagram (Mermaid)

```mermaid
graph TD
    subgraph STM32F103 Blue Pill
        PA[PA0..PA7] -->|8-bit data| LCD[16x2 LCD]
        PC13 --> LED[On-board LED]
        PC15 --> BUZ[Buzzer]
        PA12 --> RLY[Relay Module]
        PC14 --> BTN[Save Button]
        PB8 --> TX[RF Transmitter]
        PB9 --> RX[RF Receiver]
    end
    
    TX -.->|433MHz ASK| Remote(Remote Control)
    RX -.->|433MHz ASK| Remote
    BTN -->|User press| Learn(Learning Mode)
```

---

## 📂 Project Structure

```
ASK-Remote-Controller/
├── Core/
│   ├── Inc/                     # Main & HAL configuration headers
│   └── Src/                     # main.c, gpio.c, tim.c, stm32f1xx_it.c ...
├── Drivers/
│   └── STM32F1xx_HAL_Driver/    # STM32 HAL library (excluded from repo)
├── Lib/
│   ├── ask.c / ask.h            # ASK decoding/encoding engine
│   ├── ask_hal_stm32_none.c     # Hardware abstraction layer for STM32
│   ├── eeprom.c / eeprom.h      # Flash EEPROM emulation
│   └── lcd.c / lcd.h            # HD44780 LCD driver
├── MDK-ARM/
│   ├── ASK_Remote_bluepill.uvprojx   # Keil project file
│   └── ASK_Remote_bluepill/          # Build outputs & listings
├── LICENSE
└── README.md
```

---

## ⚙️ Build & Flash

### Prerequisites
- **Keil MDK‑ARM** (v5) with STM32F1xx support pack  
- **STM32CubeMX** (optional, to regenerate code)  
- **ST-Link/V2** or any SWD debugger  

### Compilation
1. Open `MDK-ARM/ASK_Remote_bluepill.uvprojx` in Keil.
2. Select target (default `ASK_Remote_bluepill`).
3. Press **F7** to build.  
   The firmware image (`ASK_Remote_bluepill.hex`) will be generated in `MDK-ARM/ASK_Remote_bluepill/`.

### Flashing
- Use **ST-Link Utility** or **STM32CubeProgrammer** to flash the `.hex` file to address `0x08000000`.

---

## 🕹️ Usage

### Normal Operation
- The LCD shows the last received code in HEX.
- When a **stored ON code** is received → relay *activates*, LED *turns ON*, buzzer beeps.
- When a **stored OFF code** is received → relay *deactivates*, LED *turns OFF*.

### Learning New Codes
1. Press and hold the **Save button** (PC14).
2. LCD displays “Send Code”. Release button.
3. Point your existing remote at the receiver and press the desired button.
4. The controller automatically **saves up to 4 codes** in sequence:  
   `ON1 → ON2 → OFF1 → OFF2`
5. After the last code, “Save Done” appears and the LED flashes.

> **All codes are preserved even after power cycling** – they are stored in the internal Flash.

---

## 🧪 Memory Footprint

```
Code (inc. data)    RO Data    RW Data    ZI Data      Debug   Object Name
    5588 ( 5.46K)      450          24       1920     493621   Grand Totals
ROM Total:  5.78 KiB   RAM Used:  1.90 KiB
```

The Flash‑based EEPROM uses **two pages** (0x08007C00–0x08007FFF) for wear‑levelling; it can store the 4 codes safely for thousands of write cycles.

---

## 🤝 Contributing

Contributions are what make the open source community such an amazing place to learn, inspire, and create. Any contributions you make are **greatly appreciated**.

1. Fork the Project
2. Create your Feature Branch (`git checkout -b feature/AmazingFeature`)
3. Commit your Changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the Branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

---

## 📝 License

Distributed under the STMicroelectronics License. See `LICENSE` for more information.  
*This project uses STM32 HAL, which is licensed under ST’s BSD‑3‑Clause.*

---

## 📧 Contact

Mostafa Ataee – [Email](ataee.mostafaa@gmail.com) 

Project Link: [https://github.com/ataee-mostafa/ASK-Remote-Controller](https://github.com/ataee-mostafa/ASK-Remote-Controller)

---

<p align="right">(<a href="#readme-top">back to top</a>)</p>
