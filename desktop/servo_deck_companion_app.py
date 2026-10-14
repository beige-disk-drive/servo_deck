#  servo_deck_companion_app.py
#  Jake Weskamp
#  Sero deck companion app

import json
import struct
import serial
import sys
import time


with open("config.json", "r") as file:
    data = json.load(file)

print(data)


header_file_bytes = struct.pack("")
line_counter = 1
byte_count = 0

if sys.argv[1] == "0":
    picture = "square_cat_240.h"
elif sys.argv[1] == "1":
    picture = "oragen_sq_cat.h"
else:
    exit()

with serial.Serial("COM11", "115200", timeout=1) as ser:
    print("Serial Port Opened...")

    tx_buffer_count = 0

    with open(picture, "r") as fp:
        lines = fp.readlines()
        num_lines = len(lines) + 1

        # calculate the number of total bytes
        for line in lines:  # todo this is a very dumb way to do this, think of a smarter way
            if "0x" not in line:
                continue
            line_bytes = line.split(",")
            for b in line_bytes:
                if "\n" not in b:
                    byte_count += 1

        # send header
        pkt_hdr = struct.pack("II", 0, byte_count)
        ser.write(pkt_hdr)
        # time.sleep(2)

        # reset variables
        byte_count = 0

        # actually send data
        for line in lines:
            if "0x" not in line:
                continue
            line_bytes = line.split(",")

            for b in line_bytes:
                if "\n" not in b:
                    header_file_bytes += struct.pack("B", int(b, 16))
                    byte_count += 1
                    tx_buffer_count += 1

            ser.write(header_file_bytes)
            header_file_bytes = struct.pack("")
            tx_buffer_count = 0
            print(str(line_counter) + "/" + str(num_lines))
            line_counter += 1

    time.sleep(2)
    print("Complete Sent")

print(byte_count)
