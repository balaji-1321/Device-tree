#!/usr/bin/env python3
import sys
import serial
import time

# CHANGE your serial port here if needed
DEFAULT_PORT = "/dev/ttyACM0"   # Linux (STLink VCP)
# DEFAULT_PORT = "COM5"         # Windows example
# DEFAULT_PORT = "/dev/ttyUSB0" # USB-Serial example

BAUD = 115200

def send_command(port, cmd):
    try:
        print(f"\nOpening UART port: {port} @ {BAUD}...\n")
        ser = serial.Serial(port, BAUD, timeout=1)
        time.sleep(0.2)  # Let STM32 reset (USB reconnect delay)

        full_cmd = cmd.strip() + "\r\n"
        print(f"Sending command: {full_cmd.strip()}")
        ser.write(full_cmd.encode("utf-8"))

        time.sleep(0.1)

        print("\nResponse:")
        while True:
            line = ser.readline().decode(errors="ignore")
            if not line:
                break
            print(line.rstrip())

        ser.close()
        print("\nDone.\n")

    except serial.serialutil.SerialException as e:
        print("\n❌ Serial Error:", e)
        print("Check:")
        print(" - Correct port name?")
        print(" - Board connected?")
        print(" - Permission issues? (Linux: sudo usermod -a -G dialout $USER)\n")
        sys.exit(1)


def help_menu():
    print("""
Usage:
  python3 uart_cli.py "command" [port]

Examples:
  python3 uart_cli.py "on 12"
  python3 uart_cli.py "off 15"
  python3 uart_cli.py "toggle 13"
  python3 uart_cli.py "blink 14"
  python3 uart_cli.py "list"

Optional specify port:
  python3 uart_cli.py "on 12" COM6
  python3 uart_cli.py "list" /dev/ttyUSB0
""")


if __name__ == "__main__":
    if len(sys.argv) < 2:
        help_menu()
        sys.exit(0)

    cmd = sys.argv[1]
    port = sys.argv[2] if len(sys.argv) > 2 else DEFAULT_PORT

    send_command(port, cmd)
