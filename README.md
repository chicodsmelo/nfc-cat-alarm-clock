# NFC Cat Alarm Clock

A cube-shaped alarm clock with cat ears that keeps ringing until you tap your phone on it and solve a sum. After the right answer, the phone asks whether you're awake or want five more minutes.

![Case design](images/journal/14-mouth-done.png)

## Why I made it

I wanted it because I keep snoozing my alarm. It asks me a maths question on my phone before it stops.

The hardest part was making the 3D model and trying to understand how to connect the wires on KiCad because I'm new into this.

![Assembled PCB render](images/pcb-angle.png)

## Status

| Part | State |
|---|---|
| Schematic and PCB | Designed. ERC: 0 errors. DRC: 0 unconnected, 22 silkscreen warnings |
| Gerbers | Exported from the current board |
| Case | Modelled in Fusion, not printed yet |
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
- 1.9" 170x320 ST7789 display (62 x 29 mm module)
- 4 MX-style switches
- Passive piezo buzzer
- Custom two-layer PCB

**Assembly note:** solder the display and NFC pin headers on the back of the PCB (the side facing into the cube, opposite the XIAO), using the same holes. On the front side, as the 3D model shows them, the pins hit the front wall of the case.

![Schematic](images/schematic.svg)

| PCB top | PCB bottom |
|---|---|
| ![Top](images/pcb-top.png) | ![Bottom](images/pcb-bottom.png) |

### Wiring diagram

![Wiring diagram](images/wiring.png)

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

## Repository layout

| Folder | Contents |
|---|---|
| [hardware/kicad](hardware/kicad) | KiCad 10 schematic, PCB and project |
| [hardware/gerbers](hardware/gerbers) | Gerber and drill files, also zipped as [nfc-alarm-gerbers.zip](hardware/nfc-alarm-gerbers.zip) |
| [cad](cad) | Fusion source file and STEP models |
| [firmware](firmware) | Arduino sketch and setup instructions |
| [images](images) | Renders, schematic and journal pictures |

## 3D model

| File | Contents |
|---|---|
| [cubo-nfc.f3z](cad/cubo-nfc.f3z) | Fusion source file |
| [cubo-nfc-assembly.step](cad/cubo-nfc-assembly.step) | Case with the electronics inside: PCB, XIAO, four switches, display and NFC module |
| [cubo-nfc-case.step](cad/cubo-nfc-case.step) | Case only |
| [pcb-with-components.step](cad/pcb-with-components.step) | PCB only, exported from KiCad |

The fit of the parts inside the case is not checked yet. Credits for downloaded models are in [cad/THIRD-PARTY.md](cad/THIRD-PARTY.md).

## Journal

The design process, with pictures, is in [JOURNAL.md](JOURNAL.md).

## Bill of materials

Prices in EUR including VAT, checked between 28 and 30 December 2026 for delivery to Portugal. The CSV version is in [BOM.csv](BOM.csv).

| Item | Purpose | Qty | Price | Import charges | Total | Vendor | Notes |
|---|---|---|---|---|---|---|---|
| [Seeed Studio XIAO ESP32-C3](https://pt.aliexpress.com/item/1005006979844970.html) | Main controller | 1 | 5.84 | 0.00 | 5.84 | AliExpress (Seeed official store) | Option '1pc'. AliExpress checkout 2026-12-30: $6.23, converted |
| [Shipping, Seeed Studio XIAO ESP32-C3](https://pt.aliexpress.com/item/1005006979844970.html) | Shipping |  | 6.72 | 0.00 | 6.72 | AliExpress (Seeed official store) | AliExpress checkout 2026-12-30: $7.16, converted |
| [PN532 NFC module V3](https://pt.aliexpress.com/item/1005009007315353.html) | NFC at the clock | 1 | 4.46 | 0.00 | 4.46 | AliExpress | AliExpress checkout 2026-12-30: $4.75, converted |
| [1.9in TFT 170x320 ST7789, 8-pin module](https://pt.aliexpress.com/item/1005007739160563.html) | Display | 1 | 3.42 | 0.00 | 3.42 | AliExpress | Option '1PCS', 62 x 29 mm board. AliExpress product page 2026-12-30: $3.65, converted |
| [Shipping, 1.9in TFT 170x320 ST7789, 8-pin module](https://pt.aliexpress.com/item/1005007739160563.html) | Shipping |  | 1.38 | 0.00 | 1.38 | AliExpress | AliExpress product page 2026-12-30: $1.47, converted |
| [MX-style switches, 3-pin](https://pt.aliexpress.com/item/1005007253171968.html) | Buttons | 4 | 2.12 | 0.00 | 2.12 | AliExpress | Pack of 10. AliExpress checkout 2026-12-30: $2.26, converted |
| [DSA 1U blank keycaps](https://pt.aliexpress.com/item/1005008827240220.html) | Button caps | 4 | 2.98 | 0.00 | 2.98 | AliExpress | Option '10pcs Mix'. AliExpress checkout 2026-12-30: $3.18, converted |
| [PS1240 passive piezo buzzer, 3V](https://pt.aliexpress.com/item/1005002666696107.html) | Alarm sound | 1 | 2.54 | 0.00 | 2.54 | AliExpress | Pack of 10. AliExpress checkout 2026-12-30: $2.71, converted |
| [M3x5x4 brass heat-set inserts](https://pt.aliexpress.com/item/1005012967443127.html) | Case assembly | 8 | 3.20 | 0.00 | 3.20 | AliExpress | Options '50Pcs', 'M3x5x4'. AliExpress checkout 2026-12-30: $3.41, converted |
| Discount, AliExpress | Discount |  | -0.25 | 0.00 | -0.25 | AliExpress | AliExpress checkout 2026-12-30: -$0.27, converted |
| Import charges, AliExpress | Customs and handling |  | 0.00 | 39.82 | 39.82 | AliExpress | Estimate for all 7 items in one checkout, made with the previous 2.25in screen. AliExpress checkout 2026-12-30: $42.46, converted |
| [Custom PCB](https://jlcpcb.com/) | Main board | 1 | 22.34 | 0.00 | 22.34 | JLCPCB | Checkout total seen 2026-12-29: 5 boards $2.00 + EuroPacket shipping $16.50 + duties and taxes $4.26 = $22.76, converted. Customs fees prepaid (DDP). Factory minimum is 5 boards |
| [2.54mm male pin header, 40 pins](https://www.ptrobotics.com/headers-e-sockets/338-barra-de-pinos-para-pcb-40-pinos-.html) | Display and NFC connectors | 1 | 0.18 | 0.00 | 0.18 | PTRobotics | Cut to length |
| [4-wire female-female jumper cable, 30cm](https://www.ptrobotics.com/cabos-assemblados/6497-4pin-female-to-female-jumper-cable-30cm.html) | Display (2) and NFC (1) wiring | 3 | 3.69 | 0.00 | 3.69 | PTRobotics | EUR 1.23 each |
| [M3x8 screws](https://www.ptrobotics.com/parafusos/7753-parafuso-m3-8mm-pozidriv.html) | Case assembly | 4 | 0.24 | 0.00 | 0.24 | PTRobotics | EUR 0.06 each |
| [M3x16 screws](https://www.ptrobotics.com/parafusos/10059-parafuso-m3-16mm-pozidriv.html) | Case assembly | 4 | 0.40 | 0.00 | 0.40 | PTRobotics | EUR 0.10 each |
| [Resistor 4.7k, 1/4 W, 5%](https://www.ptrobotics.com/resistencias-5-250mw/670-resistencia-4k7-5-250mw.html) | Pull-ups for NFC SDA and SCL | 2 | 0.10 | 0.00 | 0.10 | PTRobotics | EUR 0.05 each |
| [Shipping, PTRobotics](https://www.ptrobotics.com/content/6-Portes-de-envio-recolhas) | Shipping |  | 9.23 | 0.00 | 9.23 | PTRobotics | One shipment for all PTRobotics items. Azores by CTT: EUR 7.50 + VAT, seen at checkout |
| [3D-printed case](https://printlegion.hackclub.com/) | Case | 1 |  |  |  | Printing Legion | Shipping cost to be confirmed; not in total |
| **Total including shipping and customs** |  |  | **68.59** | **39.82** | **108.41** |  | **EUR incl. VAT for delivery to Portugal. AliExpress and JLCPCB converted from USD** |

The 3D-printed case is not in the total because its shipping cost isn't confirmed.
