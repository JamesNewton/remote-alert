
This is a ESP32-WROOM-32 coupled to a cheap bluetooth speaker to make a remote audio alert device. 

- Instead of using pre-recorded audio, it generates sounds onboard via synthesis. 
- The bluetooth function of the speaker isn't used. 

## MQTT Alert Triggering

When configured to connect to Wi-Fi and the MQTT broker:
- The ESP32 subscribes to `alert/#`.
- Any MQTT message published to a topic starting with `alert/` is matched by name to a sound effect, or ignored if there is no match.
- A match to `alert/tts` speaks the payload via eSpeak Next Generation. A robotic, but easily understood voice.
- Serial terminal provides a menu, e.g. You can trigger a sound or check network and MQTT connection status.

## Supported Alerts

These alert sounds can be triggered by a topic starting with "alert":
- "/doorbell" Typically used when someone is seen at the front porch
- "/alert" For more serious alerts
- "/birdsong" For alerts that aren't serious
- "/cricket" Plays randomly (quietly) to prove the system is working, and to indicate temperature... just like a real cricket. 
- "/chicken" Because we have chickens. And we care about them. And so do racoons. 
- "/tts" Which speaks the payload

# Install

I wrote this using platformio in vscode with the Arduino ecosystem

If you haven't used platformio in vscode, see: 
https://github.com/platformio/platformio-core-installer/issues/1774 
You have to close VS Code, install this:
`apt-get install python3-venv`
and then start VS Code again and select the PlatformIO extension. Takes bloody forever to install. Be patient. 

Then if you are on linux, you have to setup the udev rules:
```bash
curl -fsSL https://raw.githubusercontent.com/platformio/platformio-core/develop/platformio/assets/system/99-platformio-udev.rules | sudo tee /etc/udev/rules.d/99-platformio-udev.rules
sudo udevadm control --reload-rules
sudo udevadm trigger
```
Then you might be able to select the stupid alien cockroach icon from the left and clcik "Upload" under esp32dev / General. 

## Configuration

Copy `include/secrets.h.template` to `include/secrets.h` (this file is git-ignored to prevent credentials from being committed) and enter your Wi-Fi credentials:

- **WIFI_SSID** and **WIFI_PASSWORD**: Your local Wi-Fi credentials.
- **MQTT_USER** and **MQTT_PASSWORD**: Optional MQTT credentials (leave blank if not using broker authentication).

General broker settings and topic subscriptions can be customized in [`include/config.h`](include/config.h):
- **MQTT_BROKER**: Hostname or IP of the MQTT broker (e.g. `aaeon-desktop` or `192.168.0.163`).
- **MQTT_PORT**: Default is `1883`.
- **MQTT_SUB_TOPIC**: Topic filter to subscribe to (defaults to `sensor/#`).


