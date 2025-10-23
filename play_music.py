
import paho.mqtt.client as mqtt
import webbrowser

# YouTube link to play
YOUTUBE_URL = "https://www.youtube.com/watch?v=dQw4w9WgXcQ"  # change this

def on_connect(client, userdata, flags, rc):
    if rc == 0:
        print("✅ Connected to MQTT broker")
        client.subscribe("music/play")
    else:
        print(f"❌ Connection failed, code {rc}")

def on_message(client, userdata, msg):
    payload = msg.payload.decode()
    print(f"📩 Received: {payload}")
    if payload.strip().lower() == "play_music":
        print("🎵 Opening YouTube...")
        webbrowser.open(YOUTUBE_URL)

client = mqtt.Client()
client.on_connect = on_connect
client.on_message = on_message

try:
    client.connect("localhost", 1883, 60)
except Exception as e:
    print(f"Error connecting to MQTT broker: {e}")
    exit(1)

print("📡 Listening for 'play' messages...")
client.loop_forever()
