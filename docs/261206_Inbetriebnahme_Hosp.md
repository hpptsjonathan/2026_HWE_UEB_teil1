# Inbetriebnahme / Assembly and Commissioning Log

**HTL Rankweil · 4AHEL · Jonathan Hosp & Leander Mathies**  
**Abgabestand: 06.12.2026 · Letzte Laborergebnisse: 03.12.2026**

[Zurück zur Abgabeübersicht](../README.md)

Die ursprünglichen, englischsprachigen Laborprotokolle sind hier chronologisch erhalten. Die Dokumentation wurde am 06.12.2026 redaktionell aktualisiert; es wurden keine neuen Laborprüfungen durchgeführt.

**26 November 2026**

The robot has been fully assembled using the custom PCB. During assembly inspection, the Bosch BMI323 inertial sensor was found to be soldered at an angle. The component was reworked using a hot-air rework station. At that date, this was the only soldering defect identified by the team. A further suspected connection defect was investigated on 3 December 2026 (see below).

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

#### Contact button commissioning and rework (3 December 2026)

The three normally open contact switches connect their respective MCU inputs to GND when pressed. The button test uses the internal pull-ups on PC0, PC1 and PC2; an unpressed switch reads HIGH and a pressed switch reads LOW. A preliminary GPIO test was intended to set PD1 HIGH whenever any button was pressed. J5 pin 5 was used as the test output, referenced to J5 pin 1 (GND). The motors remained disconnected during the peripheral commissioning procedure.

| Switch | MCU input | U1 physical pin | Expected unpressed | Expected pressed |
| --- | --- | ---: | ---: | ---: |
| SW1 (left) | PC0 | 23 | Approximately 3.3 V | Approximately 0 V |
| SW2 (centre) | PC1 | 24 | Approximately 3.3 V | Approximately 0 V |
| SW3 (right) | PC2 | 25 | Approximately 3.3 V | Approximately 0 V |

Initial switch continuity checks with the board unpowered were successful. During the powered test, an incorrect multimeter ground connection initially prevented meaningful measurements. After correcting the reference connection, the centre and right buttons produced the expected response; the left button did not.

| Diagnostic measurement | Reported result |
| --- | --- |
| SW1 signal to U1 pin 23, measured directly on the metal lead | Continuity detected |
| SW2/SW3 signal to GND, unpressed, board unpowered | 3.7 MΩ and 4.5 MΩ (individual assignment not recorded) |
| SW1 signal to GND, unpressed, board unpowered | O.L. (over-range/open indication) |
| Switches pressed, board unpowered | Approximately 0 Ω |
| U1 pins 23, 24 and 25, unpressed, during a powered measurement | 3.3 V on all three |
| SW1 signal voltage before rework | Intermittently 3.3 V; subsequently absent again |
| U1 pin 23 after soldering rework, unpressed | 2.9 V (reported) |

The continuity and resistance checks did not indicate a permanently shorted switch. The intermittent voltage at SW1, including temporary recovery while probing U1, suggested an unreliable connection. The team reworked the ATmega soldering. SW1 subsequently produced the expected functional response. The exact physical defect was not independently confirmed by microscopy, and the precise location and extent of the rework were not recorded.

**Result:** All three buttons responded after rework. The reported 2.9 V on PC0 is sufficient for the observed HIGH-state recognition, but differs from the nominal 3.3 V. Cleaning/inspection, repeat voltage measurements and confirmation of long-term contact reliability remain open.

#### Programming file selection and verification (3 December 2026)

ISP detection again identified the installed ATmega328PB (signature `0x1E9516`). AVRDUDESS was configured for `stk500v2`, `COM11`, 115200 baud and the ATmega328PB target. The target uses the external lab supply; programmer power, fuse writes and lock-bit writes are disabled.

An initial programming screenshot showed a HEX file from the separate Touchpad project (`261125_inbetriebnahme_tpd_Hosp.hex`, 884 bytes). AVRDUDE successfully verified those bytes, but flash verification alone does not establish that the intended firmware was selected. Consequently, the preliminary GPIO button test cannot be independently attributed to a verified HWE build from that log. The subsequent USART0 test used the correct HWE project file and independently confirmed the button functionality.

| Parameter | Verified HWE UART build |
| --- | --- |
| HEX file | `261126_inbetriebnahme_hosp.hex` |
| File location | HWE project under `HWE_UEB/Project_Teil1` |
| Flash payload | 428 bytes |
| AVRDUDE write | 100%, 0.50 s |
| AVRDUDE readback | 100%, 0.31 s |
| Verification | `428 bytes of flash verified` |
| Programming result | PASS |

No fuse or lock-bit writes were selected in the programming screenshot. The earlier fuse settings remain the documented configuration; they were not read again in this session.

#### USART0 transmission test (3 December 2026)

The HWE test firmware was updated in the existing Microchip Studio project to transmit the three button states through the hardware USART0. The nominal CPU clock is 1 MHz. The firmware configures `DDRE = 0x00` and `PORTE = 0x00`, uses internal pull-ups on PC0–PC2, and enables USART0 transmission only. No peripheral function driving PE0 or PE1 is enabled.

| Parameter | Configuration |
| --- | --- |
| MCU / interface | ATmega328PB / USART0 |
| CPU clock | 1 MHz nominal |
| Baud rate | 9600 baud nominal |
| Double speed | U2X0 = 1 |
| Baud rate register | UBRR0 = 12 |
| Frame format | 8 data bits, no parity, 1 stop bit (8N1) |
| TX | PD1, J5 pin 5 |
| RX | Not enabled / not tested |
| Message interval | Approximately 500 ms (programmed delay, not independently measured) |
| Message termination | CR + LF |
| Measurement equipment | Analog Discovery, Digilent WaveForms |
| Measurement wiring | J5 pin 1 to GND; J5 pin 5 to DIO 0 |

The initial WaveForms Protocol Analyzer output contained incorrect characters. A first Logic Analyzer capture at 1 ms/div showed partial decoding, including a framing error and a decoded LF. The cause of the initial decoding problem was not conclusively established. The acquisition was then configured with a falling-edge trigger on DIO 0, normal trigger mode, manual UART decoding at 9600 baud and a 5 ms/div time base.

The successful capture showed the complete idle-state message `L=0 M=0 R=0` followed by CR and LF, without a visible framing error. The screenshot showed 4096 samples at 80 kHz. The team subsequently confirmed correct decoded output when each button was pressed individually.

| Button state | Expected decoded message | Result |
| --- | --- | --- |
| None pressed | `L=0 M=0 R=0` | PASS (Logic Analyzer screenshot) |
| Left pressed | `L=1 M=0 R=0` | PASS (team confirmation) |
| Centre pressed | `L=0 M=1 R=0` | PASS (team confirmation) |
| Right pressed | `L=0 M=0 R=1` | PASS (team confirmation) |

**Result:** USART0 TX and all three button inputs passed the functional test. The test confirms successful serial transmission and decoding at the configured nominal baud rate; exact baud-rate error, signal integrity margins and UART RX have not been independently measured. The test firmware was subsequently uploaded to the repository on 3 December 2026 (commit `2ba05af`). The [C source](../261126_inbetriebnahme_hosp/261126_inbetriebnahme_hosp/main.c) and [HEX file](../261126_inbetriebnahme_hosp/261126_inbetriebnahme_hosp/Debug/261126_inbetriebnahme_hosp.hex) are available. On 6 December, the versioned project configuration and source were reviewed: the compiler target is ATmega328PB, the code keeps PE0 and PE1 as inputs without pull-ups, and the Intel HEX data records contain a total of 428 bytes, consistent with the earlier flash verification log. This is a repository inspection, not a new hardware test. The Logic Analyzer capture has not been uploaded. The subsequent Protocol Analyzer screenshot is included below.

#### Protocol Analyzer confirmation (3 December 2026)

The UART TX result was additionally confirmed using the **Send & Receive** tab of the WaveForms Protocol Analyzer. Unlike the initial unsuccessful Protocol Analyzer attempt, this configuration displayed the expected button-state messages continuously.

| WaveForms setting | Value |
| --- | --- |
| Instrument | Analog Discovery 2 |
| WaveForms version | 3.24.4 |
| Mode | Send & Receive |
| TX | None |
| RX | DIO 0 |
| RX format | Text |
| Polarity | Standard |
| Baud rate | 9.6 kbaud |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |
| Ending | Line Feed |

The screenshot shows the idle message `L=0 M=0 R=0` and the individual left, centre and right button events. The visible `\r` is the carriage-return character displayed in text form with Line Feed selected as the message ending. No incorrect characters are visible in this capture.

![WaveForms Protocol Analyzer: successful UART TX and three contact button states](images/261203_UART_Protocol_Analyzer_Hosp.png)

*Figure: Actual laboratory screenshot, 3 December 2026. A monochrome PNG copy is included for technical documentation; the measurement content and image dimensions are retained.*

**Result:** PASS. This provides additional visual evidence of USART0 transmission and all three contact button states. UART reception by the ATmega328PB remains untested.

#### Next commissioning steps

1. Recheck PC0 voltage and inspect the reworked solder connections.
2. Measure the idle-state I²C bus voltages at J7: pin 2 (3V3), pin 3 (SCL/PC5) and pin 4 (SDA/PC4), referenced to pin 1 (GND).
3. Use TWI0 only to check BMI323 acknowledgement and identification; do not activate any peripheral driving PE0 or PE1.
4. Test UART reception, the motor drivers and optional peripherals individually.
5. Perform system integration and final validation.

I²C measurements and sensor communication have not yet been documented as performed as of the submission on 6 December 2026.

[Zurück zur Abgabeübersicht](../README.md)
