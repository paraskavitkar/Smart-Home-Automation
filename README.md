# Smart Home Motion Controller

Simple project to control room lights using an Arduino and a PIR motion sensor. 
I built this to save electricity by turning off appliances when no one is in the room.

## Hardware
- Arduino Uno
- HC-SR501 PIR Sensor
- 5V Relay Module (1 Channel)
- Jumper wires

## How to use
1. Upload the `main.ino` code to the Arduino.
2. Connect the Sensor to Pin 2 and Relay to Pin 7.
3. Run the python script if you want to log the data to a CSV file.

**Note:** I used an "Active Low" relay module. If your relay is Active High, you might need to swap HIGH/LOW in the code lines 35 and 50.

## Python Setup
Install the serial library first:
pip install -r requirements.txt

Make sure to update the `COM` port in `logger.py` before running."# Smart-Home-Automation" 
"# Smart-Home-Automation" 
"# Smart-Home-Automation" 
