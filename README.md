Embedded AES Communication System for Smart IoT Devices

Overview

The project demonstrates real-time data acquisition, symmetric cryptography, and secure communication between an IoT device and a host system.

Features:
Multi-sensor integration (touch, humidity, sound)
Real-time data acquisition
AES-based encryption on device
Decryption and visualization on laptop
Lightweight embedded implementation

Hardware Components:
ESP32
DHT22 humidity sensor
Touch sensor
Sound sensor
Connecting wires / breadboard
Software Stack
ESP32 firmware (C/C++ using Arduino framework)
mbedTLS (AES implementation)
Python script (laptop-side decryption)

System Architecture:
Sensors collect environmental/input data
ESP32 formats data into a fixed structure
Data is encrypted using AES (128-bit key)
Encrypted payload is transmitted over Wi-Fi
Laptop receives and decrypts data
Output is displayed/logged

Data Format:
Plaintext structure:
{
  temperature: float,
  humidity: float,
  sound_level: int,
  touch_state: int
}

Encrypted packet:

[ IV | Ciphertext ]
Encryption Details:
Algorithm: AES-128
Mode: (mention what you used: ECB / CBC / GCM)
Key: 16-byte symmetric key
Library: mbedTLS

Setup Instructions:
ESP32
Install Arduino IDE and ESP32 board support
Install required libraries (DHT, mbedTLS)
Upload firmware to ESP32
Configure Wi-Fi credentials
Laptop
Install Python 3
Install dependencies:
pip install pycryptodome
Run decryption script:
python receiver.py

Example Output:
Temperature: 26.4°C
Humidity: 61%
Sound Level: 320
Touch: Detected

Use Cases:
Secure IoT telemetry
Sensor data protection
Embedded cryptography demonstrations
Academic cybersecurity projects

Security Limitations:
Static encryption key stored in firmware
No authentication (if not using GCM)
Vulnerable to replay or tampering attacks
No secure key exchange mechanism

Improvements:
Replace AES-CBC/ECB with AES-GCM
Implement dynamic IV per transmission
Add message authentication
Use TLS instead of custom crypto layer
Secure key storage (e.g., hardware-backed)

License:
MIT License
