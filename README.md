# NFC Cat Alarm Clock

A cube-shaped alarm clock with cat ears that keeps ringing until you tap your phone on it and solve a sum. After the right answer, the phone asks whether you're awake or want five more minutes.

![Case design](images/journal/14-mouth-done.png)

![Assembled PCB render](images/pcb-angle.png)

## Status

| Part | State |
|---|---|
| Schematic and PCB | Designed. ERC: 0 errors. DRC: 0 unconnected, 22 silkscreen warnings |
| Gerbers | Exported from the current board |
| Case | In progress in Fusion |
| Firmware | Written, **never compiled or tested** |
| Physical build | Not built yet |

## How it works

1. At the alarm time the buzzer starts.
2. The PN532 module emulates an NFC tag that holds a one-time web address.
3. You tap your phone on the clock and the address opens in the browser.
4. The XIAO ESP32-C3 serves a math question.
5. A correct answer stops the buzzer. You then choose **I'm awake** or **5 more minutes**.

## Hardware

- Seeed Studio XIAO ESP32-C3
- PN532 NFC module (I2C)
- 2.25" 76x284 ST7789 display
- 4 MX-style switches
- Passive piezo buzzer
- Custom two-layer PCB

![Schematic](images/schematic.svg)

| PCB top | PCB bottom |
|---|---|
| ![Top](images/pcb-top.png) | ![Bottom](images/pcb-bottom.png) |

### Pin map

| XIAO pin | Connected to |
|---|---|
| D0 | SW4 |
| D1 | SW3 |
| D2 | SW2 |
| D3 | SW1 |
| D4 | NFC SDA (4.7k pull-up) |
| D5 | NFC SCL (4.7k pull-up) |
| D6 | Display DC |
| D7 | Buzzer |
| D8 | Display CS |
| D9 | Display SCK |
| D10 | Display MOSI |
| 3V3 | NFC VCC, display VCC, RES and BLK |

## Bill of materials

Prices in EUR including VAT, checked on 28 and 29 December 2026 for delivery to Portugal. The CSV version is in [BOM.csv](BOM.csv).

| Item | Purpose | Qty | Price | Max import duty | Total | Vendor | Notes |
|---|---|---|---|---|---|---|---|
| [Seeed Studio XIAO ESP32-C3](https://pt.aliexpress.com/item/1005006979844970.html) | Main controller | 1 | 6.46 | 3.00 | 9.46 | AliExpress (Seeed official store) | Select option '1pc'. |
| [Shipping, Seeed Studio XIAO ESP32-C3](https://pt.aliexpress.com/item/1005006979844970.html) | Shipping |  | 7.44 | 0.00 | 7.44 | AliExpress (Seeed official store) | Seen as $7.58, converted |
| [PN532 NFC module V3](https://pt.aliexpress.com/item/1005009007315353.html) | NFC at the clock | 1 | 4.93 | 3.00 | 7.93 | AliExpress | Free shipping on orders over EUR 10 |
| [2.25in TFT 76x284 ST7789, 8-pin module](https://pt.aliexpress.com/item/1005008080671921.html) | Display | 1 | 2.61 | 3.00 | 5.61 | AliExpress | Select option 'C'. |
| [Shipping, 2.25in TFT 76x284 ST7789, 8-pin module](https://pt.aliexpress.com/item/1005008080671921.html) | Shipping |  | 1.83 | 0.00 | 1.83 | AliExpress | Seen as $1.86, converted |
| [MX-style switches, 3-pin](https://pt.aliexpress.com/item/1005007253171968.html) | Buttons | 4 | 2.51 | 3.00 | 5.51 | AliExpress | Price is for a pack of 10 (seen as $2.56, converted), cheaper than 4 singles (about EUR 8.28). Free shipping on orders over EUR 10 |
| [DSA 1U blank keycaps](https://pt.aliexpress.com/item/1005008827240220.html) | Button caps | 4 | 3.32 | 3.00 | 6.32 | AliExpress | Smallest pack is 10: option '10pcs Mix'. Free shipping on orders over EUR 10 |
| [PS1240 passive piezo buzzer, 3V](https://pt.aliexpress.com/item/1005002666696107.html) | Alarm sound | 1 | 2.83 | 3.00 | 5.83 | AliExpress | Sold as a pack of 10. Free shipping on orders over EUR 10 |
| [M3x5x4 brass heat-set inserts](https://pt.aliexpress.com/item/1005012967443127.html) | Case assembly | 8 | 3.54 | 3.00 | 6.54 | AliExpress | Smallest pack found is 50: options '50Pcs', 'M3x5x4'. Free shipping on orders over EUR 10 |
| [Custom PCB](https://jlcpcb.com/) | Main board | 1 | 22.34 | 0.00 | 22.34 | JLCPCB | Checkout total seen 2026-12-29: 5 boards $2.00 + EuroPacket shipping $16.50 + duties and taxes $4.26 = $22.76, converted. Customs fees prepaid (DDP). Factory minimum is 5 boards |
| [2.54mm male pin header, 40 pins](https://www.ptrobotics.com/headers-e-sockets/338-barra-de-pinos-para-pcb-40-pinos-.html) | Display and NFC connectors | 1 | 0.18 | 0.00 | 0.18 | PTRobotics | Cut to length |
| [4-wire female-female jumper cable, 30cm](https://www.ptrobotics.com/cabos-assemblados/6497-4pin-female-to-female-jumper-cable-30cm.html) | Display (2) and NFC (1) wiring | 3 | 3.69 | 0.00 | 3.69 | PTRobotics | EUR 1.23 each |
| [M3x8 screws](https://www.ptrobotics.com/parafusos/7753-parafuso-m3-8mm-pozidriv.html) | Case assembly | 4 | 0.24 | 0.00 | 0.24 | PTRobotics | EUR 0.06 each |
| [M3x16 screws](https://www.ptrobotics.com/parafusos/10059-parafuso-m3-16mm-pozidriv.html) | Case assembly | 4 | 0.40 | 0.00 | 0.40 | PTRobotics | EUR 0.10 each |
| [Resistor 4.7k, 1/4 W, 5%](https://www.ptrobotics.com/resistencias-5-250mw/670-resistencia-4k7-5-250mw.html) | Pull-ups for NFC SDA and SCL | 2 | 0.10 | 0.00 | 0.10 | PTRobotics | EUR 0.05 each |
| [Shipping, PTRobotics](https://www.ptrobotics.com/content/6-Portes-de-envio-recolhas) | Shipping |  | 5.66 | 0.00 | 5.66 | PTRobotics | One shipment for all PTRobotics items. From EUR 4.60 + VAT |
| [3D-printed case](https://printlegion.hackclub.com/) | Case | 1 |  |  |  | Printing Legion | Shipping cost to be confirmed; not in total |
| **Total including shipping** |  |  | **68.08** | **21.00** | **89.08** |  | **Prices in EUR incl. VAT, seen 2026-12-28 for delivery to Portugal** |

The 3D-printed case is not in the total because its shipping cost isn't confirmed.

## Repository layout

| Folder | Contents |
|---|---|
| [hardware/kicad](hardware/kicad) | KiCad 10 schematic, PCB and project |
| [hardware/gerbers](hardware/gerbers) | Gerber and drill files, also zipped as [nfc-alarm-gerbers.zip](hardware/nfc-alarm-gerbers.zip) |
| [cad](cad) | STEP model of the PCB and components |
| [firmware](firmware) | Arduino sketch and setup instructions |
| [images](images) | Renders, schematic and journal pictures |

## 3D model

[cad/pcb-with-components.step](cad/pcb-with-components.step) holds the board with the resistors, pin headers and buzzer. It does not yet include the XIAO, the switches, the display, the NFC module or the case. The full assembly STEP and the Fusion source file are still to be added.

## Journal

The design process, with pictures, is in [JOURNAL.md](JOURNAL.md).
