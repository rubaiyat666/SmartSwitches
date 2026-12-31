# SmartSwitchModule


Description : A 4-Channel 5V Relay Module hooked to an esp32 along with it's own app for samrt home ecosystem. Similar modules can be seen on the internet which can be easily built at home.
Note: AI was used for idea and debugging helps

# Parts needed for this (AKA BOM):

| Parts | Qty | LCSC Links |
| :--- | :---: | :--- |
| 5V SPDT Power Relay (SRD-05VDC-SL-C) | 4 | [C35449](https://www.lcsc.com/product-detail/Power-Relays_SONGLE-SRD-05VDC-SL-C_C35449.html) |
| Optocoupler (PC817C) | 4 | [C3025164](https://www.lcsc.com/product-detail/Optocouplers-Phototransistor-Output_Sharp-PC817C_C3025164.html) / [C20612449](https://www.lcsc.com/product-detail/Optocouplers_C20612449.html) |
| NPN Transistor (S8050, SOT-23) | 4 | [C7529098](https://www.lcsc.com/product-detail/Bipolar-Transistors-BJT_C7529098.html) / [C18195380](https://www.lcsc.com/product-detail/Bipolar-Transistors-BJT_C18195380.html) |
| Diode (1N4148, SOD-123) | 4 | [C2972760](https://www.lcsc.com/product-detail/Switching-Diodes_C2972760.html) |
| Channel Indicator LED (0805 Red) | 4 | [C2295](https://www.lcsc.com/product-detail/Light-Emitting-Diodes-LED_KENTO-KT-0805R_C2295.html) |
| Resistors (1kΩ, 0805) | 8 | [C17513](https://www.lcsc.com/product-detail/Chip-Resistor-Surface-Mount_UNI-ROYAL-0805W8F1001T5E_C17513.html) |
| Resistors (10kΩ, 0805) | 4 | [C17414](https://www.lcsc.com/product-detail/Chip-Resistor-Surface-Mount_UNI-ROYAL-0805W8F1002T5E_C17414.html) |
| Capacitor (100µF 16V) | 1 | [C37308](https://www.lcsc.com/product-detail/Aluminum-Electrolytic-Capacitors-SMD_C37308.html) |
| Bypass Capacitor (100nF 50V, 0805) | 1 | [C49678](https://www.lcsc.com/product-detail/Multilayer-Ceramic-Capacitors-MLCC-SMD-SMT_FH-0805B104K500NT_C49678.html) |
| Input Pin Header (1x6P 2.54mm) | 1 | [C37208](https://www.lcsc.com/product-detail/Pin-Headers_C37208.html) |
| JD-VCC / VCC Jumper Header (1x2P 2.54mm) | 1 | [C124375](https://www.lcsc.com/product-detail/Pin-Headers_C124375.html) |
| AC Output Screw Terminals (KF128-5.08-3P) | 4 | [C474953](https://www.lcsc.com/product-detail/Screw-Terminal-Blocks_C474953.html) |

# Schematics:
The necessary schematics and PCB files can be found in the "Schematics" folder of this repo. It's currently for EasyEda only.  More updates are coming on this.
<img width="1356" height="650" alt="image" src="https://github.com/user-attachments/assets/67cd4447-7537-40c9-99b9-3e896839d7f8" />


# Firmware: 
The firmware for the esp32(webpage embedded in) is in the "Firmware" folder. Here's the code instants.



# Webpage: 
There is a dedicated webpage called 'VOID' that handles the user interface. It is not yet to be controlled over the web. For now, it is only for localIP use. But for review purposes, this is the link to the site : https://rubaiyat666.github.io/SmartSwitches/
<img width="1366" height="660" alt="image" src="https://github.com/user-attachments/assets/394aa91b-39f4-4841-99eb-dc6d0f846d29" />

# Instructions:
[Important: you have to have the ESP32 board package by Espressif Systems in Arduino IDE and have selected your ESP32 board to compile the code]

- Get the firmware from above and add your ssid and password to connect the ESP to the web.

- Upload it to your ESP32 using any flashing tool.(no libraries to install)

- Wait for the ESP to provide the IP in the serial monitor.

- Connect your module input channels to ESP32's 26,27,25 and 33th pin respectively. (Note: please test in safer low voltages before using live wires)

- Power the ESP32 and open the IP in your browser.

- Control the switchess!


Working video:

https://github.com/user-attachments/assets/c6f22326-dc47-416c-920a-21347db1df1e








