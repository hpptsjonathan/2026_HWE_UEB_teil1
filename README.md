# HWE Teil 1 | Roboterprojekt

**Hardwareentwicklung · HTL Rankweil · 4AHEL · Schuljahr 2026/27**

| Projektteilnehmer | Abgabe | Stand der Inbetriebnahme |
| --- | --- | --- |
| Jonathan Hosp, Leander Mathies | 06.12.2026 | Letzte Laborprüfung: 03.12.2026 |

**Projektstand:** Platine gefertigt, bestückt und Roboter mechanisch aufgebaut. Spannungsversorgung, ISP, Mikrocontroller-Grundfunktion, alle drei Kontakttaster und UART-TX wurden erfolgreich in Betrieb genommen. Die restlichen Schnittstellen, der Bewegungssensor und die Motorsteuerung sind noch nicht funktional geprüft.

## 1. Abgabedateien

### Eigene Projektwebsite und QR-Code

**[Schaltplan der Roboterplatine online öffnen](https://hwe-schaltplan-jh-lm-20261021.spicysugar3.chatgpt.site/)**

Die eigens für dieses Projekt erstellte Website dient als digitaler Schaltplan und Anschlussübersicht. Über den auf der Platine aufgedruckten QR-Code mit der Beschriftung „SCHALTPLAN“ gelangt man direkt zur Website. Dadurch können der Schaltplan und die Pinbelegungen auch am aufgebauten Roboter ohne KiCad schnell nachgeschlagen werden.

| Online-Unterlage | Inhalt |
| --- | --- |
| [Projektwebsite](https://hwe-schaltplan-jh-lm-20261021.spicysugar3.chatgpt.site/) | Schaltplanansicht, Anschlussbelegung J1 bis J7 und Hinweise zu V+ und Motorausgängen |
| [Schaltplan als PDF](https://hwe-schaltplan-jh-lm-20261021.spicysugar3.chatgpt.site/Schaltplan.pdf) | PDF-Ansicht für Anzeige und Ausdruck |
| [Schaltplan als Bild](https://hwe-schaltplan-jh-lm-20261021.spicysugar3.chatgpt.site/Schaltplan.png) | Vollständige Schaltplanansicht im PNG-Format |
| [Interaktive Stückliste (iBOM)](https://hwe-schaltplan-jh-lm-20261021.spicysugar3.chatgpt.site/bom/ibom.html) | Online-Bauteilübersicht |

Die Website war bei der Überprüfung am 06.12.2026 erreichbar (HTTP 200). Sie bezeichnet ihre Schaltung als Layout v3, Stand 21.10.2026. Die Anschlussübersicht stimmt mit den in dieser README dokumentierten J1–J7-Belegungen überein. Die verlinkten PDF-, PNG- und iBOM-Dateien wurden nicht separat auf Übereinstimmung mit der endgültigen Revision geprüft. Maßgeblich für die Hardwareabgabe sind die versionierten KiCad-Dateien und die unten dokumentierten Abweichungen der gefertigten Hardware, insbesondere der tatsächlich verbaute ATmega328PB.

### Versionierte Projektdateien

| Datei / Unterlage | Inhalt |
| --- | --- |
| **[Schaltplan (.kicad_sch)](HWE_Teil1_Hosp_Mathies_kicad/HWE_UEB_TEIL1_JH_LM.kicad_sch)** | Elektrischer Aufbau der gefertigten Hardware |
| **[PCB-Layout (.kicad_pcb)](HWE_Teil1_Hosp_Mathies_kicad/HWE_UEB_TEIL1_JH_LM.kicad_pcb)** | Leiterplattenlayout der gefertigten Revision |
| [KiCad-Projekt (.kicad_pro)](HWE_Teil1_Hosp_Mathies_kicad/HWE_UEB_TEIL1_JH_LM.kicad_pro) | Komplettes Hardwareprojekt, KiCad 10.0 |
| [KiCad-Projektordner](HWE_Teil1_Hosp_Mathies_kicad/) | Symbol- und Footprintbibliotheken, 3D-Modelle |
| [Interaktive Stückliste / iBOM](HWE_Teil1_Hosp_Mathies_kicad/bom/ibom.html) | Bauteilübersicht, HTML-Datei bei Bedarf herunterladen |
| [Testfirmware (.atsln)](261126_inbetriebnahme_hosp/261126_inbetriebnahme_hosp.atsln) · [C-Quellcode](261126_inbetriebnahme_hosp/261126_inbetriebnahme_hosp/main.c) · [HEX](261126_inbetriebnahme_hosp/261126_inbetriebnahme_hosp/Debug/261126_inbetriebnahme_hosp.hex) | Inbetriebnahmeprogramm für ATmega328PB, Taster und UART-TX |
| [3D-Modell des Rahmens](Frame_3D/) | FreeCAD, STEP und STL |
| **[Ausführliche Inbetriebnahmedokumentation](docs/261206_Inbetriebnahme_Hosp.md)** | Chronologische Messprotokolle, Fehlersuche, Programmierung und Prüfergebnisse |
| [UART-Messnachweis](docs/images/261203_UART_Protocol_Analyzer_Hosp.png) | WaveForms Protocol Analyzer |

Zum Öffnen der Hardwaredateien den gesamten KiCad-Projektordner inklusive lokaler Bibliotheken herunterladen und die Projektdatei in KiCad 10.0 öffnen.

## 2. Beschreibung der Schaltung

Der Roboter verwendet zwei unabhängig ansteuerbare Gleichstrommotoren, drei Kontakttaster und einen Beschleunigungs-/Drehratensensor. Die Hardware ist für eine spätere autonome Steuerung sowie Funk- und Displayerweiterungen ausgelegt.

| Funktionsgruppe | Umsetzung |
| --- | --- |
| Spannungsversorgung | J2 führt die Eingangsspannung V+ und GND zu. U4 (LM317) erzeugt die nominelle 3,3-V-Logikversorgung. R2 = 240 Ω und R3 = 390 Ω bilden den Einstellspannungsteiler; bei 5,001 V Eingang wurden 3,306 V am Ausgang gemessen. Die Motorbrücken liegen am V+-Netz. |
| Mikrocontroller | U1, tatsächlich ATmega328PB im TQFP-32-Gehäuse. Interner RC-Oszillator mit nominell 8 MHz, durch CKDIV8 auf 1 MHz geteilt. Reset-Pull-up R4 = 10 kΩ. Die Abweichung vom geplanten ATmega328P-A ist in Abschnitt 4 erläutert. |
| Motorsteuerung | U2 und U3 (Toshiba TB67H450AFNG) sind Vollbrücken zur Richtungs- und PWM-Ansteuerung. Links: PD5/PD6 (OC0B/OC0A), rechts: PB1/PB2 (OC1A/OC1B). VREF ist mit 3,3 V verbunden. Für die Strombegrenzung sind R6 (links) und R5 (rechts) als axiale THT-Shunts zwischen RS und GND vorgesehen (DIN0207, Rastermaß 7,62 mm). Nach aktuellem Kenntnisstand des Teams wurden die Widerstände noch nicht dimensioniert; die tatsächliche Bestückung ist nicht bestätigt. Die Dimensionierung erfolgt vor der Motorinbetriebnahme anhand des zulässigen Motorstroms, des Treiberdatenblatts und der Leiterbahnbelastbarkeit. Je Treiber sind 100 nF und 100 µF an der Motorversorgung vorgesehen. |
| Sensorik | IC1 (Bosch BMI323), I²C über PC4/SDA und PC5/SCL (TWI0). R7/R8 = 4,7 kΩ als Bus-Pull-ups. CSB liegt auf 3,3 V, SDO auf GND. Die I²C-Kommunikation ist noch nicht geprüft. |
| Kontakttaster | SW1/SW2/SW3 verbinden PC0/PC1/PC2 beim Drücken mit GND. Die Firmware aktiviert interne Pull-ups, sodass die Eingänge ungedrückt HIGH und gedrückt LOW sind. |
| Schnittstellen | ISP (J1), UART (J5), SPI/Funk (J6), I²C-OLED (J7). Die Anschlüsse für Funk und Display sind Erweiterungsmöglichkeiten, keine bereits verifizierten Funktionen. |
| Testanschlüsse | R1 ist ein THT-Widerstandsfootprint mit beiden Anschlüssen auf GND, der laut Team bewusst als Testmasse (T-GND) dient. TP1 führt den INT1-Anschluss des BMI323 heraus. |

### Steckverbinder

| Anschluss | Pinbelegung (in Pinnummern-Reihenfolge) |
| --- | --- |
| J1 ISP | 1 MISO · 2 3V3 · 3 SCK · 4 MOSI · 5 RESET · 6 GND |
| J2 Versorgung | 1 V+ · 2 GND |
| J3 Motor links | 1 OUT1 · 2 OUT2 |
| J4 Motor rechts | 1 OUT1 · 2 OUT2 |
| J5 UART | 1 GND · 2 3V3 · 3 V+ · 4 RX · 5 TX |
| J6 SPI/Funk | 1 3V3 · 2 GND · 3 MOSI · 4 MISO · 5 V+ · 6 CE · 7 CSN · 8 SCK |
| J7 OLED | 1 GND · 2 3V3 · 3 SCL · 4 SDA |

RX/TX sind aus Sicht des Mikrocontrollers angegeben. V+ ist die Eingangsspannung und nicht mit der geregelten 3,3-V-Schiene gleichzusetzen.

## 3. Inbetriebnahme

| Datum | Prüfung | Ergebnis |
| --- | --- | --- |
| 26.11.2026 | Sichtkontrolle und Nacharbeit BMI323 | Schräg verlöteten Sensor mit Heißluft nachgearbeitet; Sensorfunktion offen |
| 26.11.2026 | Widerstand VCC gegen GND | 5,6 MΩ; kein Hinweis auf direkten Kurzschluss |
| 26.11.2026 | Spannungsversorgung | Eingang 5,001 V, Ausgang LM317 3,306 V, Stromaufnahme 13 mA |
| 26.11.2026 | ISP und Fuse-Auslesung | ATmega328PB erkannt: `0x1E9516`; L/H/E = `0x62 / 0xD9 / 0xF7`; keine Fuse-Änderung |
| 26.11.2026 | Erste Testfirmware und GPIO PD1 | 0 V / 3,3 V wechselnd, nominal alle 2 s; Grundfunktion bestätigt |
| 03.12.2026 | Durchgang, Nacharbeit und Wiederholungsprüfung der Taster | Alle drei Taster funktionieren nach Nachlöten des MCU; PC0 anschließend ungedrückt mit 2,9 V gemessen |
| 03.12.2026 | UART-Testfirmware | 428 Bytes geflasht und durch AVRDUDE verifiziert |
| 03.12.2026 | UART-TX / WaveForms | 9600 Baud, 8N1; korrekte Dekodierung aller drei Tasterzustände mit Logic Analyzer und Protocol Analyzer |

### UART-Messnachweis

Die Testfirmware sendet die Zustände der drei Kontakttaster ungefähr alle 500 ms. Gemessen wurde mit dem Analog Discovery 2 (J5 Pin 1 an GND, J5 Pin 5 an DIO 0). Im WaveForms Protocol Analyzer wurde **Send & Receive** gewählt, RX = DIO 0, TX = None, 9600 Baud, 8 Datenbits, keine Parität, 1 Stoppbit. Der Empfang am Mikrocontroller (UART RX) wurde noch nicht getestet.

| Taster | Dekodierte Ausgabe |
| --- | --- |
| Keiner | `L=0 M=0 R=0` |
| Links | `L=1 M=0 R=0` |
| Mitte | `L=0 M=1 R=0` |
| Rechts | `L=0 M=0 R=1` |

[![WaveForms: UART-Ausgabe der drei Taster](docs/images/261203_UART_Protocol_Analyzer_Hosp.png)](docs/images/261203_UART_Protocol_Analyzer_Hosp.png)

*Messung vom 03.12.2026. Screenshot als monochrome Kopie; zum Vergrößern anklicken.*

Die vollständigen Messwerte, ursprünglichen Testbedingungen und Fehlersuchschritte stehen im [Inbetriebnahmeprotokoll](docs/261206_Inbetriebnahme_Hosp.md). Der inzwischen hochgeladene [Quellcode](261126_inbetriebnahme_hosp/261126_inbetriebnahme_hosp/main.c) und die [HEX-Datei](261126_inbetriebnahme_hosp/261126_inbetriebnahme_hosp/Debug/261126_inbetriebnahme_hosp.hex) sind vorhanden. Die Repository-Prüfung am 06.12.2026 bestätigt den Compiler-Target ATmega328PB und 428 Datenbytes in der HEX-Datei, entsprechend dem früheren Flash-Protokoll.

## 4. Festgestellte Fehler und Abweichungen

### 4.1 ATmega328PB statt ATmega328P-A

Die Platine wurde für den ATmega328P-A entworfen. Tatsächlich ist ein ATmega328PB im gleichen TQFP-32-Gehäuse bestückt. Die Bauteilbeschriftung und die ISP-Signatur `0x1E9516` bestätigten den verbauten Typ am 26.11.2026. Der KiCad-Schaltplan und das Layout bilden weiterhin die ursprüngliche gefertigte Revision ab.

| Physischer Pin U1 | ATmega328P-A (geplant) | ATmega328PB (bestückt) | PCB-Netz |
| --- | --- | --- | --- |
| 3 | GND | PE0 / ACO | GND |
| 4 | VCC | VCC | 3,3 V |
| 5 | GND | GND | GND |
| 6 | VCC | PE1 | 3,3 V |
| 18 | AVCC | AVCC | 3,3 V |
| 19 | ADC6 | ADC6 / PE2 | Nicht verbunden |
| 21 | GND | GND | GND |
| 22 | ADC7 | ADC7 / PE3 | Nicht verbunden |

**Lösung und verbindliche Firmware-Vorgabe:** PE0 und PE1 bleiben dauerhaft hochohmige Eingänge ohne interne Pull-ups. Es dürfen keine Peripheriefunktionen aktiviert werden, die diese Pins als Ausgänge verwenden. Andernfalls wäre aufgrund der direkten Verbindungen zu GND bzw. 3,3 V ein Ausgangskurzschluss möglich. Für I²C wird ausschließlich TWI0 an PC4/PC5 verwendet. Compiler und Programmiergerät müssen auf ATmega328PB eingestellt sein.

Die aktuelle Testfirmware setzt `DDRE = 0x00` und `PORTE = 0x00` und aktiviert nur die benötigten Taster-Pull-ups und USART0-TX. Die übrigen VCC-, AVCC- und GND-Anschlüsse bleiben mit der Versorgung verbunden. Unter diesen Bedingungen funktioniert die bisher geprüfte Hardware trotz der unterschiedlichen Pinbelegung: ISP, GPIO, Taster und UART-TX sind nachweislich in Betrieb. Eine vollständige Kompatibilitäts- oder Belastungsprüfung ist damit noch nicht abgeschlossen.

Referenz: [Microchip AT15007 – Unterschiede der Pin-Funktionen](https://onlinedocs.microchip.com/oxy/GUID-CBDC1838-0100-4F26-A45A-134958193C3B-en-US-4/GUID-6BC8A676-2600-40D5-8552-5A9F6B50C7DF.html).

### 4.2 Weitere Nacharbeiten und offene Auffälligkeiten

| Fehler / Abweichung | Maßnahme und Ergebnis |
| --- | --- |
| BMI323 schräg verlötet | Heißluft-Nacharbeit am 26.11.; elektrische Sensorprüfung offen |
| SW1 zeitweise ohne definierten HIGH-Pegel | Durchgangs- und Widerstandsmessung; intermittierende Lötverbindung vermutet. MCU nachgelötet, anschließend alle Taster funktionsfähig. |
| PC0 nach Nacharbeit: 2,9 V statt etwa 3,3 V | Wiederholungsmessung am 03.12. durchgeführt. Alle drei Taster funktionieren im anschließenden UART-Test. Die Ursache der verbleibenden Spannungsabweichung und die Langzeitstabilität sind nicht abschließend geklärt. |
| Erste Flash-Dateiauswahl und UART-Dekodierung fehlerhaft | Richtige HWE-HEX-Datei übertragen und verifiziert; vollständige UART-Ausgabe mit Logic Analyzer und Send & Receive bestätigt. |
| Beidseitige SMD-Bestückung | Layout enthält 6 SMD-Footprints auf F.Cu und 16 auf B.Cu. Abweichung von der einseitigen Bestückungsvorgabe; bereits gefertigte Revision bleibt erhalten. |
| Motorleiterbahnen schmaler als Richtwert | Je 0,5 mm an den Motorausgängen; V+-Netz mit 0,375 mm und 0,5 mm. Die Kurs-Checkliste nennt ca. 1 mm/A und ca. 1 A als Auslegungsziel. Belastbarkeit und Erwärmung sind noch nicht unter Motorlast geprüft. |

## 5. Checkliste Hardware

Grundlage: [Semiversus – Checkliste Schaltplan](https://www.semiversus.com/hwe/teil1_und_teil2/uebersicht.html#checkliste-schaltplan). Die folgenden Angaben beziehen sich auf die versionierten KiCad-Dateien, die dokumentierten Laborergebnisse und die Bestätigung des Teams.

| Prüfkriterium | Status / Umsetzung |
| --- | --- |
| 100-nF-Stützkondensatoren für MCU, Sensor und Vollbrücken | Erfüllt: vorhanden |
| Reset-Pull-up und definierter CS-Pegel | Reset 10 kΩ; BMI323-CSB direkt an 3,3 V statt separatem Pull-up, da I²C verwendet wird |
| Beschleunigungssensor korrekt angebunden | I²C-Netze und 4,7-kΩ-Bus-Pull-ups vorhanden; Funktionstest offen |
| Taster an GND | Erfüllt; interne Pull-ups und Funktion bestätigt |
| PWM-fähige MCU-Pins für Vollbrücken | Erfüllt: PB1/PB2 und PD5/PD6 |
| I²C-Displayheader | Erfüllt: J7, vierpolig |
| USART-Header | Erfüllt: J5, fünfpolig mit zusätzlichem V+ |
| Testpunkte | Erfüllt: T-GND (R1-Footprint) und TP1 (BMI323 INT1) |
| Leitungsbreiten für etwa 1 A | Abweichung vom Richtwert; siehe Abschnitt 4.2 |
| Beschriftung der Stecker | Erfüllt: Versorgung, Motoren und Schnittstellen beschriftet |
| Einseitige SMD-Bestückung | Abweichung: SMD-Bauteile auf beiden Seiten |
| 6 mm Randbereich für Rahmen | Rahmen montiert; geometrische Einhaltung des 6-mm-Randbereichs nicht separat nachgemessen |
| ERC / DRC | Erfüllt: Beide Prüfungen wurden laut Bestätigung des Projektteams vor der Fertigung fehlerfrei abgeschlossen. Commit `948da7b` dokumentiert die ERC-Korrekturen. Separate Prüfberichte sind nicht hinterlegt; zur Abgabe wurde kein neuer Prüflauf durchgeführt. |
| Schaltplan und Layout auf Abgabestand | Versionierte Dateien der gefertigten Revision vorhanden; MCU-Abweichung in Abschnitt 4.1 dokumentiert. Vollständige Einarbeitung sämtlicher individueller Lehrer-Rückmeldungen nicht separat überprüfbar. |

Die ursprünglichen KiCad-Dateien wurden für diese Dokumentationsüberarbeitung nicht verändert. Schaltplan und Layout werden als historischer Stand der gefertigten Platine geführt, damit spätere Änderungen nicht mit der vorhandenen Hardware verwechselt werden.

## 6. Offene Arbeitsschritte

- [ ] Bei weiterer Inbetriebnahme die Ursache der verbleibenden 2,9-V-Abweichung an PC0 und die langfristige Kontaktzuverlässigkeit überprüfen; die Wiederholungsmessung und der Tasterfunktionstest nach dem Nachlöten sind bereits abgeschlossen.
- [ ] Vor der Motorinbetriebnahme R5/R6 auf Bestückung kontrollieren, Shunt-Widerstände und Belastbarkeit dimensionieren, gegebenenfalls bestücken und tatsächliche Werte dokumentieren.
- [ ] I²C-Buspegel prüfen, BMI323 ansprechen und Sensorwerte auslesen.
- [ ] UART-RX testen.
- [ ] Beide Motorbrücken und Versorgung unter Last prüfen.
- [ ] Firmware für die vollständige Roboterfunktion entwickeln und validieren (Teil 2).
- [ ] Gegebenenfalls noch offene individuelle Lehrer-Rückmeldungen ergänzen. Die ursprünglichen ERC-/DRC-Prüfungen waren laut Projektteam fehlerfrei; separate Prüfberichte können bei Bedarf ergänzt werden.

## 7. Quellen

- [Eigene Projektwebsite – Schaltplan und Anschlussbelegung](https://hwe-schaltplan-jh-lm-20261021.spicysugar3.chatgpt.site/)
- [Semiversus – Hardwareentwicklung Teil 1 & Teil 2](https://www.semiversus.com/hwe/teil1_und_teil2/uebersicht.html)
- [Microchip AT15007 – Pin-Funktionsunterschiede ATmega328P/ATmega328PB](https://onlinedocs.microchip.com/oxy/GUID-CBDC1838-0100-4F26-A45A-134958193C3B-en-US-4/GUID-6BC8A676-2600-40D5-8552-5A9F6B50C7DF.html)
- [Eigene Inbetriebnahmemessungen vom 26.11. und 03.12.2026](docs/261206_Inbetriebnahme_Hosp.md)
