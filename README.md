# 🌙 Real-Time Low-Light Video Enhancer (Mobile NDK)

### On-Device, Real-Time Video Enhancement for Low-Light Conditions

> A real-time **low-light video enhancement pipeline** designed for **on-device execution** using **Android NDK (C++)**, focusing on **performance, low latency, and mobile constraints**.  
> The project combines lightweight image enhancement, optional neural inference, and camera-aware preprocessing to enable practical deployment on mobile devices.

![Platform](https://img.shields.io/badge/Platform-Android%20NDK-green)
![Language](https://img.shields.io/badge/Language-C%2B%2B%20%7C%20Python-blue)
![Domain](https://img.shields.io/badge/Domain-Edge%20AI-informational)
![Focus](https://img.shields.io/badge/Focus-Real--Time%20Video-orange)
![Status](https://img.shields.io/badge/Status-Experimental-yellow)

---

## 🚀 Why This Project Matters

Low-light video enhancement is a **core problem in mobile vision**, affecting:
- Smartphone cameras
- AR/VR systems
- Mobile surveillance
- Robotics and edge devices

While deep learning models can improve low-light quality, **real-time mobile deployment** is challenging due to:
- Limited compute and memory
- Strict latency constraints
- Camera-native YUV formats
- Power efficiency requirements

This project explores a **practical, systems-oriented solution** optimized for **on-device, real-time performance**.

---



---

## ✨ Key Features

- 📱 **Android NDK–based C++ pipeline**
- ⚡ **Real-time frame-by-frame processing**
- 🌑 **Low-light enhancement using lightweight operators**
- 🧠 **Optional neural network inference (ONNX)**
- 🎥 **Temporal smoothing to reduce flicker**
- 📷 **Camera-aware YUV → RGB conversion**
- 🛠️ **Mobile-first design (no heavy dependencies)**

---

## 🛠 Tech Stack

| Component | Technology |
|---------|------------|
| Platform | Android NDK |
| Core Language | C++17 |
| ML Framework | PyTorch (training stub) |
| Deployment | ONNX Runtime (mobile-ready) |
| Image Processing | Native C++ |
| Camera Format | YUV420 (NV21) |
| Focus | Edge AI & Real-time systems |

---



---

## ⚙️ Core Design Choices (Interview Gold)

- **NDK-first design** to avoid Java overhead and ensure low latency
- **No heap allocations per frame** for real-time safety
- **Integer-heavy math** for mobile efficiency
- **Temporal smoothing** to stabilize video output
- **Optional neural inference**, not mandatory for baseline enhancement
- **Clear separation** between preprocessing, enhancement, and deployment

---

## 🧪 Neural Enhancement (Optional)

The project includes:
- A **lightweight CNN training stub** (`train_stub.py`)
- An **ONNX export pipeline** for mobile inference

This allows experimentation with learned enhancement models while keeping the **real-time C++ path intact**.

---

## ▶️ Usage Overview

### Native Enhancement
- Designed to be called from an Android camera pipeline
- Accepts RGB frames converted from YUV
- Outputs enhanced RGB frames in real time

### Neural Model Export (Optional)
```bash
cd python
python train_stub.py
python export_onnx.py
