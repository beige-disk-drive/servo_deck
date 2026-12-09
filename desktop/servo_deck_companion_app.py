#  servo_deck_companion_app.py
#  Sero deck companion app

import json
import pyautogui
import struct
import serial
import sys
import time
import os


SERIAL_MSG_BTN_PRESS = 4
SERIAL_MSG_CFG_PAGE_0_LEFT = 5
SERIAL_MSG_CFG_PAGE_0_CENTER = 6
SERIAL_MSG_CFG_PAGE_0_RIGHT = 7
SERIAL_MSG_CFG_PAGE_1_LEFT = 8
SERIAL_MSG_CFG_PAGE_1_CENTER = 9
SERIAL_MSG_CFG_PAGE_1_RIGHT = 10
SERIAL_MSG_CFG_PAGE_2_LEFT = 11
SERIAL_MSG_CFG_PAGE_2_CENTER = 12
SERIAL_MSG_CFG_PAGE_2_RIGHT = 13
SERIAL_MSG_CFG_PAGE_3_LEFT = 14
SERIAL_MSG_CFG_PAGE_3_CENTER = 15
SERIAL_MSG_CFG_PAGE_3_RIGHT = 16
SERIAL_MSG_CFG_END = 17

SEND_CONFIG = False

MAX_BUTTON_STRING_LEN = 15  # max length of button string supported by the embedded code


def handle_button_press(screen, button, config):
    """
    process button press to preform action
    :param screen: screen the button was on
    :param button: button that was pressed
    :param config: configuration data
    :return: None
    """
    print("Screen:" + str(screen) + " button:" + str(button))

    cmd = ""
    if button == 0:
        cmd = config["pages"][screen]["left_cmd"]
    elif button == 1:
        cmd = config["pages"][screen]["center_cmd"]
    elif button == 2:
        cmd = config["pages"][screen]["right_cmd"]

    if cmd.startswith("<") and cmd.endswith(">"):
        cmd = cmd[1:-1]  # remove the <>
        pyautogui.press(cmd)
    else:
        os.system(cmd)


def send_str(ser, msg_id, str_data):
    """
    Send a message on serial containing a string
    :param ser: Serial data port
    :param msg_id: message ID to send
    :param str_data: data to send
    :return: None
    """
    # encode the string for the embedded
    str_bytes = str_data.encode("utf-8")

    # determine the length of the string
    string_len = len(str_bytes)

    # create packet format
    pack_frmt = f"II{string_len}s"

    # error check string length
    if string_len > MAX_BUTTON_STRING_LEN:
        print(f"ERROR: button string {str_bytes} is too long")
    # send the packet
    else:
        pkt = struct.pack(pack_frmt, msg_id, string_len, str_bytes)
        ser.write(pkt)

    time.sleep(0.1)


def send_config(config, ser):
    """
    pack up the config and send it to the servo deck
    :param config: config structure
    :param ser: Serial connection
    :return: None
    """
    if "pages" not in config:
        print("ERROR: pages config not found.")
    else:
        # send the config data
        page_cnt = 0
        for page in config["pages"]:
            send_str(ser, SERIAL_MSG_CFG_PAGE_0_LEFT + (page_cnt * 3), page["left_button"])
            send_str(ser, SERIAL_MSG_CFG_PAGE_0_CENTER + (page_cnt * 3), page["center_button"])
            send_str(ser, SERIAL_MSG_CFG_PAGE_0_RIGHT + (page_cnt * 3), page["right_button"])
            page_cnt += 1

        # send the end message with the number of pages
        pkt = struct.pack("III", SERIAL_MSG_CFG_END, 4, page_cnt)
        ser.write(pkt)

        # send the images
        page_cnt = 0
        for page in config["pages"]:
            send_image(ser, page["image"], page_cnt)
            page_cnt += 1

        # print complete
        print("Config Load Complete")


def send_image(ser, file_name, image_idx):
    """
    Send image to the embedded
    :param ser: serial connection
    :param file_name: name of image from config
    :param image_idx: index of image
    :return: None
    """
    # local variables
    tx_buffer_count = 0
    line_counter = 1
    byte_count = 0
    header_file_bytes = struct.pack("")

    # read in header file
    with open(file_name, "r") as fp:
        lines = fp.readlines()
        num_lines = len(lines) + 1

        # calculate the number of total bytes
        for line in lines:
            if "0x" not in line:
                continue
            line_bytes = line.split(",")
            for b in line_bytes:
                if "\n" not in b:
                    byte_count += 1

        # send header
        pkt_hdr = struct.pack("II", image_idx, byte_count)
        ser.write(pkt_hdr)

        # reset variables
        byte_count = 0

        # actually send data
        for line in lines:
            if "0x" not in line:
                continue
            line_bytes = line.split(",")

            # packet up data from header file
            for b in line_bytes:
                if "\n" not in b:
                    header_file_bytes += struct.pack("B", int(b, 16))
                    byte_count += 1
                    tx_buffer_count += 1

            # send packet
            ser.write(header_file_bytes)
            header_file_bytes = struct.pack("")
            tx_buffer_count = 0

            # print status
            print(str(line_counter) + "/" + str(num_lines))
            line_counter += 1

    # delay
    time.sleep(1)


def main():
    # check input
    if len(sys.argv) != 2:
        print("ERROR: configuration json missing")
        print("Usage: servo_deck_companion_app.py config.json")
        exit(-1)

    # read in config
    with open(sys.argv[1], "r") as file:
        config_data = json.load(file)
        config_sent = False

        # look for dropped connection
        while True:
            try:
                # open serial port to embedded
                with serial.Serial(config_data["comm_port"], "115200", timeout=1) as ser:
                    print("Serial Port Opened...")

                    # send the config to the embedded
                    if not config_sent:
                        send_config(config_data, ser)
                        config_sent = True

                    # main loop
                    while True:
                        if ser.in_waiting > 0:

                            # read in data
                            raw_data = ser.readline()

                            # unpack header
                            [hdr_id, hdr_size] = struct.unpack_from("II", raw_data, 0)

                            # handle button press
                            if hdr_id == SERIAL_MSG_BTN_PRESS:
                                if hdr_size == 2:
                                    [screen, button] = struct.unpack_from("BB", raw_data, 8)
                                    handle_button_press(screen, button, config_data)
            except:
                pass


if __name__ == main():
    main()
