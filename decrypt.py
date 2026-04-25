import serial
from Crypto.Cipher import AES

key = bytes([
0x10,0x22,0x33,0x44,
0x55,0x66,0x77,0x88,
0x99,0xAA,0xBB,0xCC,
0xDD,0xEE,0xFF,0x11
])

iv = bytes([
0x01,0x02,0x03,0x04,
0x05,0x06,0x07,0x08,
0x09,0x0A,0x0B,0x0C,
0x0D,0x0E,0x0F,0x10
])

ser = serial.Serial("COM3",115200,timeout=1)   # change port

while True:
    line = ser.readline().decode().strip()

    if not line:
        continue

    try:
        encrypted = bytes.fromhex(line)

        cipher = AES.new(key, AES.MODE_CBC, iv)
        decrypted = cipher.decrypt(encrypted)

        pad = decrypted[-1]
        decrypted = decrypted[:-pad]

        msg = decrypted.decode()
        parts = msg.split(",")

        print("Touch Sensor :", parts[0])
        print("Sound Sensor :", parts[1])
        print("Temperature  :", parts[2], "C")
        print("----------------------")

    except:
        print("Decrypt Error")