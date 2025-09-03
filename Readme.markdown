# Force Platform Prototype: A Low-Cost Solution for Postural Stability Analysis

## 1. Design of the Force Platform

The force platform prototype is engineered to capture and analyze vertical ground reaction forces during human interaction with a flat surface, with the primary objective of deriving the **Center of Pressure (CoP)** for postural stability assessments. The platform is constructed on a **50 cm × 50 cm** square plywood board (Ecorec MR 303), providing a stable and durable base for mounting electronic components. This dimension ensures a practical contact area for one or both feet during static and dynamic balance tasks, balancing functionality with portability for diverse biomechanical and clinical applications. The design also enables the measurement of subtle weight shifts, which can be analyzed as random walk patterns to provide insights into the dynamics of human balance and postural control mechanisms.

The physical layout of the platform features four load cells strategically positioned at each corner of the plywood board, ensuring a symmetric configuration for balanced force distribution measurement. These load cells are mounted directly onto the board, with their placement optimized to maximize sensitivity to vertical forces while minimizing interference from lateral movements.

At the center of the platform, an Arduino Uno microcontroller is mounted, serving as the central hub for data acquisition and processing. The microcontroller is connected to the load cells via four HX711 amplifier modules, which are also affixed to the board. These modules are positioned close to their respective load cells to minimize signal noise and ensure accurate analog-to-digital conversion.

The design emphasizes real-time responsiveness and precision, positioning the platform as an affordable alternative to commercial force plates. By focusing on vertical force measurement and employing a symmetric load cell configuration, the platform achieves high accuracy in CoP derivation—crucial for advancing research and practical applications in biomechanics, rehabilitation, and sports science.

## 2. Hardware

The hardware architecture of the force platform prototype is optimized for reliable, high-precision force measurement and data acquisition, utilizing cost-effective and accessible components to ensure scalability and ease of replication.

### 2.1 Plywood Board

The platform’s structural base is a **50 cm × 50 cm** plywood board (Ecorec MR 303), providing a stable and durable foundation for mounting electronic components. This material was chosen for its robustness and suitability for prototyping a pressure-sensitive surface. Additionally, the plywood exhibits good compliance, allowing slight flexibility under load, which enhances the platform’s ability to absorb and distribute forces evenly across the load cells, thereby improving measurement accuracy and reducing mechanical stress on the sensors.

### 2.2 Load Cell Placement and Specifications

The platform integrates **four 50kg half-bridge resistive strain gauge load cells**, positioned at each corner of the plywood board. These load cells, with a capacity of **50 kg (110 lbs)** per unit, detect force through strain gauges mounted on a metal alloy body. Deformation under applied force alters the resistance of the strain gauges, producing a small voltage signal proportional to the load. The symmetric corner placement ensures balanced and precise detection of force distribution, critical for accurate CoP calculation.

Each load cell operates as a half-bridge resistive strain gauge, requiring completion with another sensor or resistors to form a full **Wheatstone bridge** configuration. The Wheatstone bridge is a fundamental circuit used to measure small changes in resistance with high precision. In this setup, the strain gauges within each load cell form two arms of the bridge, while the other two arms are completed by fixed resistors. When a force is applied, the strain gauges deform, changing their resistance and creating an imbalance in the bridge. This imbalance generates a differential voltage output proportional to the applied force. The Wheatstone bridge configuration enhances sensitivity and accuracy by amplifying the small resistance changes.

### 2.3 Electronic Components

- **HX711 Amplifiers (x4)**: Each load cell is interfaced with an **HX711 24-bit analog-to-digital converter (ADC)** module, which amplifies and digitizes the small voltage signals from the load cells. Key features include low noise for accurate measurements, minimal external components for easy setup, and cost-effectiveness, making it ideal for DIY and research applications. The HX711 modules connect to the load cells via three wires: **Red (E+, Excitation)**, **Black (E-, Ground)**, and **White (A-, Signal Output)**, and interface with the microcontroller using Data (DT) and Clock (SCK) pins (DOUT: pins 2, 4, 6, 8; SCK: pins 3, 5, 7, 9).
- **Arduino Uno Microcontroller**: A programmable **Arduino Uno** serves as the central processing unit, managing data acquisition from the HX711 modules and transmitting data to a PC via a serial connection. Compatible with 5V USB power (estimated current draw: 100-200 mA), the Arduino interfaces seamlessly with the HX711 modules using standard libraries (e.g., HX711.h), ensuring synchronized and high-resolution data sampling.

This hardware configuration supports high temporal resolution and accuracy, enabling real-time CoP computation and analysis for applications such as balance assessment, and health monitoring.

## 3. Software

The software architecture of the force platform prototype ensures real-time data acquisition, processing, and visualization for accurate postural stability analysis. It consists of two main components: the Arduino firmware (`ArduinoCode.ino`) and the Python application (`final_code.py`).

### 3.1. Algorithms Used

The core algorithm calculates the **Center of Pressure (CoP)** in real-time using force readings from the four load cells, labeled ( F_1 ), ( F_2 ), ( F_3 ), and ( F_4 ), positioned at the corners of the platform:

![COP](cop.png)



\[ \\text{CoP}\_x = \\frac{(F_2 + F_3) - (F_1 + F_4)}{F_1 + F_2 + F_3 + F_4} \\times \\frac{L}{2} \]

\[ \\text{CoP}\_y = \\frac{(F_1 + F_2) - (F_3 + F_4)}{F_1 + F_2 + F_3 + F_4} \\times \\frac{W}{2} \]

Where ( F_1 ) to ( F_4 ) are the force readings, and ( L ) and ( W ) are the platform's length and width, respectively.

#### Derivation of the CoP Formula

The CoP formula is derived from the principle of moment balance. The platform is a square with load cells at each corner, and the CoP represents the point where the total vertical force can be considered to act. For the x-axis, the forces on the right side (( F_2 + F_3 )) are compared to those on the left (( F_1 + F_4 )). The difference, normalized by the total force (( F_1 + F_2 + F_3 + F_4 )), gives the fractional position of the CoP along the x-axis. Multiplying by ( \\frac{L}{2} ) converts this fraction into a physical distance from the center, ranging from ( -\\frac{L}{2} ) to ( \\frac{L}{2} ). The y-axis calculation follows a similar logic, comparing the front (( F_1 + F_2 )) and rear (( F_3 + F_4 )) forces, scaled by ( \\frac{W}{2} ).

### 3.2. Calibration

Calibration ensures measurement accuracy by establishing baseline **tare values** for each load cell at rest, which are subtracted from subsequent readings to isolate dynamic forces. The process is embedded in the Arduino firmware:

- **Tare Calculation**: During setup, the firmware averages 100 readings per load cell to compute `tare_offsets[i]`, minimizing environmental noise and sensor drift.
- **Force Conversion**: In the main loop, raw readings are adjusted and scaled:

```cpp
raw_readings[i] = readSensor(DOUT_PINS[i], SCK_PINS[i]) - tare_offsets[i];
if (i == 0) {
  values[i] = (20000/(1.58*1000000)) * raw_readings[i];
} else if (i == 1) {
  values[i] = (20000/(1.68*1000000)) * raw_readings[i];
} else if (i == 2) {
  values[i] = (20000/(1.74*1000000)) * raw_readings[i];
} else if (i == 3) {
  values[i] = (20000/(1.73*1000000)) * raw_readings[i];
} else {
  values[i] = raw_readings[i];
}
```

- **Explanation**: `raw_readings[i]` is the tare-adjusted reading from the HX711 module. Each load cell’s raw reading is scaled to force units using a unique coefficient (e.g., `20000/(1.58*1000000)` for load cell 0). These coefficients were determined experimentally by applying known weights (e.g., 20 kg, equivalent to 20000 units) and dividing by the corresponding raw reading range (e.g., 1.58 million units for load cell 0), ensuring accurate force conversion tailored to each sensor’s sensitivity.
- 

### 3.3. Visualization

The graphical user interface (GUI), built with PyQt and `pyqtgraph`, provides real-time feedback:

- **Live Bar Graph**: Displays individual force readings from each load cell for immediate assessment of force distribution.
- **Real-Time CoP Trajectory Plot (Stabilogram)**: Visualizes CoP movement within a **–0.25 m to +0.25 m** range in both X and Y directions, offering insights into postural control.

### 3.4. Code Overview

#### Arduino Firmware (`FinalFinalArduinoCode.ino`)

The Arduino firmware runs on the Arduino Uno microcontroller and acquires raw data from the four HX711 modules. Key components include:

- **Pin Definitions**:

  - `const int DOUT_PINS[4] = {2, 4, 6, 8};` and `const int SCK_PINS[4] = {3, 5, 7, 9};` define the data (DOUT) and clock (SCK) pins for the four HX711 modules, corresponding to each load cell.

- **Global Variables**:

  - Arrays such as `long tare_offsets[4];`, `long values[4];`, `long sums[4];`, `long calibration_map_mins[4];`, `long calibration_map_maxes[4];`, and `long raw_readings[4];` store tare offsets, scaled force values, temporary sums for taring, calibration ranges, and raw readings for each load cell.

- **readSensor Function**:

  - **Code**:

```cpp
long readSensor(int dout, int sck) {
  while (digitalRead(dout) == HIGH) {}
  long count = 0;
  long coefficient = 16777216;
  for (int i = 0; i < 24; i++) {
    digitalWrite(sck, HIGH);
    delayMicroseconds(1);
    digitalWrite(sck, LOW);
    delayMicroseconds(1);
    if (digitalRead(dout) == HIGH) {
      if (i == 0) {
        count -= coefficient;
      } else {
        count += coefficient;
      }
    }
    coefficient /= 2;
  }
  digitalWrite(sck, HIGH);
  delayMicroseconds(1);
  digitalWrite(sck, LOW);
  delayMicroseconds(1);
  return count;
}
```

- **Explanation**:

  - Reads a 24-bit value from an HX711 module by clocking out each bit, adjusting for the sign bit, and returning the raw load cell reading for further processing.

- **Setup Function**:

  - **Code**:

```cpp
void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) {
    pinMode(DOUT_PINS[i], INPUT);
    pinMode(SCK_PINS[i], OUTPUT);
  }
  delay(2000);
  Serial.println("Taring...");
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 100; j++) {
      sums[i] += readSensor(DOUT_PINS[i], SCK_PINS[i]);
      delay(10);
    }
    tare_offsets[i] = sums[i] / 100;
  }
  Serial.println("Taring Complete");
}
```

- **Explanation**:

  - Initializes serial communication, configures the HX711 pins, and performs taring by averaging 100 readings per load cell to establish baseline offsets, ensuring accurate force measurements.

- **Loop Function**:

  - **Code**:

```cpp
void loop() {
  unsigned long timestamp = micros();
  for (int i = 0; i < 4; i++) {
    raw_readings[i] = readSensor(DOUT_PINS[i], SCK_PINS[i]) - tare_offsets[i];
    if (i == 0) {
      values[i] = (20000/(1.58*1000000)) * raw_readings[i];
    } else if (i == 1) {
      values[i] = (20000/(1.68*1000000)) * raw_readings[i];
    } else if (i == 2) {
      values[i] = (20000/(1.74 * 1000000)) * raw_readings[i];
    } else if (i == 3) {
      values[i] = (20000/(1.73 * 1000000)) * raw_readings[i];
    } else {
      values[i] = raw_readings[i];
    }
  }
  Serial.print(timestamp);
  Serial.print(',');
  Serial.print(values[0]);
  Serial.print(',');
  Serial.print(values[1]);
  Serial.print(',');
  Serial.print(values[2]);
  Serial.print(',');
  Serial.println(-values[3]);
}
```

- **Explanation**:
  - Continuously reads raw data from each load cell, subtracts tare offsets, scales the readings to force values using calibration coefficients, and sends the timestamped force data to the PC via serial communication.

#### Python Application (`final_code.py`)

The Python script processes the serial data from the Arduino to compute and visualize the CoP. Key components include:

- **Imports and Configuration**:

  - Imports necessary libraries: `serial`, `pyqtgraph`, `PyQt5`, `numpy`, and `threading`.
  - Defines constants: `SERIAL_PORT = 'COM8'`, `BAUD_RATE = 115200`, `PLATFORM_WIDTH = 0.9`, `PLATFORM_LENGTH = 1.2`, and `TRACER_BUFFER_SIZE = 100` for serial communication, platform dimensions, and trajectory buffer size.

- **Global Variables**:

  - `data_lock` ensures thread safety during data updates.
  - `cop_x` and `cop_y` store the current CoP coordinates.
  - `trace_buffer` holds the CoP trajectory for visualization, limited to 100 points.

- **compute_center_of_pressure Function**:

  - **Code**:

```python
def compute_center_of_pressure(fl, fr, rl, rr):
    total = fl + fr + rl + rr
    if abs(total) < 1000:
        return 0, 0
    x = ((fr + rr) - (fl + rl)) * (PLATFORM_WIDTH / 2) / total
    y = ((fl + fr) - (rl + rr)) * (PLATFORM_LENGTH / 2) / total
    return x, y
```

- **Explanation**:

  - Calculates the CoP coordinates by applying the moment balance formula to the force readings, returning (0,0) if the total force is below a threshold to indicate no significant load.

    To reduce noise when the platform is unloaded, the Python code sets the CoP to (0,0) if the total force (F₁+F₂+F₃+F₄) is below 1000 units (\~1 kg). When a load (e.g., a person or object) is present, the total force exceeds this threshold, and the system captures the natural noise and variability in the load cell readings, which is essential for accurate CoP computation and reflects the dynamic nature of the applied force.

- **read_serial Function**:

  - **Code**:

```python
def read_serial():
    global cop_x, cop_y, trace_buffer
    try:
        ser = serial.Serial(SERIAL_PORT, BAUD_RATE)
        print(f"Connected to {SERIAL_PORT} at {BAUD_RATE} baud.")
    except Exception as e:
        print(f"Failed to connect to {SERIAL_PORT}: {e}")
        return
    with open(f"Debug.csv", "a") as f:
        f.write("x,y\n")
        while True:
            try:
                line = ser.readline().decode().strip()
                parts = list(map(float, line.split(',')))
                if len(parts) != 5:
                    continue
                _, fl, rl, rr, fr = parts
                x, y = compute_center_of_pressure(fl, fr, rl, rr)
                print(f"FL: {fl:.1f}, FR: {fr:.1f}, RL: {rl:.1f}, RR: {rr:.1f} => CoP: ({x:.3f}, {y:.3f})")
                f.write(f"{x},{y}\n")
                f.flush()
                with data_lock:
                    cop_x, cop_y = x, y
                    trace_buffer.append((x, y))
                    if len(trace_buffer) > TRACER_BUFFER_SIZE:
                        trace_buffer.pop(0)
            except Exception as e:
                print(f"Serial Read Error: {e}")
                continue
```

- **Explanation**:

  - Runs in a separate thread to read serial data from the Arduino, parse force values, compute CoP coordinates, log them to a CSV file, and update global variables for visualization.

- **GUI Setup**:

  - Initializes a PyQtGraph window with a plot (`plot = win.addPlot()`).
  - Sets axis ranges to match the platform dimensions.
  - Creates a red dot (`dot`) for the current CoP position and a green tracer (`tracer`) for the CoP trajectory.

- **Update Function**:

  - **Code**:

```python
def update():
    with data_lock:
        dot.setData([cop_x], [cop_y])
        if trace_buffer:
            x_vals, y_vals = zip(*trace_buffer)
            tracer.setData(x_vals, y_vals)
```

- **Explanation**:
  - Updates the stabilogram by refreshing the red dot with the current CoP position and the green tracer with the CoP trajectory, ensuring thread-safe access to shared data.

These software components provide a robust, real-time system for postural stability analysis, enabling both immediate visualization and long-term data storage for research purposes.

## 4. Output

### 4.1 Stabilogram

The stabilogram, a real-time 2D plot of the CoP trajectory, illustrates body sway and balance dynamics over time. By treating the CoP movements as a random walk pattern, the stabilogram captures subtle weight shifts, which can be analyzed to understand postural control mechanisms. Additionally, variance in the CoP readings over time can be computed using a sliding window approach, where low variance indicates periods of stillness and peaks correspond to subtle movements or adjustments in posture. This output is vital for:

- **Clinical Balance Assessments**: Detecting postural instability or asymmetry through variance and trajectory analysis.
- **Sports Science**: Evaluating balance strategies in athletes by identifying movement patterns.
- **Biomechanics Research**: Investigating the effects of perturbations or interventions on stability using random walk characteristics.

The stabilogram’s immediate visual feedback, combined with variance analysis, supports diagnostic and training applications.

### 4.2 Tracklets

Each session produces **tracklets**—short CoP data segments capturing micro-movements over brief time windows. These enable detailed analysis of:

- **Sway Area**: The spatial extent of CoP movement.
- **Path Length**: The total distance traveled by the CoP.
- **Velocity of CoP**: The speed of postural adjustments.
- **Symmetry**: The balance of force distribution across the platform.

Tracklets support advanced applications, including:

- **Machine Learning**: Training models for balance disorder classification or fall risk prediction.
- **Medical Diagnostics**: Quantifying impairments in conditions like Parkinson’s disease.
- **Rehabilitation**: Monitoring progress in balance training programs.

### 4.3 Potential Study Extensions

The platform’s design and outputs enable a range of extended studies to further explore human balance:

- **Comparative Stability Analysis**: Assess differences in postural stability between groups such as young versus elderly individuals, or athletes versus non-athletes, to understand how age and training affect balance.
- **Varied Test Conditions**: Investigate the impact of sensory inputs on postural control by testing conditions like eyes open versus closed, or standing on various surfaces (e.g., firm versus compliant), to evaluate sensory contributions to balance.
- **Tandem Stance Analysis**: Analyze balance in challenging postures, such as tandem stance (one foot directly in front of the other), to study stability under constrained conditions.

These outputs underscore the platform’s versatility and value for research and healthcare advancements.

---

The force platform prototype offers a scalable, low-cost solution for postural stability analysis, leveraging accessible components like the RESSI load cells, HX711 amplifiers, and Arduino Uno. Its robust design, with a carefully engineered layout on a durable plywood base, and versatile outputs position it as a valuable tool for advancing clinical diagnostics, rehabilitation, sports science, and biomechanics research, with significant potential to impact diverse fields through cost-effective innovation.