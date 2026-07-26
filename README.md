# AI System Monitor

A real-time Windows system monitoring application that tracks CPU, RAM, and Disk usage while performing AI-powered resource prediction and anomaly detection.

The project consists of a **C-based monitoring engine** and a **modern web dashboard** that visualizes live system statistics.

---

## Features

- Live CPU, RAM, and Disk monitoring
- Real-time web dashboard using Chart.js
- AI-based RAM exhaustion prediction using Linear Regression
- Resource spike (anomaly) detection
- Automatically identifies the highest memory-consuming process
- Continuous CSV logging
- Modern dark-themed analytics dashboard
- Color-coded health indicators
- Live updates every second

---

## Dashboard

The dashboard displays:

- CPU Utilization
- RAM Usage
- Disk Usage
- Live Resource Graph
- AI Prediction Status
- Security Alert Banner
- Top Memory Hog Process

---

## AI Features

### RAM Exhaustion Prediction

The application stores historical RAM usage and applies **Linear Regression** to estimate:

- Current memory trend
- Estimated time until RAM reaches 100%

This provides an early warning before the system runs out of memory.

### Anomaly Detection

The monitor detects sudden RAM spikes using a simple heuristic.

If a large increase in RAM usage is detected:

- An alert is triggered
- The highest memory-consuming process is identified using PowerShell
- The dashboard displays the suspected process

---

## Project Structure

```
AI-System-Monitor/
│
├── main2.c              # Windows monitoring engine
├── index.html           # Web dashboard
├── system_log.csv       # Generated runtime log
└── README.md
```

---

## Technologies Used

### Backend

- C
- Windows API
- PowerShell
- File I/O

### Frontend

- HTML5
- CSS3
- JavaScript
- Chart.js

---

## How It Works

1. The C program collects:
   - CPU usage
   - RAM usage
   - Disk usage

2. Data is written every second into:

```
system_log.csv
```

3. The web dashboard reads the CSV file.

4. JavaScript updates:

- Statistics cards
- Resource graph
- AI prediction
- Anomaly alerts

5. The process repeats every second.

---

## CSV Format

```
Time_Seconds,
CPU_Usage_Percent,
RAM_Usage_Percent,
Disk_Usage_Percent,
Anomaly_Flag,
Top_Process
```

---

## Running the Project

### 1. Compile the C Program

Using GCC (MinGW):

```bash
gcc main2.c -o monitor.exe
```

Run:

```bash
monitor.exe
```

### 2. Start a Local Web Server

Using Python:

```bash
python -m http.server
```

Open:

```
http://localhost:8000
```

The dashboard automatically refreshes every second.

---

## Future Improvements

- Machine learning-based anomaly detection
- GPU monitoring
- Email/Desktop alerts
- Historical analytics
- SQLite database support
- Multi-drive monitoring
- Network bandwidth tracking
- Cross-platform support (Linux/macOS)

---

## Authors

Developed as a System Monitoring and Predictive Analytics project demonstrating:

- Operating Systems
- Windows API
- Data Visualization
- Basic Machine Learning
- Performance Monitoring

---

## License

This project is licensed under the MIT License.
