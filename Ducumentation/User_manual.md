# User Manual: Automated Micro-Lysimeter

This comprehensive user manual provides academic and technical instructions for the assembly, initialization, and operation of the automated micro-lysimeter system. This system is designed for the precise, continuous measurement of Reference Evapotranspiration ($ET_o$) using the gravimetric water balance method.

---

## 1. Hardware Assembly & Physical Setup

### 1.1 Structural Integration
1. Mount the four 50 kg load cells onto the rigid iron frame. Ensure the frame is placed on a completely flat and level surface to prevent weight distribution errors.
2. Secure the 3D-printed mounts to the load cells, and carefully position the high-density plastic cultivation box (e.g., 54x36 cm) on top of the mounts.
3. Verify that the box has no physical contact with surrounding walls or objects, as friction will introduce significant measurement errors.

### 1.2 Electronics & Wiring
1. Connect the load cells to the HX711 amplifier module using a Wheatstone bridge configuration (refer to the `Hardware/Circuit_Diagram.png`).
2. Connect the HX711, DS3231 RTC, SD Card module, and LCD to the Arduino UNO R3.
3. Place all sensitive electronic components (Arduino, modules, and SD card) inside a protective enclosure to shield them from greenhouse humidity and environmental elements.

---

## 2. Agronomic Preparation (Reference Grass Cultivation)

To accurately measure reference evapotranspiration, the micro-lysimeter must simulate standard reference crop conditions. Follow these agronomic protocols:

* **Seeding Density:** Sow the grass seeds uniformly across the soil surface inside the lysimeter at a rate of **70 grams per square meter**.
* **Growth & Maintenance:** Allow the grass to germinate and grow. Do not begin official ET measurements until the grass reaches a height of 12 cm.
* **Height Management:** Throughout the measurement period, meticulously maintain the grass height between **10 cm and 15 cm** via regular clipping.
* **Soil Moisture Control:** To prevent water stress, which restricts transpiration, the soil moisture inside the lysimeter must be maintained at Field Capacity (FC). It is highly recommended to use an external soil moisture sensor (such as the Ecowitt WH0291) to continuously monitor the root zone and schedule irrigation accordingly.

---

## 3. System Initialization & Software Operation

### 3.1 Uploading the Firmware
1. Open `Arduino/MicroLysimeter_v1.0.ino` in the Arduino IDE.
2. Ensure the required libraries (`HX711`, `RTClib`, `LiquidCrystal`, `SD`) are installed.
3. Disconnect the RX/TX pins (Pins 0 and 1) temporarily, compile, and upload the code to the Arduino UNO. Reconnect the pins after a successful upload.

### 3.2 Taring the System
Before starting the logging process, the system must be zeroed:
1. Ensure the lysimeter box is fully prepared (soil and grass at FC).
2. Press the hardware push button (connected to Pin 9). 
3. The LCD will display **"Tare Completed!"** and reset the baseline weight. The weight variations logged from this point forward will represent the mass of water lost to evapotranspiration.

---

## 4. Data Collection & Maintenance

* **Data Logging:** The Arduino utilizes the DS3231 RTC to track time. It is programmed to calculate the average of 5 consecutive load cell readings every minute and save the timestamped data to the SD card.
* **File Retrieval:** Data is saved in a standard Comma-Separated Values format (`ET_Data.csv`). To analyze the data, simply remove the Micro SD card, insert it into a computer, and open the file using Excel, Python, or MATLAB.
* **System Maintenance:** Periodically check the LCD screen to verify that real-time weights are updating. Ensure the power supply is stable, as interruptions will pause the data logging process.