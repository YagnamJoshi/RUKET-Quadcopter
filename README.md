<div align="center">

# RUKET

### ESP32-Based Quadcopter & Experimental Flight Controller

An experimental quadcopter project exploring embedded flight control, sensor integration, wireless communication, robotics and real-time control systems.

![ESP32](https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Status](https://img.shields.io/badge/Status-Experimental-orange?style=for-the-badge)

<img src="docs/images/assembled-drone.webp" alt="RUKET assembled quadcopter" width="85%">

<em>The assembled RUKET quadcopter prototype.</em>

</div>

---

## Overview

RUKET is an experimental quadcopter development project focused on understanding the fundamental principles of drone flight control using an ESP32 microcontroller.

The project involved designing and assembling a physical quadcopter platform, experimenting with multiple sensors, developing custom flight-control firmware and integrating radio-control communication.

Rather than relying exclusively on a conventional flight controller, the initial approach explored the development of a custom ESP32-based control system.

RUKET documents the complete engineering journey, including hardware development, software experimentation, integration challenges, testing and changes in the original design approach.

---

## Project Objectives

- Develop an experimental ESP32-based flight controller.
- Explore inertial measurement and attitude estimation.
- Integrate radio-control input.
- Develop a real-time embedded control architecture.
- Experiment with altitude and heading estimation.
- Explore GPS and wireless telemetry.
- Assemble and test a complete quadcopter hardware platform.
- Understand practical flight stabilization challenges.

---

## Hardware Platform

| Component | Purpose |
|---|---|
| F450 Quadcopter Frame | Structural platform |
| ESP32 | Experimental flight-control processor |
| Brushless DC Motors | Propulsion |
| Electronic Speed Controllers | Motor control |
| MPU6050 | Accelerometer and gyroscope measurements |
| BMP280 | Atmospheric pressure and altitude estimation |
| GPS Module | Position information |
| Magnetometer | Heading estimation |
| LoRa Module | Wireless telemetry experimentation |
| FlySky FS-i6 | Radio-control transmitter |
| Compatible RC Receiver | Pilot control input |
| LiPo Battery | Portable power supply |

The components listed represent the hardware used or explored during the development process. Not every subsystem was validated together during flight testing.

---

## Hardware Development

<table>
  <tr>
    <td align="center" width="50%">
      <img src="docs/images/frame-assembly.webp" alt="F450 frame assembly" width="100%">
      <br>
      <b>Quadcopter Frame Assembly</b>
      <br>
      Integration of the F450 frame, propulsion system and electrical components.
    </td>
    <td align="center" width="50%">
      <img src="docs/images/flight-controller.webp" alt="Experimental ESP32 flight controller" width="100%">
      <br>
      <b>Custom Flight Controller</b>
      <br>
      ESP32-based prototyping board with onboard sensor and wireless communication modules.
    </td>
  </tr>
</table>

---

## System Architecture

```mermaid
flowchart TD
    A[RC Transmitter] --> B[RC Receiver]
    B --> C[ESP32 Flight Controller]

    D[MPU6050 IMU] --> C
    E[BMP280 Barometer] --> C
    F[Magnetometer] --> C
    G[GPS Module] --> C

    C --> H[State Estimation]
    H --> I[Flight Control Logic]
    I --> J[Motor Output Control]

    J --> K[Electronic Speed Controllers]
    K --> L[Brushless Motors]

    C <-->|Experimental Telemetry| M[LoRa Communication]
```

This architecture represents the intended experimental flight-control system.

---

## Technology Stack

| Layer | Technology |
|---|---|
| Microcontroller | ESP32 |
| Programming Language | C++ |
| Development Framework | Arduino |
| Motion Sensing | MPU6050 |
| Atmospheric Sensing | BMP280 |
| RC Communication | iBUS |
| Telemetry Experimentation | LoRa |
| Positioning | GPS |
| Control Approach | PID-based stabilization concepts |

---

## Custom Flight Controller

The firmware development explored the following components:

- IMU sensor acquisition.
- Accelerometer and gyroscope processing.
- Attitude estimation.
- Radio-control input processing.
- Real-time flight-control loop design.
- PID-based stabilization.
- Motor output management.
- Sensor calibration.
- Altitude and heading estimation.
- GPS and telemetry experimentation.

A control-loop frequency of approximately 250 Hz was explored during the custom flight-controller development.

The implementation focused on understanding the relationship between sensor measurements, real-time processing, control logic and physical motor response.

---

## Development Journey

### Phase 1 — Research and Planning

Research into quadcopter architecture, flight stabilization, electronic components and embedded control systems.

### Phase 2 — Hardware Assembly

Assembly of the F450 frame, motors, electronic speed controllers, power distribution components and onboard electronics.

### Phase 3 — Sensor Experimentation

Integration and testing of inertial measurement, atmospheric pressure, heading and positioning sensors.

### Phase 4 — Firmware Development

Development of custom ESP32 flight-control firmware covering sensor acquisition, radio input and experimental stabilization logic.

### Phase 5 — Integration and Testing

Combining the hardware and firmware into the physical drone platform and evaluating subsystem behavior.

### Phase 6 — Flight Testing and Iteration

Practical testing highlighted difficulties in obtaining reliable stabilization using the original custom flight-controller firmware.

For final testing, the project transitioned to an alternative ESP32 flight-control firmware setup.

---

## Practical Testing

<div align="center">

<img src="docs/images/outdoor-testing.webp" alt="RUKET outdoor propulsion and flight control testing" width="45%">

<p><em>Outdoor propulsion and flight-control testing of the RUKET prototype.</em></p>

</div>

The testing process provided practical insights into the differences between theoretical control-system design and real-world aerial robotics.

---

## Engineering Challenges

- Sensor measurement noise.
- IMU calibration.
- Mechanical vibration.
- Real-time control-loop timing.
- Attitude estimation accuracy.
- PID stabilization and tuning.
- Radio-control integration.
- Motor response consistency.
- Mechanical and electrical integration.
- Achieving reliable flight stability.

---

## Project Outcome

| Component | Outcome |
|---|---|
| Physical quadcopter construction | Completed |
| Experimental flight-controller firmware | Developed |
| Sensor integration | Explored and tested |
| Radio-control communication | Integrated experimentally |
| Integrated propulsion testing | Conducted |
| Custom firmware stable flight | Not reliably achieved |
| Alternative controller firmware | Used during final testing |

RUKET is an experimental engineering prototype rather than a production-ready flight controller.

The custom flight-controller implementation is retained as a record of the original research, development and experimentation.

---

## Skills and Learning Outcomes

- Embedded systems development.
- C++ programming.
- Robotics engineering.
- Real-time control systems.
- Electronics integration.
- Sensor calibration.
- Wireless communication.
- Hardware troubleshooting.
- System-level debugging.
- Iterative engineering and prototyping.

---

## Future Improvements

- Improve sensor filtering and attitude estimation.
- Improve flight-controller timing consistency.
- Investigate more reliable stabilization approaches.
- Develop repeatable subsystem testing procedures.
- Improve circuit documentation.
- Implement more comprehensive telemetry logging.
- Explore dedicated flight-controller hardware.
- Develop an improved next-generation quadcopter platform.

---

## Maintainer

### Yagnam Joshi

B.Tech Computer Science and Engineering  
Specialization in Artificial Intelligence and Data Science

[GitHub](https://github.com/YagnamJoshi) ·
[LinkedIn](https://www.linkedin.com/in/yagnam-joshi-476a67413/)

---

## Acknowledgements

- Espressif Systems and the ESP32 development ecosystem.
- Arduino open-source development community.
- Open-source embedded systems and flight-control communities.
- Third-party flight-control firmware used during final experimentation.

## Disclaimer

RUKET is an educational and experimental robotics project.

The custom flight-controller firmware has not been certified or validated for reliable flight operation. Third-party flight-control software remains subject to its original licence and attribution requirements.

---

<div align="center">

**RUKET — Exploring embedded flight control through practical engineering.**

</div>