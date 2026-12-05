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


ui.expose_api("GET", "/frame", get_frame)

App.run()
