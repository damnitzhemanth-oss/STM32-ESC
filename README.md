# STM32-ESC

## 1. About 

This is a custom-designed Electronic Speed Controller for three phase DC motors, with Hall effect position feedback. This is a design only board annd may not be manufactured. 

## 2. Tech Choices

-) CSD18532Q5B N Channel MOSFETs
-) LM2596 Onboard regulators 
-) Reverse polarity Protection
-) Ferrite filtered low noise 3V3_ADC Line

## 3. Estimated Max Ratings

| Parameter | Rating | Limiting component |
|---|---|---|
| **Bus voltage (absolute max)** | 60 V | CSD18532Q5B MOSFET Vds rating |
| **Bus voltage (recommended max)** | 30 V | LM2596 input max (40 V) with margin |
| **Peak phase current (pulsed)** | 100 A | CSD18532Q5B Id rating |
| **Continuous current (thermal limit)** | ~40–50 A | MOSFET package|
| **Fuse rating** | 30 A | Fuse is only 30A|
| **TVS clamping voltage** | ~48 V | SMBJ30A |
| **MCU supply voltage** | 3.6 V absolute max | STM32G431CBU6 |
| **Gate driver supply** | 60 V absolute max | DRV8323S |
| **ADC input voltage** | 3.3 V (VREF) | STM32 ADC |
| **Hall supply** | 5 V | LM2596S-5.0 |
| **Operating temperature** | −40 °C to +125 °C (ICs) | Estimated|

## 4. Limitations

As this is a design only intended board I made to learn and explore MOSFETs and was not graded / designed by professionals. This may not work in first fabrication. Hence not worth the risk of manufacturing before fixing it. And this cannot be used for drones due to its size.

## 5. Bill of Materials (BoM)

| Designator | Value / Part | Qty | Est. Unit (₹) | Est. Total (₹) | Supplier Link |
|---|---|---|---|---|---|
| **U1** | STM32G431CBU6 (MCU) | 1 | 350 | 350 | [LCSC](https://www.lcsc.com/search?q=STM32G431CBU6) |
| **U2** | DRV8323SRTAR (Gate driver) | 1 | 280 | 280 | [LCSC C701784](https://www.lcsc.com/product-detail/Motor-Driver-ICs_Texas-Instruments-DRV8323SRTAR_C701784.html) |
| **Q1–Q6** | CSD18532Q5B (60V N-MOSFET) | 6 | 215 | 1290 | [LCSC](https://www.lcsc.com/search?q=CSD18532Q5B) |
| **U3** | LM2596S-3.3 (3.3V buck) | 1 | 262 | 262 | [LCSC](https://www.lcsc.com/search?q=LM2596S-3.3) |
| **U4** | LM2596S-5.0 (5V buck) | 1 | 323 | 323 | [LCSC](https://www.lcsc.com/search?q=LM2596S-5.0) |
| **U5** | TPD4E05U06DQA (ESD array) | 1 | 41 | 41 | [LCSC](https://www.lcsc.com/search?q=TPD4E05U06DQA) |
| **D2** | SMBJ30A (TVS, 600W) | 1 | 35 | 35 | [LCSC](https://www.lcsc.com/search?q=SMBJ30A) |
| **D3, D4** | 1N5822 (Schottky, 40V, 3A) | 2 | 20 | 40 | [LCSC](https://www.lcsc.com/search?q=1N5822) |
| **Q7** | IRF4905 (P-MOSFET, TO-263) | 1 | 150 | 150 | [LCSC](https://www.lcsc.com/search?q=IRF4905) |
| **F1** | 30A Blade Fuse + Holder | 1 | 250 | 250 | [LCSC](https://www.lcsc.com/search?q=30A+blade+fuse+holder) |
| **J4** | XT60 Connector (pair) | 1 | 120 | 120 | [LCSC](https://www.lcsc.com/search?q=XT60+connector) |
| **J2** | JST-XH 5-pin vertical header | 1 | 20 | 20 | [LCSC](https://www.lcsc.com/search?q=JST+XH+5pin) |
| **J3** | 3-pin 3.5mm screw terminal | 1 | 80 | 80 | [LCSC](https://www.lcsc.com/search?q=3.5mm+screw+terminal+3pin) |
| **J1, J5, J6** | 2.54mm pin headers (4p, 3p, 4p) | 3 | 15 | 45 | [LCSC](https://www.lcsc.com/search?q=2.54mm+pin+header) |
| **L1, L2** | 47µH, 3A inductor (SRP1245A) | 2 | 150 | 300 | [LCSC](https://www.lcsc.com/search?q=SRP1245A+47uH) |
| **R2, R5, R13** | 1mΩ, 2W shunt (WSK2512) | 3 | 120 | 360 | [LCSC](https://www.lcsc.com/search?q=WSK2512+1mR) |
| **RV1** | 10kΩ potentiometer | 1 | 60 | 60 | [LCSC](https://www.lcsc.com/search?q=10k+potentiometer) |
| **TH1** | 10kΩ NTC thermistor (B3950) | 1 | 20 | 20 | [LCSC](https://www.lcsc.com/search?q=10k+NTC+3950) |
| **D1** | LED, 0402, status | 1 | 1 | 1 | [LCSC](https://www.lcsc.com/search?q=0402+LED) |
| **FB1** | Ferrite bead 600Ω @ 100MHz | 1 | 2 | 2 | [LCSC](https://www.lcsc.com/search?q=0603+ferrite+bead+600R) |
| **All passives** — R3, R4, R6–R12, R14–R18; C1–C33 | 10kΩ, 1kΩ, 100kΩ, 10Ω; 0.1µF, 1µF, 10µF, 47nF, 100nF, 100–220µF electrolytic | ~60 | — | ~250 | [JLCPCB Parts](https://jlcpcb.com/parts) |
| **PCB fabrication (5 pcs, 4-layer, HASL)** | — | 1 set | — | ~900 | [JLCPCB](https://jlcpcb.com) |

**Estimated total : Rupees 5200 or around 60$ excluding shipping**

## 6. Firmware

Flash the firmware using 3.3V V2 Programmer or something similar using STM32CubeProgrammer. Note that the firmware in this repo is basic and made with AI.

## 7. Credits

- [KiCad](https://www.google.com/url?opi=89978449&q=https://www.kicad.org/&sa=U&ved=2ahUKEwimlZP32eWXAxW-jOEIHdIBCzUQFnoECBEQAQ&usg=AOvVaw3RWTRyOBHwgJWf9Tp2GrV8), used as cad.
- [easyeda2kicad](https://github.com/BiggiePete/easyeda2kicad-App) extension for downloading footprint,symbols, 3d models.
- Interactive BOM Plugin.
- Notable Mentions : Ultra librarian, Component Search Engine and my music playlist.
- YSWS : Embassy

## 8. Gallery

![PCB](Renders/PCB.png)
![Schematic](Renders/S3.png)
![Schematic](Renders/S4.png)
![Schematic](Renders/S5.png)
![Zine](Zine/ZINE.png)


