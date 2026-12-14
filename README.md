# 🦿 OsteoAlert – QNX-Powered AI-Based Early Osteoarthritis Risk Prediction System

**OsteoAlert** is an intelligent knee-motion monitoring system designed to identify movement patterns associated with Osteoarthritis (OA) at an early stage.

The system uses wearable motion sensors, a Raspberry Pi 4 running **QNX Neutrino RTOS**, and an on-device AI model to analyse knee movements and estimate OA-related risk.

The predicted risk score and movement analysis are displayed through a web dashboard, helping users and healthcare professionals understand changes in knee movement.

Our goal is to make preliminary knee-function assessment more accessible, affordable, and technology-driven.

---

## 🎯 Problem Statement

Osteoarthritis is a degenerative joint condition that commonly affects the knee. It can cause:

- Knee pain and stiffness.
- Reduced range of motion.
- Difficulty walking and performing daily activities.
- Changes in normal walking patterns.

Traditional assessment methods often require clinical visits, specialist evaluation, and medical imaging.

There is a need for an accessible system that can continuously analyse knee movement and provide useful information for preliminary risk assessment.

---

## 💡 Our Proposed Solution

OsteoAlert uses a wearable knee-monitoring system with three sensing components:

1. **Thigh IMU (MPU6050):** Measures thigh acceleration and angular velocity.
2. **Shank IMU (MPU6050):** Measures lower-leg movement.
3. **Rotary Encoder:** Measures knee joint rotation and angle.

These sensors provide movement data to a Raspberry Pi 4.

The Raspberry Pi runs QNX Neutrino RTOS, which manages real-time sensor acquisition and processing. An AI model running locally on the device analyses the extracted movement features and estimates OA-related risk.

The results are sent to a web dashboard for visualization.

---

## 🏗️ System Architecture

```text
       WEARABLE KNEE SENSING
    ┌──────────────────────────┐
    │  Thigh IMU (MPU6050)     │
    │  Shank IMU (MPU6050)     │
    │  Rotary Encoder          │
    └────────────┬─────────────┘
                 │
                 ▼
       ┌──────────────────────┐
       │   RASPBERRY PI 4     │
       │                      │
       │   QNX NEUTRINO RTOS  │
       └──────────┬───────────┘
                  │
                  ▼
       ┌──────────────────────┐
       │  REAL-TIME PROCESSING│
       │                      │
       │  Sensor Acquisition  │
       │  Data Synchronization│
       │  Signal Filtering    │
       │  Feature Extraction  │
       └──────────┬───────────┘
                  │
                  ▼
       ┌──────────────────────┐
       │    ON-DEVICE AI      │
       │                      │
       │  OA Risk Estimation  │
       └──────────┬───────────┘
                  │
                  ▼
       ┌──────────────────────┐
       │    WEB DASHBOARD     │
       │                      │
       │  Risk Score          │
       │  Movement Analytics  │
       │  Reports & History   │
       └──────────────────────┘
```

---

## ⚙️ Why QNX Neutrino RTOS?

QNX is an important part of OsteoAlert. It is not simply used to run the application; it provides the real-time operating-system foundation for sensor acquisition and processing.

We selected QNX Neutrino because of its real-time and microkernel-based architecture.

### Key QNX Features Used in Our Design

**1. Microkernel Architecture**

QNX uses a small microkernel that provides essential services such as scheduling, inter-process communication, and interrupt handling.

**2. Real-Time Scheduling**

Priority-based scheduling helps time-critical sensor acquisition tasks execute predictably.

**3. POSIX Support**

POSIX APIs provide standard programming interfaces for threads, timers, communication, and other system operations.

**4. Inter-Process Communication (IPC)**

QNX message passing allows separate services to exchange sensor and processing data.

**5. Process Isolation**

Separating sensor acquisition, AI processing, and web services helps contain software failures.

### Our Planned QNX Software Architecture

- Sensor Acquisition Service
- Signal Processing Service
- AI Inference Service
- Web Server Service

These services are designed to work together through QNX communication mechanisms.

---

## 🤖 AI-Based Osteoarthritis Risk Prediction

The AI model analyses movement features extracted from the wearable sensors.

### Input Features

- Knee Range of Motion (ROM).
- Angular velocity.
- Acceleration.
- Knee movement patterns.
- Gait-related movement characteristics.

### AI Processing Pipeline

```text
Sensor Data
     ↓
Data Preprocessing
     ↓
Feature Extraction
     ↓
AI Model Inference
     ↓
OA-Related Risk Estimation
     ↓
Web Dashboard
```

The model is intended to identify movement patterns associated with OA-related functional changes.

The output is a preliminary risk estimate, not a medical diagnosis.

---

## 🌐 Web Dashboard

The OsteoAlert web dashboard is designed to present the processed information in a simple and understandable format.

### Planned Dashboard Features

- OA-related risk score.
- Low, Medium, and High risk categories.
- Knee movement measurements.
- Range-of-motion visualization.
- Movement trend analysis.
- Patient assessment history.
- Report generation.

The dashboard helps users and healthcare professionals review movement information without having to interpret raw sensor signals.

---

## 🔬 Hardware Components

| Component | Purpose |
|---|---|
| Raspberry Pi 4 | Main processing platform |
| MPU6050 × 2 | Thigh and shank motion sensing |
| Rotary Encoder | Knee joint-angle measurement |
| Knee Support / Wearable Mount | Sensor positioning |
| Power Supply | Powers the embedded system |

---

## 🚀 Key Features

- Wearable knee-motion monitoring.
- Dual-IMU and rotary-encoder sensing.
- QNX Neutrino real-time processing architecture.
- POSIX-based software design.
- Local AI inference on Raspberry Pi 4.
- OA-related risk estimation.
- Web-based result visualization.
- Potential for offline operation.

---

## 🌍 Expected Impact

**For Patients**
- Improved awareness of knee movement changes.
- Accessible preliminary movement assessment.
- Support for timely medical consultation.

**For Healthcare Professionals**
- Quantitative movement information.
- Easy-to-review assessment reports.
- Additional information to support clinical evaluation.

**For Rural Healthcare**
- Portable assessment approach.
- Reduced dependence on continuous internet connectivity.
- Potential for wider access to preliminary knee-function monitoring.

---

## 🔭 Future Scope

- Improve AI prediction using larger and more diverse datasets.
- Conduct real-world testing with different age groups.
- Validate the model against clinical assessments.
- Improve wearable comfort and sensor calibration.
- Extend monitoring to other joints.
- Develop longitudinal patient movement analysis.

---

## ⚠️ Project Disclaimer

OsteoAlert is an AI-assisted preliminary knee-function and OA-related risk assessment project. It is not intended to replace medical diagnosis, X-ray, MRI, or professional clinical evaluation.

Its prediction performance must be established through appropriate experimental and clinical validation.

---

## 🛠️ Technology Stack

| Category | Technology |
|---|---|
| Embedded Hardware | Raspberry Pi 4 |
| Operating System | QNX Neutrino RTOS |
| Sensor Modules | MPU6050, Rotary Encoder |
| Operating System Concepts | POSIX, Microkernel, IPC, Real-Time Scheduling |
| AI | On-device Machine Learning |
| User Interface | Web Dashboard |

---

## 👨‍💻 Project Vision

Our vision is to combine **real-time embedded systems, QNX operating-system technology, wearable sensing, and artificial intelligence** to develop an accessible approach to preliminary osteoarthritis risk assessment.

**OsteoAlert – Turning Knee Movement into Meaningful Health Insights.**
