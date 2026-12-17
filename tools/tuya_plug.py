"""
Control a Tuya Wi-Fi smart plug over your home network (no cloud).

Setup (once):   py -m pip install tinytuya
Usage:          py tuya_wifi.py status | on | off | toggle

Your PC must be on the same network as the plug.
"""
import sys
import tinytuya

DEVICE_ID = "ebf82eee02aab55d410fjx"
LOCAL_KEY = "+fKEyH8tSP#W`[>y"   # the local_key field, usually 16 characters
ADDRESS = "192.168.1.211"   # found by tinytuya scan; use "Auto" if it changes
SWITCH_DP = 1

if LOCAL_KEY == "PUT_LOCAL_KEY_HERE":
    sys.exit("Fill in LOCAL_KEY at the top of this file first.")

cmd = (sys.argv[1] if len(sys.argv) > 1 else "status").lower()

# Try the protocol versions Tuya plugs use until one answers.
for version in (3.4, 3.3, 3.5, 3.1):
    plug = tinytuya.OutletDevice(DEVICE_ID, ADDRESS, LOCAL_KEY, version=version)
    plug.set_socketTimeout(4)
    status = plug.status()
    if status and "dps" in status:
        break
else:
    sys.exit(f"No answer from the plug. Last reply: {status}")

print(f"Connected at {plug.address} using protocol {version}")
dps = status["dps"]
if cmd in ("on", "off", "toggle"):
    target = (not dps.get(str(SWITCH_DP), False)) if cmd == "toggle" else cmd == "on"
    plug.set_status(target, SWITCH_DP)
    dps = plug.status().get("dps", dps)
    print("Switched", "ON" if target else "OFF")
print("Datapoints:", dps)
print("Plug is", "ON" if dps.get(str(SWITCH_DP)) else "OFF")