# 🌿 AI-Based Plant Disease Detection using ESP32-CAM

An IoT + AI powered smart pesticide system that detects tomato leaf disease using an ESP32-CAM and a TensorFlow model running on a Flask backend.

The system:
- 📷 Streams live video from ESP32-CAM
- 🧠 Captures image and sends to AI model
- 📊 Calculates infection percentage
- 🚨 Determines severity level
- 🚿 Automatically triggers pesticide spray using a relay

---

## 🚀 System Architecture

ESP32-CAM  
→ Captures image  
→ Sends to Flask backend  
→ TensorFlow model predicts disease  
→ Returns JSON result  
→ ESP32 triggers relay if needed  

---

## 🧠 AI Model Details

- Binary classification (Healthy vs Diseased)
- Custom-trained TensorFlow model
- Infection percentage calculated using HSV masking
- Severity Levels:
  - 0 → Healthy
  - 1 → Mild
  - 2 → Moderate
  - 3 → Severe
  - -1 → No leaf detected

---

## 📂 Project Structure

```
AI-Plant-Disease-ESP32/
│
├── esp32/
│   └── esp32_ai_camera.ino
│
├── backend/
│   ├── server.py
│   └── requirements.txt
│
├── model/
│   └── (Place .keras model file here)
│
└── README.md
```

---

## ⚙️ Hardware Used

- ESP32-CAM (AI Thinker)
- Relay Module
- Pesticide Pump
- External 5V Power Supply

---

## 🛠️ Setup Instructions

### 🔹 1. Backend Setup

```bash
cd backend
pip install -r requirements.txt
python server.py
```

Server runs on:
```
http://<PC-IP>:5000
```

---

### 🔹 2. ESP32 Setup

1. Open Arduino IDE
2. Select Board: **AI Thinker ESP32-CAM**
3. Upload `esp32_ai_camera.ino`
4. Open Serial Monitor (115200 baud)

Live stream:
```
http://<ESP32-IP>
```

To scan:
- Type `scan` in Serial Monitor
- Or use web route (if enabled)

---

## 🌿 Automatic Spraying Logic

If:
- Severity ≥ 2 (Moderate or Severe)
- Cooldown time passed (30 minutes)

Then:
- Relay activates for 5 seconds
- Pump sprays pesticide

---

## 📡 API Response Example

```json
{
  "confidence": 0.78,
  "infection_percentage": 47.14,
  "severity_level": 3,
  "status": "Severe"
}
```

---

## 🔒 Safety Features

- Spray cooldown timer (30 min)
- No leaf detection logic
- Strong green area validation

---

## 🏆 Features

- Real-time MJPEG live streaming
- AI-based disease detection
- Infection severity analysis
- Automated pesticide spraying
- Modular architecture

---

## 📌 Future Improvements

- Mobile app integration
- Cloud dashboard
- Database logging
- Multi-crop support
- Edge AI (on-device inference)

---

## 👨‍💻 Author

Sreenivasa Bhakthan  
Computer Science Engineering Student  
IoT + AI Enthusiast  

---

## 📄 License

This project is for academic and research purposes.