# 2026_HWE_UEB_teil1
Hwe Übungen Teil 1 Projekt, Schuljahr 2026/27


# Autonomous Robot Hardware Development

## Project Overview

This project focuses on the design and development of a custom mobile robot platform. The work is carried out in a two-person engineering team and covers the complete hardware development process, from component selection and schematic design to PCB layout, assembly, testing, and system integration.

The project is based on the Hardware Development Part 1 course by Semiversus:

[Semiversus Project](https://www.semiversus.com/hwe/teil1_und_teil2/uebersicht.html)

## Objectives

The main objectives of the project are to:

- Design a complete embedded hardware system
- Develop a reliable schematic
- Create a compact and manufacturable PCB
- Integrate motor control and motion sensing
- Assemble and test the finished hardware
- Program and validate the embedded system
- Document the engineering process using Git and GitHub

## Team

- **Team Member 1:** [Name]
- **Team Member 2:** [Name]

## System Architecture

The robot is built around an **ATmega328P microcontroller**, which serves as the central control unit.

Two independent **Toshiba TB67H450AFNG H-bridge motor drivers** control the DC motors. This allows each motor to operate independently in both directions and enables speed control through PWM.

A **Bosch BMI323 inertial sensor** provides acceleration and motion data. Additional user interaction is provided through three push buttons.

Programming and debugging access is implemented through a **6-pin ISP interface**.

## Main Components

The base system includes:

- ATmega328P microcontroller
- Bosch BMI323 motion sensor
- 2 × Toshiba TB67H450AFNG motor drivers
- 2 × DC motors
- 3 × push buttons
- 6-pin ISP programming interface
- Voltage regulation and power distribution circuitry
- Passive components
- Custom PCB

## Development Process

The project follows a structured hardware development workflow:

1. Analyze system requirements
2. Select suitable electronic components
3. Study relevant datasheets
4. Create the schematic
5. Assign footprints
6. Perform an Electrical Rules Check
7. Design the PCB layout
8. Optimize routing and component placement
9. Perform a Design Rules Check
10. Prepare manufacturing files
11. Assemble the PCB
12. Test individual hardware sections
13. Program the microcontroller
14. Integrate the complete robot
15. Validate the final system

## Repository Structure

```text
/
├── README.md
├── schematic/
├── pcb/
├── datasheets/
├── documentation/
├── images/
├── software/
└── manufacturing/
```

The structure may be extended as the project develops.

## Tools and Technologies

### Hardware Development

- KiCad
- Schematic capture
- PCB layout
- Electrical Rules Check
- Design Rules Check

### Embedded Systems

- ATmega328P
- AVR architecture
- PWM motor control
- SPI and digital interfaces
- Embedded C/C++

### Collaboration

- Git
- GitHub
- Version control
- Technical documentation

## Engineering Focus

The project is intended to develop practical experience in:

- Embedded hardware design
- PCB development
- Motor control
- Sensor integration
- Datasheet analysis
- Power distribution
- Signal routing
- Hardware debugging
- System integration
- Technical documentation
- Collaborative engineering workflows

## Project Status

- [ ] Requirements defined
- [ ] Component selection completed
- [ ] Schematic completed
- [ ] ERC completed
- [ ] PCB layout completed
- [ ] DRC completed
- [ ] Manufacturing files generated
- [ ] PCB manufactured
- [ ] PCB assembled
- [ ] Hardware tested
- [ ] Firmware implemented
- [ ] Motors tested
- [ ] Sensor tested
- [ ] Complete system integrated
- [ ] Final validation completed

## Documentation Strategy

All major design decisions, revisions, test results, schematics, PCB versions, and software changes are documented within this repository.

Git is used to maintain a transparent development history and to allow both team members to collaborate efficiently. Significant changes should be committed with clear and descriptive commit messages.

This approach makes the complete engineering process traceable, from the first design decisions to the final working prototype.

## Future Extensions

Possible extensions of the platform include:

- Wireless communication
- Battery management
- Wheel speed measurement
- Motor current sensing
- Voltage monitoring
- Display integration
- Servo control
- Additional environmental or motion sensors
- Autonomous control algorithms

## Reference

Semiversus, Hardware Development Part 1:

https://www.semiversus.com/hwe/teil1/uebersicht.html