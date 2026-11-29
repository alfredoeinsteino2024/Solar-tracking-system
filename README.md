# Dual-LDR Solar Tracker

A single-axis solar tracker built on an Arduino Nano. Two light-dependent resistors (LDRs) compare light intensity on either side of a servo-mounted panel, and the servo rotates one degree at a time toward the brighter side. When there's no meaningful light, or both sides are balanced, the servo stays still.

## How It Works

1. Both LDRs are read through the ADC (`A0` and `A1`).
2. The difference `LDR1 - LDR2` is computed.
3. Decision logic, in priority order:
   - **Both readings below `darkThreshold`** → no light, servo stays static.
   - **Difference > `deadband`** → LDR1 is brighter, servo steps +1°.
   - **Difference < `-deadband`** → LDR2 is brighter, servo steps -1°.
   - **Otherwise** → light is balanced, servo stays static.
4. The servo is only written to when its position actually changes.
5. Raw readings and the current action are printed over serial at 9600 baud.

## Hardware

| Component | Qty | Notes |
|-----------|-----|-------|
| Arduino Nano (ATmega328P) | 1 | |
| LDR (photoresistor) | 2 | |
| Fixed resistor | 2 | One per LDR for the voltage divider (10 kΩ is a common choice) |
| Hobby servo (e.g. SG90 / MG90S) | 1 | |
| Jumper wires, breadboard | n/a | |

## Wiring

| Signal | Arduino Nano Pin |
|--------|------------------|
| LDR1 divider midpoint | `A0` |
| LDR2 divider midpoint | `A1` |
| Servo signal | `D9` |
| Servo power | 5V |
| Servo ground | GND |

Each LDR forms a voltage divider: one leg of the LDR to 5V, the other leg to both the analog pin and a fixed resistor to GND.

> If the servo jitters or the board resets, power the servo from an external 5V supply and share the ground with the Nano. The Nano's 5V pin is limited by what the USB port can supply.

## Configuration

| Constant | Default | Purpose |
|----------|---------|---------|
| `deadband` | `30` | Minimum LDR difference before the servo moves |
| `darkThreshold` | `100` | Below this on **both** LDRs, the system treats it as "no light" |
| `servoPosition` | `0` | Starting angle (0 to 180) |
| `delay(50)` | 50 ms | Loop interval, which sets the tracking speed (about 20°/s max) |

### Calibrating `darkThreshold`

The default of `100` is a placeholder. LDR readings depend heavily on your divider resistor and ambient conditions.

1. Upload the sketch and open the Serial Monitor (9600 baud).
2. Cover both LDRs and note the readings.
3. Set `darkThreshold` slightly above the highest "dark" value you observe.

## Usage

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Wire the circuit as shown above.
3. Open `solar_tracker.ino` and select **Tools → Board → Arduino Nano**.
4. Select **Tools → Processor → ATmega328P**. If the upload fails (common with clone boards), choose **ATmega328P (Old Bootloader)** instead.
5. Select the correct port, then upload the sketch.
6. Open the Serial Monitor at **9600 baud** to watch the output.

Example serial output:

```
LDR1: 612 | LDR2: 540 | Difference: 72
>> Moving toward LDR1
LDR1: 48 | LDR2: 61 | Difference: -13
-- No light detected: Servo static
```

## Possible Improvements

- Average multiple ADC samples to reduce noise
- Add hysteresis to prevent jitter at the deadband edge
- Scale the step size with the light difference for faster response
- Replace `delay()` with `millis()` for non-blocking operation
- Add a second servo for dual-axis tracking

