
This is a ESP32-WROOM-32 coupled to a cheap bluetooth speaker to make a remote audio alert device. 

- Instead of using pre-recorded audio, it generates sounds onboard via synthesis. Sound effects and TTS for voice alerts from MQTT topic posts; the bluetooth function of the speaker isn't used, any amplified speaker could be used.
- System operation and health is monitored via a cricket effect which follows temperature, indicates network activity in the absense of alerts, and provides a failsafe; if you stop hearing a cricket, it's down and you won't get alerts.

## MQTT Alert Triggering

- Serial terminal provides a menu, e.g. You can trigger a sound or check network and MQTT connection status.

## MQTT Alert Triggering

- Any MQTT message published to a topic starting with `alert/` is matched by name to a sound effect, or ignored if there is no match.

- Alert sounds and speech can be triggered via MQTT topics:
  - `alert/doorbell`: Synthesized two-tone doorbell. Typically used when someone is seen at the front porch
  - `alert/chicken`: Angry chicken clucking. Because we have chickens. And we care about them. And so do racoons. 
  - `alert/tts` speaks the payload via eSpeak: Next Generation. A robotic, but easily understood voice. For things like water leaks, flood warnings, fires, evacuation notices, etc...
  - `alert/birdsong`: Random birdsong chirps. For alerts that aren't serious.
  - `alert/alert`: Dual-beep alert. For more serious alerts.
  - `alert/cricket`: Temperature-modulated cricket (optional payload overrides chirp count)

## Cricket Wood Stove & Connection Health Monitor

Real crickets change their acoustic behavior according to temperature (Dolbear's law). The onboard cricket synthesizer models this behavior and acts as a wood stove and system health monitor:

- **Temperature Emulation**: Reads the ESP32's built-in chip temperature via `getTemperatureC()` (which can easily be pointed to an external temperature sensor later). As the wood stove heats the room, the cricket chirps sound faster, higher-pitched (~4.9 kHz), and have shorter pauses between chirps. At lower temperatures, chirps sound deeper (~3.9 kHz), sluggish, and spaced further apart.
- **Minutes Since Last Message**: The number of chirps in each burst indicates how many minutes have elapsed since the last MQTT message was received (1 chirp for < 1 min, 2 chirps for 2 mins, up to a configurable cap). This lets you hear from across the room if your wood stove sensor is reporting regularly.
- **Periodic Background Chirps**: Chirps play at random intervals (configurable in [`config.h`](include/config.h), default 30–90 seconds) without needing an explicit MQTT alert command.
- **Connection & Liveness Indicator**: Automatic chirps only sound when the device is actively connected to Wi-Fi and the MQTT broker. If the system is unable to connect, loses connection, or crashes, the crickets fall completely silent—immediately alerting you that the monitoring system is offline.

## Configuration

Copy `include/secrets.h.template` to `include/secrets.h` (this file is git-ignored to prevent credentials from being committed) and enter your Wi-Fi credentials:

- **WIFI_SSID** and **WIFI_PASSWORD**: Your local Wi-Fi credentials.
- **MQTT_USER** and **MQTT_PASSWORD**: Optional MQTT credentials (leave blank if not using broker authentication).

General broker settings and topic subscriptions can be customized in [`include/config.h`](include/config.h):
- **MQTT_BROKER**: Hostname or IP of the MQTT broker (e.g. `aaeon-desktop` or `192.168.0.163`).
- **MQTT_PORT**: Default is `1883`.
- **MQTT_SUB_TOPIC**: Topic filter to subscribe to (defaults to `sensor/#`).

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

- You can check network, temperature, MQTT status, and test sounds at any time via the Serial Monitor menu (`S` for status).
