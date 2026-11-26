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

- Jonathan Hosp
- Leander Mathies

## System Architecture

The central control unit is an **ATmega328PB microcontroller** in a TQFP-32 package. Its identity was confirmed on 26 November 2026 by both the physical chip marking and the ISP device signature `0x1E9516`. The original KiCad design specifies an ATmega328P-A at U1. Firmware must target the actual ATmega328PB and respect the existing PCB connections.

Two independent **Toshiba TB67H450AFNG H-bridge motor drivers** control the DC motors. This allows each motor to operate independently in both directions and enables speed control through PWM.

A **Bosch BMI323 inertial sensor** provides acceleration and motion data. The BMI323 communicates with the microcontroller over I²C. Three front-facing push buttons serve as contact sensors for detecting obstacles.

Microcontroller programming is implemented through a **6-pin ISP interface**. Additional connectors provide UART, SPI/radio expansion, and an optional I²C OLED display. The logic supply is 3.3 V.

## Main Components

The base system includes:

- ATmega328PB microcontroller (installed; original design specified ATmega328P)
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

## Schematic and PCB

**The schematic is completed.** The current PCB design includes routing on both copper layers, GND copper zones, and component placement concentrated toward the semicircular front. SMD components are placed on both sides; connectors and buttons remain on top.

The three contact buttons follow the front contour. Six M3 mounting holes define the mechanical attachment points. Decoupling and bulk capacitors are located near the circuits they supply. The display connector is positioned centrally toward the rear.

[Open the schematic online](https://hwe-schaltplan-jh-lm-20261021.spicysugar3.chatgpt.site/)

The **SCHALTPLAN** QR code on the PCB links to this page.

### Installed MCU compatibility

The manufactured PCB was designed for the ATmega328P-A (U1). The installed ATmega328PB has four additional Port E functions. The following connections were checked against the U1 footprint in the versioned KiCad PCB on `main` and Microchip's AT15007 application note.

| U1 pad | Original ATmega328P function | Installed ATmega328PB function | PCB connection |
| --- | --- | --- | --- |
| 3 | GND | PE0 / ACO | GND |
| 4 | VCC | VCC | /3V3 |
| 5 | GND | GND | GND |
| 6 | VCC | PE1 | /3V3 |
| 19 | ADC6 | ADC6 / PE2 | Unconnected |
| 22 | ADC7 | ADC7 / PE3 | Unconnected |

**Firmware constraint:** Keep PE0 and PE1 configured as high-impedance inputs with internal pull-ups disabled. Do not enable peripheral functions that drive these pins, because PE0 is connected directly to GND and PE1 to the 3.3 V rail. The remaining supply connections at pads 4 and 5 are present in the PCB design. This is a design-file comparison, not a complete electrical validation of the assembled board.

[Microchip AT15007: pin functionality differences](https://onlinedocs.microchip.com/oxy/GUID-CBDC1838-0100-4F26-A45A-134958193C3B-en-US-4/GUID-6BC8A676-2600-40D5-8552-5A9F6B50C7DF.html)

The original schematic and PCB files are preserved to maintain an accurate record of the manufactured revision.

### Connectors

| Connector | Function | Pin assignment |
| --- | --- | --- |
| J1 | AVR ISP | 1 MISO · 2 3V3 · 3 SCK · 4 MOSI · 5 RST · 6 GND |
| J2 | Power input | 1 V+ · 2 GND |
| J3 | Left DC motor | OUT1 / OUT2 |
| J4 | Right DC motor | OUT1 / OUT2 |
| J5 | UART | 1 GND · 2 3V3 · 3 V+ · 4 RX · 5 TX |
| J6 | SPI / radio expansion | 1 3V3 · 2 GND · 3 MOSI · 4 MISO · 5 V+ · 6 CE · 7 CSN · 8 SCK |
| J7 | Optional I²C OLED | 1 GND · 2 3V3 · 3 SCL · 4 SDA |

UART RX and TX are named from the microcontroller's perspective. V+ denotes the input supply rail; it is separate from the regulated 3.3 V rail.

## Repository Structure

```text
/
├── README.md
├── HWE_Teil1_Hosp_Mathies_kicad/
│   ├── HWE_UEB_TEIL1_JH_LM.kicad_pro
│   ├── HWE_UEB_TEIL1_JH_LM.kicad_sch
│   ├── HWE_UEB_TEIL1_JH_LM.kicad_pcb
│   ├── footprints/
│   └── models/
└── Frame_3D/
    ├── frame.FCStd
    ├── frame.step
    └── frame.stl
```

Open `HWE_Teil1_Hosp_Mathies_kicad/HWE_UEB_TEIL1_JH_LM.kicad_pro` in **KiCad 10.0**. Custom symbols, footprint libraries, and component models are included in the project folder.

## Tools and Technologies

### Hardware Development

- KiCad 10.0
- Schematic capture
- PCB layout
- Electrical Rules Check
- Design Rules Check

### Embedded Systems

- ATmega328PB (installed)
- AVR architecture
- PWM motor control
- I²C, SPI, UART, and digital interfaces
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

Updated: **26 November 2026**. The custom PCB has been manufactured and populated, and the physical robot assembly is complete. Commissioning is in progress. Initial supply measurements, ISP device identification, fuse readout and the first firmware execution test have been completed. GPIO operation at PD1 has been demonstrated. Full peripheral functionality and final system validation remain unverified.

- [x] Requirements defined
- [x] Component selection completed
- [x] Schematic completed
- [x] ERC completed
- [x] PCB layout completed
- [x] DRC completed
- [x] Manufacturing files generated
- [x] PCB manufactured
- [x] PCB assembled
- [x] Physical robot assembly completed
- [x] BMI323 soldering rework completed
- [x] Commissioning started
- [x] Initial supply voltage and resistance checks completed
- [x] ISP communication verified (device signature read successfully)
- [x] Existing fuse configuration read successfully
- [x] First test firmware transferred and executed
- [x] Initial GPIO function test passed (PD1)
- [ ] Hardware tested
- [ ] Firmware implemented
- [ ] Motors tested
- [ ] Sensor tested
- [ ] Complete system integrated
- [ ] Final validation completed

### Assembly and Commissioning Log

**26 November 2026**

The robot has been fully assembled using the custom PCB. During assembly inspection, the Bosch BMI323 inertial sensor was found to be soldered at an angle. The component was reworked using a hot-air rework station. This was the only soldering defect identified by the team so far.

The electrical functionality of the reworked sensor has not yet been verified. Measurement results, any additional faults, and corrective actions will be documented as testing progresses.

#### Initial electrical measurements (26 November 2026)

| Measurement | Result | Assessment |
| --- | ---: | --- |
| VCC to GND resistance (reported) | 5.6 MΩ | No indication of a direct short circuit |
| Input supply voltage | 5.001 V | Nominal 5 V supply |
| LM317 output voltage | 3.306 V | 6 mV above nominal 3.3 V |
| Input current | 13 mA | Initial powered condition |

The input voltage and current were read from an Agilent E3631A bench power supply operating in constant-voltage mode. The regulator output was measured using a UNI-T UT139C digital multimeter. The initial supply checks support proceeding to the first ISP communication test. Regulation under motor load and full system functionality remain unverified.

#### ISP commissioning (26 November 2026)

| Parameter | Result |
| --- | --- |
| Programmer | myAVR mySmartUSB light |
| Programmer firmware | 1.20.1949, STK500 compatible |
| Voltage setting | 3.3 V mode (ProgTool displays 3 V) |
| Target supply | External lab supply; programmer supply during programming disabled |
| Software | Microchip Studio; AVRDUDESS 2.20 / AVRDUDE 8.1 |
| Protocol and port | `stk500v2`, `COM11`, 115200 baud |
| Detected device signature | `0x1E9516` |
| Installed MCU | ATmega328PB |
| ISP identification | Successful |

The initial ATmega328P selection did not match the installed controller. A close-up photograph of U1 subsequently confirmed the ATmega328PB package marking. After enabling the ATmega328PB entry in AVRDUDESS, the detection tool reported `Detected 1e9516 = ATmega328PB`. At the time of initial identification, flash writing had not yet been performed. A subsequent fuse-read attempt timed out and returned a zero signature because the external lab supply had been switched off. After restoring power, all three fuse bytes were read successfully without changing them.

| Fuse | Read value |
| --- | --- |
| Low | `0x62` |
| High | `0xD9` |
| Extended | `0xF7` |

The low fuse selects the internal calibrated 8 MHz RC oscillator with CKDIV8 enabled, giving a nominal 1 MHz CPU clock after reset. Use `F_CPU=1000000UL` for initial firmware unless the clock prescaler is explicitly changed. ISP remains enabled. No fuse writes have been performed during this commissioning step.

#### First firmware execution and GPIO test (26 November 2026)

The Microchip Studio project was changed to the ATmega328PB target. A minimal AVR C test program was built successfully and transferred to the installed controller using AVRDUDESS. The selected HEX file contained 268 bytes according to AVRDUDESS. The program uses the nominal 1 MHz CPU clock, initializes `DDRE` and `PORTE` to zero, and alternates PD1 between HIGH and LOW with a 2000 ms delay in each state. PE0 and PE1 remain inputs without internal pull-ups; no peripheral functions that drive these pins are enabled.

| Test parameter | Expected | Observed / assessment |
| --- | --- | --- |
| Test output | PD1 (J5 pin 5, TX), referenced to GND (J5 pin 1) | GPIO test output |
| LOW level | 0 V | 0 V (reported) |
| HIGH level | Approximately 3.3 V | 3.3 V (reported) |
| State duration | 2 s | Approximately 2 s (reported) |
| Period | 4 s nominal | Not measured precisely |
| Frequency | 0.25 Hz nominal | Not measured precisely |
| Measurement method | Digital multimeter or oscilloscope | Digital multimeter |
| Functional result | Alternating output levels | PASS |

The team confirmed the expected alternating voltage levels using a multimeter. No oscilloscope capture or precise timing measurement was made because laboratory time was limited. The observed GPIO behavior confirms execution of the first test firmware; a separate AVRDUDE flash verification log was not provided. This test does not establish full hardware or firmware validation.

Next: test the contact buttons, BMI323 communication, motor drivers and optional peripherals individually while observing the Port E restrictions. The oscilloscope may be used to characterize signal timing if required.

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

https://www.semiversus.com/hwe/teil1_und_teil2/uebersicht.html