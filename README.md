# Wi-Fi Embedded Oscilloscope & Function Generator (Arduino UNO Q)

A browser-based digital oscilloscope and closed-loop waveform generator built on the **Arduino UNO Q**. The system splits real-time analog acquisition and network visualization across the board's dual-processor architecture, streaming live voltage waveforms and signal metrics over Wi-Fi to an HTML5 `<canvas>` dashboard without external display hardware.

![Live Square Wave Capture](images/square_wave_capture.png)
*(Replace with your live oscilloscope screenshot and 16-level R-2R sine wave capture)*
<img width="1346" height="667" alt="image" src="https://github.com/user-attachments/assets/d055ff6c-e97f-4aed-a8c9-35c65e981473" />

---

## System Architecture

```text
┌─────────────────────────────────────┐         ┌──────────────────────────────────────┐
│      STM32U585 (Zephyr RTOS)        │         │     Qualcomm Linux (Debian/Docker)   │
│                                     │         │                                      │
│  • 12-bit ADC burst sampling (A0)   │  RPC    │  • Arduino_RouterBridge client       │
│  • ~5 kSa/s (100 samples / 20 ms)   │ ◄─────► │  • Voltage scaling & metrics (V_pp,  │
│  • 4-bit R-2R DAC output (D2–D5)    │ Bridge  │    V_avg, V_max)                     │
│  • Square-wave test signal (~D3)    │         │  • WebUI HTTP/JSON server (:7000)    │
└─────────────────────────────────────┘         └──────────────────┬───────────────────┘
                                                                   │ Wi-Fi
                                                                   ▼
                                                ┌──────────────────────────────────────┐
                                                │        Browser Frontend (Firefox)    │
                                                │  • HTML5 <canvas> 800×360 grid       │
                                                │  • Live polling & Pause/Resume       │
                                                └──────────────────────────────────────┘
