from arduino.app_utils import *
from arduino.app_bricks.web_ui import WebUI
import json

ui = WebUI()

def get_waveform():
    raw_csv = Bridge.call("capture_frame")
    if not raw_csv:
        return json.dumps({"volts": [], "vavg": 0, "vpp": 0})
    
    counts = [int(x) for x in raw_csv.split(",") if x.strip()]
    # Convert 12-bit ADC counts (0-4095) to Volts (0.0V - 3.3V)
    volts = [round((c / 4095.0) * 3.3, 3) for c in counts]
    
    v_max = max(volts) if volts else 0
    v_min = min(volts) if volts else 0
    v_avg = round(sum(volts) / len(volts), 3) if volts else 0
    v_pp = round(v_max - v_min, 3)

    return json.dumps({
        "volts": volts,
        "vavg": v_avg,
        "vpp": v_pp,
        "vmax": v_max
    })

ui.expose_api("GET", "/api/waveform", get_waveform)
App.run()
