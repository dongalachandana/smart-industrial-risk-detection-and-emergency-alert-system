# Industrial Multi-Hazard Monitoring and Alert System (LPC2129)

A real-time embedded safety system built using the **ARM7 LPC2129** microcontroller. This project continuously monitors industrial environments for overheating, gas leaks, fire outbreaks, and abnormal machine vibrations, triggering instant audio-visual warnings while sending live status updates to a computer screen.

---

## 1. Problem Statement

Industrial floors and manufacturing units face sudden safety hazards that can cause severe equipment damage or endanger workers if not caught immediately:

* **Delayed Hazard Detection:** Sudden risks like gas leaks, fire outbreaks, overheating machinery, and abnormal vibrations often go unnoticed until major damage occurs.
* **Reliance on Manual Checks:** Manual inspection is slow, prone to human error, and cannot monitor multiple parameters continuously in real time.
* **Lack of Instant Local Alerts:** Without immediate audio-visual warnings and live status logging, workers lose critical response time during emergencies.
* **Need for a Low-Cost Embedded Solution:** Industries need a simple, reliable, and affordable microcontroller-based system to detect multiple hazards early and trigger instant alerts without heavy infrastructure.

---

## 2. Methodology & Hardware Overview

The system is built around the **LPC2129 microcontroller**, which acts as the brain of the entire setup. Instead of checking sensors randomly or wasting processor time with pauses, the system uses an internal hardware timer (**Timer1**) to schedule sensor checks at regular, predictable intervals. Whenever a sensor reading crosses a safe limit, the microcontroller immediately turns on the corresponding warning light or buzzer and sends a clear alert message to a connected PC monitor over a serial cable.

### Sensors & Output Devices Used

1. **LM35 Temperature Sensor (Measures Heat):**
   * **How it works:** This sensor produces a small electrical voltage that rises smoothly as the surrounding temperature increases.
   * **Role in the project:** Because electrical signals can sometimes fluctuate slightly, the microcontroller takes 30 quick readings in a row and calculates their average to get an accurate temperature. If the temperature rises above **40 °C**, the system flags an overheating condition.

2. **MQ-2 Gas & Smoke Sensor (Detects Gas Leaks):**
   * **How it works:** This sensor contains a sensitive internal element that reacts to flammable gases (such as LPG, methane, or smoke) and changes its output voltage depending on how much gas is in the air.
   * **Role in the project:** The microcontroller reads this voltage level and converts it into a digital number. If the gas level reaches or crosses the safety threshold (**100**), the system immediately triggers a harmful gas alert.

3. **KY-026 Flame Sensor (Detects Fire):**
   * **How it works:** This sensor uses an infrared receiver to spot the specific light wavelengths given off by an open flame. It acts like a simple digital switch—sending a "fire detected" signal the moment a flame appears.
   * **Role in the project:** The microcontroller reads this digital signal directly to detect fire outbreaks without any delay.

4. **SW-420 Vibration Sensor (Detects Machine Shaking):**
   * **How it works:** Inside this sensor is a tiny spring-based switch that stays still during normal operation but trips whenever it feels shocks, knocks, or heavy shaking.
   * **Role in the project:** Attached to industrial equipment, this sensor tells the microcontroller whether a machine is running smoothly or vibrating abnormally.

5. **Warning LEDs, Buzzer & Serial Display (Alerts & Logging):**
   * **Visual & Audio Warnings:** Four dedicated indicator pins control status LEDs and a buzzer. When all conditions are normal, the alerts stay off. The moment a hazard is detected, the system activates the matching indicator—sounding the buzzer and lighting the LED for fire or gas leaks, and lighting the warning LEDs for overheating or vibration.
   * **Live PC Monitoring:** Using serial communication (UART0 at 9600 baud rate), the system continuously prints human-readable status messages (such as normal readings or emergency warnings) onto a computer screen for operators to monitor.

---

## 3. Software part and Driver codes

The firmware is organized into separate, easy-to-manage modules, where each part handles one specific job in the system. Here is what happens inside each part of the code in plain terms:

### A. System Configuration & Pin Setup (header.h)
This file acts as the central directory for the entire program. It connects all the separate code files together so they can share data and functions, and it assigns clear, meaningful names to the physical pins on the microcontroller where the sensors, LEDs, and buzzer are plugged in.

### B. Automatic Timer Scheduler (timer1_intr.c)
Rather than making the processor stop and wait between sensor checks, this module sets up an internal hardware stopwatch (**Timer1**) that runs automatically in the background and ticks once every second:
* Every **1 second**, it signals the system to check the **temperature**.
* Every **2 seconds**, it signals the system to check the **gas level**.
* Every **3 seconds**, it signals the system to check for **fire**.
* Every **4 seconds**, it signals the system to check for **machine vibration**.

By using hardware interrupts, the microcontroller stays responsive at all times and checks every sensor on a strict, reliable schedule.

### C. Analog-to-Digital Converter (`adc.c`)
Microcontrollers only understand digital numbers (`1`s and `0`s), whereas sensors like the temperature and gas sensors output smooth, varying electrical voltages. This module turns on the LPC2129's built-in Analog-to-Digital Converter (ADC), selects the requested sensor channel, waits for the voltage measurement to finish, and hands back a clean 10-bit digital number that the program can evaluate.

### D. Analog Sensor Reading & Filtering (`temp_sensor.c` & `mq2.c`)
These two modules handle the raw data coming from the analog sensors:
* **Temperature Module:** Reads the temperature sensor 30 times in rapid succession, converts those electrical readings into real degrees Celsius, and averages them together so random electrical noise never causes a false alarm.
* **Gas Module:** Reads the current gas concentration value from the MQ-2 sensor and passes it straight to the main decision-making loop.

### E. Digital Sensor Detection — Flame & Vibration (Handled Directly in main.c & header.h)
Unlike the temperature and gas sensors, the **KY-026 Flame Sensor** and **SW-420 Vibration Sensor** are digital sensors, so they do not need separate driver files or analog-to-digital conversion:
* **Flame Sensor Logic:** Connected directly to a digital input pin (P0.8), the sensor normally outputs a high signal when the area is safe. The moment an open flame is detected, the sensor pulls the pin low, and the main program immediately triggers the fire LED, sounds the buzzer, and prints a flame alert on the screen.
* **Vibration Sensor Logic:** Connected directly to another digital input pin (P0.2), the sensor stays low while machinery runs smoothly. When abnormal shaking or impact occurs, the sensor sends a high signal, prompting the main program to light up the vibration warning LED and log a vibration alert.

### F. Computer Serial Communication (uart0.c)
This module enables the microcontroller to talk to a PC over a serial connection at a standard speed of **9600 bits per second**. Because the serial port only sends one text character at a time, this module includes helper routines that break down full sentences, whole numbers, and decimal temperature values into individual characters so they appear neatly on the serial monitor screen.

### G. Main Decision & Alert Controller (main.c)
This is the core control loop where everything comes together:
1. **Startup:** When powered on, the microcontroller initializes the sensors, serial communication, and background timer, and ensures all warning LEDs and buzzers start in the **OFF** state.
2. **Continuous Decision Making:** The program constantly watches for the scheduled signals from the timer. Whenever a sensor's turn arrives, it checks the reading (analog or digital), compares it against the safe condition, turns the corresponding warning LED or buzzer **ON** or **OFF**, and prints the live status to the PC screen.

---

## 4. Future Scope

To scale this prototype into a complete industrial safety and automation solution, the following upgrades can be added:

* **Wireless & IoT Alerts:** Add Wi-Fi or GSM modules to send instant SMS alerts, mobile app notifications, and live cloud dashboard updates to supervisors remotely.
* **Automatic Safety Actions:** Connect relays to automatically shut off gas valves, cut power supply, or stop machines the moment a critical hazard is detected.
* **Data Logging & Predictive Maintenance:** Store sensor history on an SD card or cloud server to track machine health over time and predict equipment faults before breakdowns happen.
