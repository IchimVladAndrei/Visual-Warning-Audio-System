# Visual Warning Audio System
## Description
This project monitors sound levels using a microphone sensor and provides real-time feedback through three LEDs:

- The green LED indicates safe noise levels.
- The yellow LED turns on when the sustained noise level is close to being harmful.
- The red LED flashes when harmful noise levels are detected for a sustained period of time.

Each time the system changes state, the event is logged. These logs are sent to the cloud for later analysis and statistics.

## Data visualisation
 https://docs.google.com/spreadsheets/d/1M-j3hxHZ0p71PPy6hcN3ST861ldtEapBZR-DpCIa0uI/edit?usp=sharing

## Schematics

![Schematics](noGain_bb.png)

## Pre-requisites

- [Arduino Uno](https://ardushop.ro/ro/arduino/80-arduinoR-uno-rev3-7630049200050.html) board or similiar
- Three 22O Ω [resistors](https://ardushop.ro/ro/componente-discrete/465-801-rezistor-1-4w-1-buc-alege-valoarea.html#/294-valoare_rezistenta-220r) 
- One green LED, one yellow LED, one red [LED](https://ardushop.ro/ro/led-uri/293-470-led-5mm.html) 
- [MAX9814](https://ardushop.ro/ro/module/717-modul-amplificator-microfon-cu-agc-max9814-6427854009111.html) microphone with Auto Gain Control  [MAX9814 specs](https://datasheets.maximintegrated.com/en/ds/MAX9814.pdf)
- Several [jumpwires](https://ardushop.ro/ro/electronica/83-65-x-fire-jumper-6427854023063.html)
- [Breadboard](https://ardushop.ro/ro/electronica/2297-breadboard-830-puncte-mb-102-6427854012265.html)
## Setup and Build

To set up the project, follow the steps below.

### 1. Hardware Setup
- Ensure 5V and GND connections for the components
- Attach three LEDs (green, yellow, red) to digital output pins with current-limiting resistors:
- Green LED: digital pin 11  
- Yellow LED: digital pin 12  
- Red LED: digital pin 13  
- Connect the MAX9814 microphone module to the Arduino analog pin:
- MAX9814 OUT: analog pin A0
  
### 2. Software Configuration
- Implement amplitude sampling using `analogRead` and calculate peak-to-peak values
- Add smoothing to the signal using a moving average filter
- Define thresholds for safe, warning, and danger sound levels
- Use timing logic to detect sustained noise exposure before activating warning or danger states

### 3. LED Behavior
- Green LED lights up during safe sound levels
- Yellow LED lights up after 4 seconds of sustained warning levels
- Red LED flashes after 2 seconds of continuous exposure to dangerous sound levels

### 4. Data Logging
- Track status transitions (OK, WARN, DANGER) and how long each state lasted
- Send logs over serial in CSV format: `<timestamp>,<status>,<duration>`

### 5. Cloud Integration
- Node.js script reads serial logs, adds real date and time, and writes to a local CSV file
- The script uploads logs to a Google Sheets document using a web app interface


## Running

### Arduino (Sensor Module)

1. Connect the microphone sensor and LEDs according to the circuit diagram provided.
2. Upload the Arduino sketch to your board using the Arduino IDE.
3. Close the Arduino IDE to prevent blocking the COM3 port

### Google Sheets Web Hook
1. Open Google Sheets and create a new spreadsheet.
2. Go to Extensions > Apps Script and paste code fode in cloudServer>code.gs
3. Click Deploy > Manage Deployments and create a new deployment:
 - Choose "Web app"
- Set "Execute as" to: Me
- Set "Who has access" to: Anyone
4. Click Deploy, and copy the Web App URL

### Node.js logging script
1. Install the dependices via 
2. Update `GOOGLE_SHEET_WEBHOOK` with your previously created Web App URL
3.  Start the logging by running:
   ```bash
   node index.js
