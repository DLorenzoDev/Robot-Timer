Robot-Timer

Automated timing system for line-following robots, developed for the EEI Robotics Competition (School of Industrial Engineering).

Overview

Robot-Timer is an integrated hardware, firmware, and mechanical system designed to measure lap times during line-follower speed trials. It autonomously detects when a robot crosses the start/finish line and records the elapsed time with microcontroller-level precision.

Repository Structure

Robot-Timer/
├── 3d/           # Mechanical CAD source files and 3D-printable models (enclosures, sensor mounts)
├── final_files/  # Verified production-ready files (Gerbers, final STLs, BOM, documentation)
├── hardware/     # Altium Designer project files (schematics, PCB layouts, hardware revisions)
└── software/     # ESP32 firmware source code (Arduino IDE)


Technical Specifications

Microcontroller: ESP32

Firmware Environment: Arduino IDE (Espressif ESP32 core)

ECAD: Altium Designer

Detection Method: Optical barrier / IR sensors

Usage

Hardware and Mechanical Fabrication

Production: Use the verified files located in final_files/ for PCB manufacturing, component sourcing, and 3D printing.

Development: Refer to hardware/ for Altium source files and revision history, and 3d/ for editable mechanical models.

Firmware Deployment

Clone the repository:

git clone https://github.com/DLorenzoDev/Robot-Timer.git


Open the .ino project file inside software/ using the Arduino IDE.

Select the target ESP32 board and corresponding COM port under Tools.

Install any required third-party libraries if prompted, then compile and upload the firmware to the board.

License

Refer to the LICENSE file in the repository for usage and distribution terms.
