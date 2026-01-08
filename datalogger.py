import serial
import time
import csv
from datetime import datetime

# configuration
# NOTE: Check device manager for the actual port!
arduino_port = 'COM3' 
baud_rate = 9600
filename = "sensor_logs.csv"

def connect_to_arduino():
    try:
        ser = serial.Serial(arduino_port, baud_rate, timeout=1)
        time.sleep(2) # wait for connection to settle
        print(f"Connected to {arduino_port}")
        return ser
    except Exception as e:
        print(f"Error connecting: {e}")
        return None

def start_logging():
    ser = connect_to_arduino()
    
    if not ser:
        return

    # create the file and add headers if it doesnt exist
    with open(filename, mode='w', newline='') as file:
        writer = csv.writer(file)
        writer.writerow(["Timestamp", "Event_Data"])
        print("Log file created...")

        while True:
            try:
                if ser.in_waiting > 0:
                    # read line from arduino
                    line = ser.readline().decode('utf-8').rstrip()
                    
                    if line:
                        current_time = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
                        print(f"{current_time} - {line}")
                        
                        # save to csv
                        writer.writerow([current_time, line])
                        file.flush() # force save so we dont lose data if it crashes

            except KeyboardInterrupt:
                print("\nStopping logger...")
                break
            except Exception as e:
                print(f"Error reading data: {e}")
                break
    
    ser.close()

if __name__ == "__main__":
    start_logging()
