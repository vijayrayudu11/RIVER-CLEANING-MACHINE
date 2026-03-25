 🌊 ESP32 River Cleaning Boat (Basic Project)

## 📌 Overview

This project is a **basic river cleaning boat prototype** built using an ESP32 microcontroller. The boat is remotely controlled over Wi-Fi through a simple web interface, allowing the user to navigate it across water surfaces and assist in collecting floating waste.

The goal of this project is to demonstrate a **low-cost, scalable solution** for cleaning rivers, lakes, and ponds.

---

## 🎯 Features

* 📶 Wi-Fi-based control using ESP32 (Access Point mode)
* 🌐 Web-based interface (no app installation required)
* 🚤 Direction control: Forward, Backward, Left, Right, Stop
* ⚙️ PWM speed control for motors
* 🔋 Suitable for battery-powered operation
* 🧩 Simple and beginner-friendly design

---

## 🛠️ Components Required

* ESP32 Development Board
* Motor Driver Module (L298N or similar)
* 2x DC Motors (for propulsion)
* Boat chassis (DIY or ready-made)
* Battery (Li-ion/LiPo recommended)
* Jumper wires
* Floating waste collection mechanism (net/conveyor - optional)

---

## 🔌 Pin Configuration

| Function             | ESP32 Pin |
| -------------------- | --------- |
| Left Motor Forward   | GPIO 14   |
| Left Motor Backward  | GPIO 12   |
| Left Motor Enable    | GPIO 13   |
| Right Motor Forward  | GPIO 5    |
| Right Motor Backward | GPIO 4    |
| Right Motor Enable   | GPIO 0    |

---

## 🚀 How It Works

1. ESP32 creates a Wi-Fi hotspot named **"BoatController"**.
2. User connects their phone/laptop to this network.
3. Open browser and go to:

   ```
   http://192.168.4.1
   ```
4. A control panel appears with navigation buttons.
5. Commands are sent to ESP32, which drives motors accordingly.

---

## 📂 Project Structure

```
BoatController/
│── BoatController.ino   # Main Arduino code
│── README.md            # Project documentation
```

---

## ⚙️ Installation & Setup

1. Install Arduino IDE
2. Add ESP32 board support
3. Open `BoatController.ino`
4. Select board:

   ```
   ESP32 Dev Module
   ```
5. Upload code to ESP32
6. Power the circuit
7. Connect to Wi-Fi:

   ```
   SSID: BoatController
   Password: 12345678
   ```

---

## 🧪 Testing

* Place the boat in water
* Connect to Wi-Fi and open the control page
* Test each direction button
* Ensure motors respond correctly

---

## 🌱 Future Improvements

* ♻️ Automatic trash detection using sensors/camera
* 📍 GPS tracking system
* 🔋 Solar charging system
* 📡 Long-range communication (LoRa)
* 🤖 Autonomous navigation

---

## ⚠️ Safety Notes

* Ensure proper waterproofing of electronics
* Avoid overloading motors
* Use proper battery protection circuits
* Test in controlled environments before real deployment

---

## 🤝 Contribution

This is a beginner-friendly project. Contributions and improvements are welcome!



## 🙌 Acknowledgment

Inspired by the need for **clean and sustainable water bodies** using simple embedded systems.

---
