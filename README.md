### Note for Hackclub reviewer: Hi! I forgot to mention this during submission. I used AI to make the firmware. And the firmware was made in Google, not in my code editor, so the tracked time is pure hardware building time and journal and README writing time. So, the firmware time is not included in the tracked time. 

# DriveSense

<img width="1800" height="1200" alt="Drivesense_studio" src="https://github.com/user-attachments/assets/500a27cb-855c-4dc5-8b16-d9a13c76c209" />


This is a dual motor driver with live telemetry

## Summary of specs

- Brain: It uses Raspberry pi pico as it's brain
- Buck converter: I used MP1584 as buck converter to step down Battery voltage to 5V
- Motor driver: For the motor controlling I used TB6612FNG
- Power sensor: To calculate power the motors pulling, I used INA219AxD
- Temp sensor: To calculate temparature: I used a thermistor with a resistor

## The board

The board schematic and PCB is made in KiCAD 10.

Tried to keep all files minimalistic and easy to understand.

### Schematic

<img width="1187" height="768" alt="Screenshot 2026-12-25 213322" src="https://github.com/user-attachments/assets/e90a47ce-ec79-484a-a979-eb717f2869fb" />

This schematic has 
- A MCU (Raspberry pi pico) 
- A power and temparature sensor 
- A battery port 
- 2 motor port 
- 1 I2C display port 
- 1 UART connection port 
- 2 motor encoder port


### Pico

<img width="521" height="589" alt="Screenshot 2026-12-25 213225" src="https://github.com/user-attachments/assets/4d0dbe71-bfd1-47e8-ac38-425a40efa8d7" />

### PCB

The board is made using Kicad 10

<img width="900" height="890" alt="Screenshot 2026-12-25 211220" src="https://github.com/user-attachments/assets/2160097c-e605-481c-8f62-46bcb31ca9cc" />

<img width="802" height="534" alt="image" src="https://github.com/user-attachments/assets/68aa8e59-81e8-499b-8de7-f63ca991546c" />


The PCB is 62mm in width and 60mm in length


## How to Use It

### 1. Wiring

* **Power (1st port):** Connect a `7V–15V` DC battery to `VMOT_IN` pin (positive pin) and `GND`.
* **Motors (2nd and 3rd XT30 connector):** Connect Motor 1 to `2nd port` (`M1+`, `M1-`) and Motor 2 to `3rd port` (`M2+`, `M2-`).
* **Encoders (6th and 7th connector):** Plug quadrature encoder cables (`GND`, `+3V3`, `A`, `B`) into `6th` and `7th` port *(optional)*.
* **OLED Display (4th connector):** Plug an I2C OLED (`GND`, `+3V3`, `SCL`, `SDA`) into `4th` port *(optional)*.
* **Host Controller (5th connector):** Connect `GND`, `TX` (`GP8`), and `RX` (`GP9`) to your main controller's `GND`, `RX`, and `TX` *(3.3V logic)*.


### 2. Flash Firmware
1. Open `Firmware/DriveSense_Firmware.ino` in the **Arduino IDE** (Raspberry Pi Pico board package).
2. Install `Adafruit INA219`, `Adafruit SSD1306`, `Adafruit GFX`, and `Adafruit NeoPixel`.
3. Connect the Pico via USB-C and click **Upload**.

**This is just my basic expectation, this may work but as I have not checked these in real board yet so I can't confirm. You may need to change the firmare or follow a different approach in pushing the firmware.**

### I will upload the real guideline as soon as I have the physical part


## How to Reuse `DriveSense` in another KiCad Project

### 1. Copy the Library Files

- Here is a directory in the repo called `DriveSense_library/`. 

Downlaod this directory, this one includes `DriveSense.kicad_sym`, `DriveSense.pretty/`, and `DriveSense.step` file. These are required to use this in your project.. 

- Copy the `DriveSense_library` folder to your project folder to find it easily. 

### 2. Add the Schematic Symbol
1. Open your project in KiCad and go to **Preferences → Manage Symbol Libraries**.

<img width="1276" height="840" alt="Screenshot 2026-12-25 220019" src="https://github.com/user-attachments/assets/5c4f6c03-9f1e-43b3-9f49-d46cc2d5441c" />


2. Under the **Project Specific Libraries** tab, click the folder icon below and go to your project directory where you copied the `DriveSense_library`. Go to it and Select `DriveSense.kicad_sym`. Click `ok` below. 

3. In the Schematic Editor, press **`A`** and search for **`DriveSense`** to place the 22-pin module.

### 3. Add the PCB Footprint & 3D Model

1. Go to your Kicad main panel
2. Go to **Preferences → Manage Footprint Libraries**.
3. Under **Project Specific Libraries**, click the folder icon below and go to your project directory where you copied the `DriveSense_library`. Go to it and Select `DriveSense.pretty` folder. Click `ok` below. 
4. In your schematic editor Assign this DriveSense footprint to your DriveSense symbol. 
5. Run **Update PCB from Schematic (`F8`)**—the 22-pad footprint and 3D `STEP` model will load automatically onto your carrier board.


## Bill of Materials (BOM)

| Designator | Component / Value | Package | Qty | Unit Price (USD) | Ext. Price (USD) | Link |
| :--- | :--- | :--- | ---: | ---: | ---: | :--- |
| Driver Board | PCB | - | 1 | 2 | 10 (including shipping) | https://jlcpcb.com/ |
| U5 | Raspberry Pi Pico | DIP-40 | 1 | 6 | 6 (This comes in minimum 1 piece) | [Link](https://www.daraz.com.bd/products/rp2040-arm-i550994810-s2583738165.html?) |
| U4 | TB6612FNG Dual Motor Driver | SSOP-24 | 1 | 1.15 | 1.15 (This comes in minimum 1 piece) | [Link](https://www.lcsc.com/product-detail/C141517.html) |
| U3 | MP1584EN Buck Converter IC | SOIC-8-EP | 1 | 0.91 | 0.91 (This comes in minimum 1 piece) | [Link](https://www.lcsc.com/product-image/C49367328.html) |
| U2 | INA219AID | SOIC-8 | 1 | 1.03 | 1.03 (This comes in minimum 1 piece) | [Link](https://www.lcsc.com/product-detail/C138706.html) |
| D3 | WS2812B RGB LED | 5050 SMD | 1 | 0.107 | 0.54 (This comes in minimum 5 package) | [Link](https://www.lcsc.com/product-detail/C114586.html) |
| D1, D2 | SS34 Schottky Diode | SMA (DO-214AC) | 2 | 0.0347 | 0.69 (This comes in minimum 20 package) | [Link](https://www.lcsc.com/product-detail/C8678.html) |
| D4 | 1N4148W Switching Diode | SOD-123 | 1 | 0.0123 | 0.62 (This comes in minimum 50 package) | [Link](https://www.lcsc.com/product-detail/C81598.html) |
| F1 | Resettable Polyfuse (24V, 2A) | 1812 | 1 | 0.1254 | 0.63 (This comes in minimum 5 package) | [Link](https://www.lcsc.com/product-detail/C46641174.html) |
| L1 | Shielded Power Inductor (15uH, 3A) | SMD 7.2x6.6mm | 1 | 0.1814 | 0.91 (This comes in minimum 5 package) | [Link](https://www.lcsc.com/product-detail/C5189959.html) |
| R1 | Current Shunt Resistor | 2512 | 1 | 1.2233 | 1.2233 (This comes in minimum 1 piece) | [Link](https://www.lcsc.com/product-detail/C4248455.html?) |
| TH1 | NTC Thermistor | 805 | 1 | 0.043 | 0.43 (This comes in minimum 10 package) | [Link](https://www.lcsc.com/product-detail/C2892549.html) |
| R2 | Resistor (33k) | 805 | 1 | 0.0038 | 0.38 (This comes in minimum 100 package) | [Link](https://www.lcsc.com/product-detail/C2889444.html) |
| R3, R4 | Resistor (100k) | 805 | 2 | 0.0028 | 0.28 (This comes in minimum 100 package) | [Link](https://www.lcsc.com/product-detail/C17407.html?) |
| R5 | Resistor (40.2k) | 805 | 1 | 0.0023 | 0.23 (This comes in minimum 100 package) | [Link](https://www.lcsc.com/product-detail/C2933438.html?) |
| R6, R7, R10-R14 | Resistor (10k) | 805 | 7 | 0.0032 | 0.32 (This comes in minimum 100 package) | [Link](https://www.lcsc.com/product-detail/C17414.html) |
| R8, R9 | Resistor (4.7k) | 805 | 2 | 0.0024 | 0.24 (This comes in minimum 100 package) | [Link](https://www.lcsc.com/product-detail/C17673.html?) |
| R15 | Resistor (51k) | 805 | 1 | 0.0041 | 0.41 (This comes in minimum 100 package) | [Link](https://www.lcsc.com/product-detail/C2889458.html) |
| R16 | Resistor (330 Ohm) | 805 | 1 | 0.0029 | 0.29 (This comes in minimum 100 package) | [Link](https://www.lcsc.com/product-detail/C17630.html?) |
| C8, C14 | Electrolytic Capacitor (100uF, 25V) | D6.3xL7.7mm | 2 | 0.0365 | 0.73 (This comes in minimum 20 package) | [Link](https://www.lcsc.com/product-detail/C970685.html) |
| C1, C2, C5, C6 | Ceramic Capacitor (22uF, 25V) | 805 | 4 | 0.0618 | 1.24 (This comes in minimum 20 package) | [Link](https://www.lcsc.com/product-detail/C45783.html) |
| C3 | Ceramic Capacitor (150pF, 50V) | 805 | 1 | 0.0119 | 0.6 (This comes in minimum 50 package) | [Link](https://www.lcsc.com/product-detail/C107111.html?) |
| C4, C7, C9-C13 | Ceramic Capacitor (100nF, 50V) | 805 | 7 | 0.0123 | 0.62 (This comes in minimum 50 package) | [Link](https://www.lcsc.com/product-detail/C49678.html) |
| J1, J2, J3 | 2-Pin connector | THT | 3 | 0.231 | 1.16 (This comes in minimum 5 package) | [Link](https://www.lcsc.com/product-detail/C99101.html?) |
| J7, J8, J9, J10 | 4-Pin Vertical Header (2.54mm) | THT P=2.54mm | 4 | 0.0505 | 0.51 (This comes in minimum 10 package) | [Link](https://www.lcsc.com/product-detail/C144395.html) |
| **Total** | | | **48** | **$11.24** | **$21.14** | |


**Totals:** Unit Price sum = $11.24, Ext. Price sum = $21.14


## Tool summery and inspiration

This motor driver is the most complex thing I have ever built. 

I just started it out of nowhere.

**Tools I have used**

- Kicad
- PCB2Blender plugin
- Blender (For visula not a neccessery part)


### Ignore the typos (I guess I made many typos till now)
