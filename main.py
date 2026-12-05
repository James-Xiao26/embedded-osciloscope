from arduino.app_bricks.web_ui import WebUI
from arduino.app_utils import App, Bridge

ui = WebUI()


def get_frame():
  try:
    csv_data = Bridge.call("capture_frame")
    if csv_data:
      samples = [int(x) for x in str(csv_data).split(",") if x.strip()]
      return {"samples": samples}
  except Exception as e:
    print("Frame capture error:", e)
  return {"samples": []}


def set_config(payload: dict):
  try:
    freq = float(payload.get("freq", 156.25))
    vpp = float(payload.get("vpp", 3.10))
    wave_type = int(payload.get("type", 0))
    Bridge.call("set_wave", freq, vpp, wave_type)
    return {"status": "ok", "freq": freq, "vpp": vpp, "type": wave_type}
  except Exception as e:
    print("Config update error:", e)
    return {"status": "error", "detail": str(e)}


ui.expose_api("GET", "/frame", get_frame)
ui.expose_api("POST", "/config", set_config)

App.run()
