#include "HX711.h"
#include <SPI.h>
#include <SD.h>
#include <Wire.h>
#include <LiquidCrystal.h>
#include "RTClib.h"

// RTC module based on the thesis text is DS3231
RTC_DS3231 rtc; 

// Load cell pin definitions
#define DOUT 3
#define CLK 2
HX711 scale;

const int pushButton = 9;
const int CS = 10;
File file;

float calibration_factor = 22616.0;

// LCD pin definitions
LiquidCrystal lcd(0, 1, 4, 5, 6, 7);

// Variable to check time change (save data every one minute)
int lastMinute = -1;

void setup() {
    lcd.begin(16, 2);
    lcd.clear();
    pinMode(pushButton, INPUT);

    // Initialize RTC module
    if (!rtc.begin()) {
        lcd.print("RTC Error!");
        while (1);
    }

    // Set time if the RTC battery lost power
    if (rtc.lostPower()) {
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }

    // Initialize load cell
    scale.begin(DOUT, CLK);
    scale.set_scale(calibration_factor);
    scale.tare(); // Initial scale tare

    // Initialize SD card
    pinMode(CS, OUTPUT);
    if (!SD.begin(CS)) {
        lcd.print("SD Error!");
        return;
    }

    // Create file and write headers
    file = SD.open("ET_Data.csv", FILE_WRITE);
    if (file) {
        file.println("Year,Month,Day,Hour,Minute,Second,Weight_kg");
        file.close();
    }
}

void loop() {
    DateTime now = rtc.now();

    // Check button press for scale tare
    if (digitalRead(pushButton) == HIGH) {
        scale.tare();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Tare Completed!");
        delay(1000);
    }

    // Read and save data if the minute has changed
    if (now.minute() != lastMinute) {
        lastMinute = now.minute();
        
        // Average of 5 readings for a more stable value
        float currentWeight = scale.get_units(5); 
        
        writeFile(now, currentWeight);
        DisplayLCD(now, currentWeight);
    }
}

// Function to save data to the SD card
void writeFile(DateTime now, float weight) {
    file = SD.open("ET_Data.csv", FILE_WRITE);
    if (file) {
        file.print(now.year(), DEC);
        file.print(",");
        file.print(now.month(), DEC);
        file.print(",");
        file.print(now.day(), DEC);
        file.print(",");
        file.print(now.hour(), DEC);
        file.print(",");
        file.print(now.minute(), DEC);
        file.print(",");
        file.print(now.second(), DEC);
        file.print(",");
        file.println(weight, 5); // Save weight with 5 decimal places
        file.close();
    }
}

// Function to display information on the LCD
void DisplayLCD(DateTime now, float weight) {
    lcd.clear();
    
    // Display date on the first line
    lcd.setCursor(0, 0);
    lcd.print(now.year(), DEC);
    lcd.print("/");
    lcd.print(now.month(), DEC);
    lcd.print("/");
    lcd.print(now.day(), DEC);
    
    // Display weight on the second line
    lcd.setCursor(0, 1);
    lcd.print("W: ");
    lcd.print(weight, 4); // Display weight with 4 decimal places
    lcd.print(" kg");
}