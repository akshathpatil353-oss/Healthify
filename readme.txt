# 🩺 Healthify – Personal Health Tracker (C Program)

**Healthify** is a simple **health monitoring system written in C**.  
It helps individuals log their daily health data, calculate useful metrics, and store results for long-term tracking.

---

## ✨ Features
- Collects daily health data:
  - Date, Name, Age  
  - Weight & Height (with automatic **BMI calculation**)  
  - Steps walked  
  - Sleep duration  
  - Blood Pressure (systolic/diastolic)  
  - Blood Sugar level  
  - Resting Heart Rate  
  - Water Intake  
- Calculates a **Health Score (out of 100)** based on BMI, BP, blood sugar, sleep, and heart rate.  
- Provides alerts for abnormal values (BMI, BP, blood sugar).  
- Saves all entries to `health_log.txt` in a **CSV-friendly format**.  

---

## 🚀 How to Run
1. Compile the program:
   ```bash
   gcc healthify.c -o healthify
