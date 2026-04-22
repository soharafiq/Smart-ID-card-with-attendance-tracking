# Smart-ID-card-with-attendance-tracking

## Project Overview

This project automates student attendance using RFID technology. Each student is assigned an RFID card with a unique UID. When the card is scanned, attendance is marked automatically and stored in a CSV file.

## Features

* Contactless attendance using RFID
* Unique card identification using UID
* Automatic attendance logging
* Duplicate prevention
* LCD display feedback
* Buzzer and LED confirmation
* CSV file storage (Excel compatible)

## Components Used

* Arduino Uno
* RFID Reader (RC522)
* RFID Cards / Tags
* LCD Display (I2C)
* Buzzer
* LED
* Jumper Wires
* Breadboard
* Laptop / PC

## Circuit Connections

### RC522 to Arduino Uno

| RC522 Pin | Arduino Pin |
| --------- | ----------- |
| SDA       | D10         |
| SCK       | D13         |
| MOSI      | D11         |
| MISO      | D12         |
| RST       | D9          |
| GND       | GND         |
| 3.3V      | 3.3V        |

### LCD I2C to Arduino

| LCD Pin | Arduino Pin |
| ------- | ----------- |
| VCC     | 5V          |
| GND     | GND         |
| SDA     | A4          |
| SCL     | A5          |

## Working Principle

1. Student scans RFID card.
2. RC522 reads the UID.
3. Arduino receives UID via SPI communication.
4. UID is sent to Python through Serial Communication.
5. Python matches UID with student database.
6. Attendance is marked with time.
7. Result is saved in attendance.csv.
8. LCD shows confirmation and buzzer beeps.

## Project Structure

```text
Arduino_Code/
Python_Code/
Images/
Report/
README.md
```

## How to Run

### Arduino Side

1. Open attendance.ino in Arduino IDE.
2. Install libraries:

   * MFRC522
   * LiquidCrystal_I2C
3. Upload code to Arduino Uno.

### Python Side

1. Install Python
2. Install dependency:

```bash
pip install pyserial
```

3. Run:

```bash
python attendance.py
```

## Output Example

| UID      | Name     | Time  | Status  |
| -------- | -------- | ----- | ------- |
| 12345678 | Student1 | 09:15 | Present |

## Team Members

* Spoorthy M
* Soha Rafiq
* Sreekar Bandi
* Shristi Shukla

## Future Scope

* Cloud database integration
* Mobile app
* Face recognition
* SMS notifications

## License

For academic use only.
