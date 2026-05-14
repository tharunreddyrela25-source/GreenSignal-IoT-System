"""
simulation.py
=============
GreenSignal — Air Pollution Traffic Management System
Python Simulation (No Hardware Required)

Run this to simulate the traffic signal logic on your PC.
Simulates MQ135 sensor readings and shows which signal gets GREEN.

Usage:
    python simulation.py

Author: Tharun Reddy
"""

import time
import random

# ── THRESHOLDS (matching Arduino code) ──────────────────────
THRESHOLD_CLEAN    = 2000
THRESHOLD_MODERATE = 5000
THRESHOLD_HIGH     = 8000000

GREEN_DURATION = 2   # seconds (reduced for simulation)
RED_DURATION   = 1

# ── SIGNAL STATE ─────────────────────────────────────────────
signals = {1: "RED", 2: "RED", 3: "RED", 4: "RED"}

def print_signals():
    print("\n  ┌────────────────────────────────┐")
    for side, state in signals.items():
        icon = "🟢" if state == "GREEN" else "🔴"
        print(f"  │  Side {side}: {icon}  {state:<6}          │")
    print("  └────────────────────────────────┘")

def all_red():
    for k in signals: signals[k] = "RED"

def set_green(side):
    all_red()
    signals[side] = "GREEN"

def get_pollution_category(ppm):
    if ppm < THRESHOLD_CLEAN:    return "CLEAN ✓", "\033[92m"      # green
    elif ppm < THRESHOLD_MODERATE: return "MODERATE ⚠", "\033[93m" # yellow
    elif ppm < THRESHOLD_HIGH:   return "HIGH ✗", "\033[91m"       # red
    else:                        return "CRITICAL ✗✗", "\033[31m"  # dark red

def simulate_cycle(ppm, sensor_sides):
    RESET = "\033[0m"
    category, color = get_pollution_category(ppm)

    print(f"\n{'='*45}")
    print(f"  {color}[AIR QUALITY] PPM: {ppm:.1f} → {category}{RESET}")
    print(f"  [SENSORS] Side1:{sensor_sides[0]}  Side2:{sensor_sides[1]}  Side3:{sensor_sides[2]}")

    if ppm > THRESHOLD_HIGH:
        all_red()
        print(f"  \033[31m[ALERT] CRITICAL POLLUTION — All signals RED!\033[0m")
        print_signals()

    elif ppm < THRESHOLD_CLEAN:
        print("  [MODE] Clean air — Normal round-robin rotation")
        for side in [1, 2, 3, 4]:
            set_green(side)
            print(f"\n  [SIGNAL] Side {side} → GREEN")
            print_signals()
            time.sleep(GREEN_DURATION)

    else:
        print("  [MODE] Moderate/High pollution — Sensor-priority mode")
        granted = False
        for i, sensor in enumerate(sensor_sides):
            if sensor == 0:  # LOW = no heavy vehicle / cleaner side
                set_green(i + 1)
                print(f"\n  [SIGNAL] Side {i+1} → GREEN (cleanest sensor reading)")
                print_signals()
                time.sleep(GREEN_DURATION)
                granted = True
                break
        if not granted:
            set_green(2)
            print("\n  [SIGNAL] Side 2 → GREEN (default balanced)")
            print_signals()
            time.sleep(GREEN_DURATION)
        all_red()
        time.sleep(RED_DURATION)

def main():
    print("\n" + "="*45)
    print("  GreenSignal — Air Pollution Traffic")
    print("  Management System — SIMULATION MODE")
    print("="*45)
    print("  Simulating 8 cycles of sensor readings...")
    print("  Press Ctrl+C to stop.\n")
    time.sleep(1)

    # Simulated scenarios
    test_scenarios = [
        (500,      [0, 1, 1]),   # Clean air, side1 clear
        (1500,     [1, 0, 1]),   # Clean air, side2 clear
        (3000,     [0, 1, 0]),   # Moderate, side1 and side3 clear
        (6000,     [1, 1, 0]),   # High, side3 clear
        (7000,     [0, 0, 1]),   # High, sides 1&2 clear
        (9000000,  [0, 1, 0]),   # CRITICAL — all red
        (4500,     [1, 1, 1]),   # All sides occupied — default
        (800,      [0, 1, 0]),   # Clean — normal rotation
    ]

    for i, (ppm, sensors) in enumerate(test_scenarios):
        print(f"\n  ━━━ Cycle {i+1} of {len(test_scenarios)} ━━━")
        simulate_cycle(ppm, sensors)
        time.sleep(0.5)

    print("\n" + "="*45)
    print("  Simulation complete.")
    print("="*45)

if __name__ == "__main__":
    main()
