#!/usr/bin/env python3
"""
PC-side burst stress test for STM32F756ZG UartRx / FreeRTOS-Plus-CLI (921600 baud).

Requirements:
    pip install pyserial

Usage:
    python uart_rx_burst_test.py --port COM5
    python uart_rx_burst_test.py --port COM5 --burst 30 --baud 921600
"""

import argparse
import sys
import time

try:
    import serial
    import serial.tools.list_ports
except ImportError:
    print("Missing dependency: install with 'pip install pyserial'")
    sys.exit(1)


COMMANDS = [
    ("stats\r\n", "Stats Command has received"),
    ("net ip 1.2.3.4\r\n", "Net Command has received"),
    ("test uart\r\n", "Test Command has received"),
]


def list_ports() -> None:
    ports = list(serial.tools.list_ports.comports())
    if not ports:
        print("No serial ports found.")
        return
    print("Available serial ports:")
    for p in ports:
        print(f"  {p.device} - {p.description}")


def read_until_idle(ser: serial.Serial, idle_s: float = 0.25, max_s: float = 3.0) -> str:
    chunks = []
    start = time.monotonic()
    last_rx = start

    while True:
        waiting = ser.in_waiting
        if waiting > 0:
            chunks.append(ser.read(waiting))
            last_rx = time.monotonic()
        else:
            now = time.monotonic()
            if (now - last_rx) >= idle_s or (now - start) >= max_s:
                break
            time.sleep(0.005)

    return b"".join(chunks).decode("ascii", errors="replace")


def run_burst_test(port: str, baud: int, burst_count: int, timeout_s: float) -> int:
    print(f"Opening {port} @ {baud} baud...")
    with serial.Serial(port=port, baudrate=baud, timeout=0.05) as ser:
        # Drain any boot banner / previous output
        time.sleep(0.15)
        ser.reset_input_buffer()

        # Test 1: Back-to-back burst of valid commands
        payload = bytearray()
        expected_counts = {resp: 0 for _, resp in COMMANDS}
        for i in range(burst_count):
            cmd, resp = COMMANDS[i % len(COMMANDS)]
            payload.extend(cmd.encode("ascii"))
            expected_counts[resp] += 1

        print(f"\n[1/4] Sending back-to-back burst ({burst_count} commands, {len(payload)} bytes)...")
        t0 = time.monotonic()
        ser.write(payload)
        ser.flush()
        output = read_until_idle(ser, idle_s=0.3, max_s=timeout_s)
        elapsed_ms = (time.monotonic() - t0) * 1000.0

        total_matched = 0
        for resp, expected in expected_counts.items():
            got = output.count(resp)
            total_matched += got
            print(f"  '{resp}': {got} / {expected}")

        queue_full_count = output.count("CLI queue full")
        print(f"  'CLI queue full' warnings: {queue_full_count}")
        print(f"  Elapsed (including idle wait): {elapsed_ms:.1f} ms")
        print(f"  Accounted commands: {total_matched + queue_full_count} / {burst_count}")

        # Test 2: Overlong command (> 127 bytes) must not crash or stall CLI
        print("\n[2/4] Sending overlong command (180 chars + CRLF)...")
        long_cmd = b"test " + (b"A" * 175) + b"\r\n"
        ser.write(long_cmd)
        ser.flush()
        long_out = read_until_idle(ser, idle_s=0.2, max_s=1.5)
        long_ok = "Test Command has received" in long_out
        print(f"  Clamped command handled cleanly: {'PASS' if long_ok else 'FAIL'}")

        # Test 3: Backspace / DEL / LF-only editing
        print("\n[3/4] Sending edited command with BS/DEL/LF-only...")
        edit_seq = b"sX\x08tY\x7Fats\n"
        ser.write(edit_seq)
        ser.flush()
        edit_out = read_until_idle(ser, idle_s=0.2, max_s=1.5)
        edit_ok = "Stats Command has received" in edit_out
        print(f"  BS/DEL/LF sequence: {'PASS' if edit_ok else 'FAIL'}")

        # Test 4: Final health check after all stress traffic
        print("\n[4/4] Final sanity check ('stats\\r\\n')...")
        ser.write(b"stats\r\n")
        ser.flush()
        final_out = read_until_idle(ser, idle_s=0.2, max_s=1.5)
        final_ok = ("Stats Command has received" in final_out) and ("> " in final_out)
        print(f"  CLI alive with prompt: {'PASS' if final_ok else 'FAIL'}")

        accounted_ok = (total_matched + queue_full_count) == burst_count
        all_ok = accounted_ok and long_ok and edit_ok and final_ok
        print("\nSUMMARY:", "PASS" if all_ok else "CHECK RESULTS ABOVE")
        return 0 if all_ok else 1


def main() -> int:
    parser = argparse.ArgumentParser(description="PC burst stress test for UartRx CLI.")
    parser.add_argument("--port", help="Serial port (e.g. COM5 or /dev/ttyACM0)")
    parser.add_argument("--baud", type=int, default=921600, help="Baud rate (default: 921600)")
    parser.add_argument("--burst", type=int, default=25, help="Commands per burst (default: 25)")
    parser.add_argument("--timeout", type=float, default=3.0, help="Max read wait seconds")
    args = parser.parse_args()

    if not args.port:
        list_ports()
        print("\nPass --port <COMx> to run the test.")
        return 0

    return run_burst_test(args.port, args.baud, args.burst, args.timeout)


if __name__ == "__main__":
    sys.exit(main())
