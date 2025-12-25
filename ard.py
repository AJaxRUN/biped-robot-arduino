from serial import Serial
import time

ser = Serial('COM4', 250000, writeTimeout = 0)

while 1:
    time.sleep(0.1)
    data = ser.readline().decode("UTF-8").replace("\r\n","")
    print(data)
