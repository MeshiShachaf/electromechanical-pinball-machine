# Electromechanical Pinball Machine

A custom-built, coin-activated electromechanical pinball machine featuring dual-microcontroller architecture, analog-multiplexed bumper sensing, servo-driven flippers, and live LCD scoring. Developed for **MECH 207** at Santa Clara University (Dec 2025).

---

## Demonstration & Visuals

- 🎥 **[Watch Hardware Tour Video](media/tour_video_480p.mp4)** — Walkthrough of the mechanical playfield, wiring layout, and dual-Arduino electronics.
- 🎥 **[Watch Live Gameplay Demo](media/gameplay_demo_480p.mp4)** — Demonstrates coin-drop activation, 60-second timed gameplay, servo flipper actuation, and real-time bumper scoring.

---

## System Overview & Architecture
To prevent sensor polling delays from slowing down flipper response times, the machine splits real-time actuation and scoring across **two Arduino Uno R3 microcontrollers** synchronized over a digital state signal:

- **Subsystem 1 — Flipper & Game-State Controller (Arduino Uno R3 #1):**
  - Monitors a **break-beam coin sensor** (`coinPin`) to transition the machine from idle to an active **60-second gameplay session**.
  - Polls two player pushbuttons (`220 Ω` pull-down circuits) to drive **two MG90S micro servos** (`PWM`) for left and right flipper actuation.
  - Outputs a hardware timeout signal (`commPin`) to synchronize game start/end states with the scoring controller.

- **Subsystem 2 — Multiplexed Bumper Scoring & UI (Arduino Uno R3 #2):**
  - Uses an **8-channel analog multiplexer** (`selectPins` S0–S2) to read 8 analog axes (X/Y) across **4 two-axis joystick modules** functioning as spring-loaded play-field bumpers.
  - Applies threshold deadbands and edge-triggered latches so each ball collision increments the score once without double-counting.
  - Displays live player scores on a **16×2 character LCD** and holds the final score for 10 seconds at game timeout before resetting.

---

## Hardware & Fabrication
- **Microcontrollers:** 2× Arduino Uno R3 (C++ / Arduino framework)
- **Sensors & Input:** 1× optical break-beam coin sensor, 4× 2-axis analog joystick modules (bumpers), 2× arcade pushbuttons
- **Signal Routing & Display:** 1× 8-channel analog multiplexer (reading 8 bumper channels on `A0`), 1× 16×2 parallel LCD display
- **Actuators & Power:** 2× MG90S micro servos (flippers), dual `+6V` battery packs with a master power toggle switch
- **Mechanical Structure:** Custom 20" × 15" wood enclosure with a clear acrylic top panel, 3D-printed coin catch cup/chute, and custom wooden playfield obstacles.

---

## Repository Structure
- **`firmware/`** — Arduino C++ sketches for the Flipper/Timer controller and the Multiplexed Scoring/LCD controller.
- **`hardware/`** — Electrical wiring schematics.
- **`docs/`** — [MECH 207 Final Project Report (PDF)](docs/Final_Report.pdf) containing schematics, dimensioned sketches, software flowcharts, and source code.
- **`media/`** — Machine tour video and gameplay demo video.

---

## Authors
- **Meshi Shachaf** — [LinkedIn](https://www.linkedin.com/in/meshi-shachaf-mechanical-engineer/) | [GitHub](https://github.com/MeshiShachaf)
- **Jamie Kalb**
