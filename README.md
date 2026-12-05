# Arduino UNO Q — Dual-Processor USB/Wi-Fi Oscilloscope & 4-Bit R-2R DAC Testbed

A closed-loop signal generation and acquisition testbed built on the **Arduino UNO Q** (STM32U585 MCU + Debian Linux MPU). The STM32 synthesizes a 4-bit quantized sine wave via a breadboarded **R-2R resistor ladder DAC** (`1 kΩ` / `2 kΩ`) and samples the analog output back at **~5 kSa/s** (`12-bit` resolution), streaming frames over `Arduino_RouterBridge` to a FastAPI/WebUI backend and an HTML5 Canvas oscilloscope interface.

<img width="1091" height="745" alt="image" src="https://github.com/user-attachments/assets/940480fa-b737-49ad-9f37-c4d0b2b12f73" />



## System Architecture

1. **Signal Generation (4-Bit R-2R Ladder DAC):**
   - Four STM32 digital outputs (`D2` = LSB through `D5` = MSB) drive a weighted `1 kΩ` / `2 kΩ` R-2R resistor network.
   - Cycles through a 32-sample sine lookup table (`0`–`15`), producing 16 discrete voltage steps from `0.00 V` to `~3.09 V` ($\frac{15}{16} \times 3.3\text{ V}$) at `~156 Hz`.
   - Optional `0.47 µF`–`1 µF` capacitor from `Node 3 (A0)` to `GND` acts as an RC low-pass filter ($f_c \approx 160\text{–}340\text{ Hz}$) to smooth quantization steps into a continuous analog curve.

2. **Real-Time Acquisition (STM32U585 Firmware — `sketch/sketch.ino`):**
   - Samples `A0` using the internal 12-bit SAR ADC (`0`–`4095` across `0 V`–`3.3 V`, `~0.81 mV/LSB`) in 100-sample bursts at `200 µs` intervals (`~5 kSa/s`).
   - Exposes `capture_frame()` to the Linux processor via `Arduino_RouterBridge`.

3. **Web Backend & Visualization (`python/main.py` & `assets/index.html`):**
   - Python `WebUI` backend exposes `GET /frame`, polling `Bridge.call("capture_frame")` and serving JSON sample arrays.
   - HTML5 Canvas UI renders calibrated **Voltage (`V`)** and **Time (`ms`)** axes, live `V_avg`, `V_pp`, `V_max`, and `V_min` telemetry, and Pause/Resume capture control.

## Breadboard Wiring (`1 kΩ` & `2 kΩ` R-2R Ladder)

| Pin / Rail | Component | Connection |
| :--- | :--- | :--- |
| `GND` | `2 kΩ` resistor | `GND` $\rightarrow$ `Node 0` |
| `D2` (LSB) | `2 kΩ` resistor | `D2` $\rightarrow$ `Node 0` |
| `Node 0` $\rightarrow$ `Node 1` | `1 kΩ` resistor | Ladder series leg |
| `D3` | `2 kΩ` resistor | `D3` $\rightarrow$ `Node 1` |
| `Node 1` $\rightarrow$ `Node 2` | `1 kΩ` resistor | Ladder series leg |
| `D4` | `2 kΩ` resistor | `D4` $\rightarrow$ `Node 2` |
| `Node 2` $\rightarrow$ `Node 3` | `1 kΩ` resistor | Ladder series leg |
| `D5` (MSB) | `2 kΩ` resistor | `D5` $\rightarrow$ `Node 3` |
| `Node 3` ($V_{\text{out}}$) | Jumper wire | `Node 3` $\rightarrow$ `A0` |
| `Node 3` $\rightarrow$ `GND` | `1 µF` capacitor *(optional)* | RC low-pass reconstruction filter |

## Running the Project

1. Open the project folder in **Arduino App Lab** on the Arduino UNO Q.
2. Click **Run** to compile/flash the STM32 firmware via OpenOCD and launch the `WebUI` container.
3. Open `http://localhost:7000` (or your UNO Q's local IP on port `7000`) in a browser.
