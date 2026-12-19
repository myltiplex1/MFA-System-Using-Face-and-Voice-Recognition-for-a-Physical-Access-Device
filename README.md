# MFA Device: Face + Voice Multi-Factor Authentication

A multi-factor authentication (MFA) device combining face and voice recognition, designed to run on an NVIDIA Jetson Nano. The device requires both facial recognition and voice verification before granting physical access. It is intended for secure spaces such as labs, offices, and data centers.

---

## Demo video

Watch the project demo on Vimeo: [MFA](https://vimeo.com/1116588015?share=copy)

## 🚀 Features
- Face recognition using a CSI or USB camera.
- Voice authentication using mel-spectrograms and a ResNet ONNX model.
- Training pipeline to build a database of known faces.
- PIR motion sensor to trigger recognition flow.
- 1.8" SPI TFT display for user feedback i.e Display messages and   captured images on an ST7735 RGB screen.
- Serial communication with ESP8266 to open/close the door via servo.
- Multi-step verification:
  1. Detect face → Recognize authorized person.
  2. Voice authentication → Say the "magic word".
  3. On success → Send `Open` command to ESP8266 to unlock.
---

## 📂 Project structure (summary)
- `main.py`: main entry point and device orchestration  
- `train_faces.py`: train and save face embeddings
- `pir_capture.py`: motion detection and image capture  
- `display_utils.py`: TFT display initialization and text rendering  
- `audio.py`: audio recording utilities  
- `audio_spec.py`: convert audio to spectrogram  
- `audio_pred.py`: predict speaker class from spectrogram  
- `known/` - Folder with known faces (images for training) 
- `model/voice/`: contains the model and labels.txt file
- `image_capture.py`: camera initialization and image capture
- `face_model.pkl`  - a pkl file with saved embeddings (generated after training)
- `servo_serial.py`: test face recognition + servo serial communication
- `firmware/door_servo/door_servo.ino`: ESP8266 firmware that drives the door servo when the Jetson sends `Open`
- `firmware/tests/servo_test/servo_test.ino`: servo sweep test for checking the servo and wiring
- `firmware/tests/solenoid_relay_test/solenoid_relay_test.ino`: relay test for the solenoid lock option
---

## 🔧 Setup & Training

### 1. Train Face Recognition Model
- Place images of known people inside the `known/` folder
- Train a face recognition model and save it as `face_model.pkl`.

```bash
python train_faces.py
```
### 2. Train / Use Voice Recognition Model
- Prepare dataset of spoken keywords or passphrases recording audio:

```bash
python audio.py
```
- Convert audio into spectrograms:

```bash
python audio_spec.py
```
- Train a ResNet model (export as .onnx)
- Save the model and labels in: 
    `model/voice/resnet.onnx`
    `model/voice/labels.txt`
- Classifies with:

```bash
python audio_pred.py
```
### 3. Configure Serial Communication
- ESP8266 listens for the Open command over serial.
- When access is granted, the Jetson sends `Open`. The ESP8266 sweeps the servo from 0° to 180° to unlock the door, holds it open for 5 seconds, sweeps it back to 0° and replies `Closed`. The whole cycle takes about 8 seconds, which fits inside the 10 second serial timeout in `main.py`.
- Set the correct port in main.py:

```bash
import serial
ser = serial.Serial('/dev/ttyUSB0', 9600, timeout=10)
```
#### Notes:
- Replace /dev/ttyUSB0 with your actual serial port. On Windows this will be a COM port (for example COM3).
- Ensure the baud rate and timeout match the ESP8266's configuration.

### 4. Flash the ESP8266 door firmware
1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and add ESP8266 support by following the [ESP8266 Arduino core instructions](https://github.com/esp8266/Arduino#installing-with-boards-manager). The `Servo` library comes with the core.
2. Wire the servo to the ESP8266 as shown in the table below.
3. Upload `firmware/tests/servo_test/servo_test.ino` first. The servo should sweep back and forth continuously, which confirms the wiring.
4. Upload `firmware/door_servo/door_servo.ino`.
5. To test it on its own, open the Serial Monitor at 9600 baud with the line ending set to "Newline" and type `Open`. The servo should open, wait 5 seconds, close and print `Closed`.
6. Connect the ESP8266 to the Jetson Nano with its USB cable. It appears on the Jetson as `/dev/ttyUSB0` (check with `ls /dev/ttyUSB*`).

| Servo wire | ESP8266 (NodeMCU) pin |
|---|---|
| Signal (orange or yellow) | D4 (GPIO2) |
| Power (red) | 5 V (VIN when the board is powered over USB, or an external 5 V supply) |
| Ground (brown or black) | GND |

If the servo runs from an external 5 V supply, connect that supply's ground to the ESP8266 GND as well.

#### Solenoid lock option
`firmware/tests/solenoid_relay_test/solenoid_relay_test.ino` checks a solenoid lock driven through a relay module. It unlocks the solenoid for 10 seconds, locks it for 10 seconds and repeats, printing each step to the Serial Monitor at 9600 baud. The sketch drives the relay input LOW to unlock, which suits the common active-low relay modules.

| Relay module pin | Connection |
|---|---|
| IN | ESP8266 D4 (GPIO2) |
| VCC | ESP8266 VIN (5 V) |
| GND | ESP8266 GND |
| COM and NO | In series with the solenoid and its own power supply (usually 12 V) |

Fit a flyback diode across the solenoid terminals to protect the relay contacts. The door firmware in `firmware/door_servo` drives a servo, so it needs adapting before it can drive the relay in the full device.

## ⚙️ Software prerequisites (Jetson Nano)
- Python 3.6+ (or Python compatible with Jetson packages)
- face-recognition (requires dlib; install a Jetson-compatible build)
- Packages (install on Jetson Nano):
  - cmake
  - gfortran
  - libopenblas-dev
  - liblapack-dev

Notes:
- dlib on Jetson often requires building from source or using a prebuilt wheel for Jetson;
- Save Python dependencies in `requirements.txt` and install with:
  ```bash
  python3 -m pip install -r requirements.txt
  ```

---

## 🔧 Hardware (suggested)
- NVIDIA Jetson Nano (4GB recommended)
- CSI camera or USB camera
- PIR motion sensor
- 1.8" TFT display (SPI)
- ESP8266 (serial interface) for lock control
- Servo motor or solenoid lock with relay
- USB microphone
- SD Card (64GB, high-speed)

### Example display pin connections
| Display Pin | Jetson Nano Pin |
|-------------|-----------------|
| GND         | GND             |
| VCC         | 3.3V / 5V       |
| LED         | 3.3V / 5V       |
| SCK         | Pin 23 (SCK)    |
| SDA (MOSI)  | Pin 19 (MOSI)   |
| A0 (DC)     | Pin 22 (D25)    |
| RESET       | Pin 18 (D24)    |
| CS          | Pin 24 (CE0)    |

---

## 🛠️ Useful commands (Jetson / Linux)
Video Devices
- List processes using camera device:
  ```bash
  sudo lsof /dev/video0
  ```

SPI Setup
- Load SPI and verify:
  ```bash
  sudo modprobe spidev
  lsmod | grep spi
  ls /dev/spidev*
  ```

Audio Devices
- List capture devices:
  ```bash
  arecord -l
  ```

Device troubleshooting tips:
- If camera missing, check `vcgencmd` / device tree overlays or use `v4l2-ctl --list-devices`.
- For audio issues, ensure PulseAudio/ALSA is configured and mic is detected.

---

## ▶️ Usage

1. Power up the Jetson Nano and connect all peripherals.
2. Ensure face embeddings model and the trained audio model files are present in the project root (or in configured model paths).
3. Run the main program:
   ```bash
   python3 main.py
   ```

Flow:
- PIR detects motion
- Camera captures image
- Face recognition → if matched, prompt for voice input
- Voice spectrogram classification → if matched, unlock door via ESP8266

---

## 🔒 Expected impact

This device strengthens security where single-factor authentication is insufficient.

Applications:
- Banks and financial institutions
- Data centers
- Research labs
- Secure offices and smart homes

---
