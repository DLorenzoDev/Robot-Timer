# Robot-Timer

**Automated timing system for line-following robot competitions.**

An embedded timing system developed for the Robotics Competition at the Escola de Enxeñaría Industrial (EEI), University of Vigo. The system detects robot crossings at the start/finish line and automatically measures and records lap times.

## Overview

Robot-Timer is an integrated hardware, firmware, and mechanical design project developed to automate timekeeping during line-following robot speed trials.

The system uses an infrared optical barrier to detect when a robot crosses the timing line. An ESP32 microcontroller processes the detection signals, manages the timing logic, and provides the interface for timekeeping operations.

The project covers the complete development process, from electronic circuit design and PCB development to embedded firmware and mechanical enclosure design.

## System Architecture

The system is built around three main components:

- **Electronics:** Custom-designed PCB integrating the ESP32, infrared detection circuitry, power management, and peripheral interfaces.
- **Firmware:** Embedded C/C++ application handling sensor acquisition, event detection, timing logic, and system control.
- **Mechanical design:** Custom 3D-printed enclosure and sensor mounting components.

## Repository Structure

```text
Robot-Timer/
├── 3d/           # Mechanical CAD files and 3D-printable models
├── final_files/  # Final manufacturing files and documentation
├── hardware/     # Altium Designer projects and PCB revisions
└── software/     # ESP32 firmware source code
```

| Directory | Contents |
|---|---|
| `3d/` | Editable CAD models, enclosures and sensor mounts. |
| `final_files/` | Verified manufacturing files, including Gerbers, final STL models, BOM and documentation. |
| `hardware/` | Altium Designer schematics, PCB layouts and hardware revisions. |
| `software/` | ESP32 firmware source code and project files. |

## Technical Specifications

| Component | Description |
|---|---|
| Microcontroller | ESP32 |
| Firmware | C/C++ |
| Development environment | Arduino IDE |
| Framework | Espressif ESP32 Arduino Core |
| Hardware design | Altium Designer |
| Detection system | Infrared optical barrier |
| Mechanical design | 3D-printed components |

## Getting Started

### 1. Hardware and Mechanical Fabrication

For manufacturing and assembly, use the verified files available in `final_files/`.

- **PCB manufacturing:** Use the provided Gerber files.
- **Component sourcing:** Refer to the Bill of Materials (BOM).
- **Mechanical fabrication:** Use the final STL files for 3D printing.

The editable source files are available in `hardware/` and `3d/`, respectively.

### 2. Firmware Deployment

**Clone the repository:**

```bash
git clone https://github.com/DLorenzoDev/Robot-Timer.git
cd Robot-Timer
```

**Configure the development environment:**

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Configure the ESP32 board support package using the [Espressif Arduino Core](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html).
3. Open the `.ino` project file located in `software/`.
4. Select the appropriate ESP32 board and COM port under **Tools**.
5. Install any additional library dependencies required by the project.

**Build and upload:**

Compile the firmware and upload it to the ESP32 using the Arduino IDE.

## License

Refer to the [`LICENSE`](LICENSE) file in this repository for licensing terms, usage permissions, and distribution conditions.
