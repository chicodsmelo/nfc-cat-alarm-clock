---
title: "NFC Wake Cube - Cat Shaped"
github: "https://github.com/chicodsmelo/nfc-cat-alarm-clock"
description: "An alarm clock but into an shape of an cat, trying to make it harder to snoze it. The clock uses NFC to detect when my phone is placed on top of it. Once detected, it sends a random maths problem or quiz to the phone. The alarm can only be stopped after completing the challenge correctly, after which I can either wake up or snooze for another 5 minutes. The clock is built around the Seeed XIAO ESP32-C3, with Wi-Fi used to communicate between the clock and the phone."
created_at: "2026-12-28"
total_time: "17h 24m"
---

# December 28, 2026: Started wiring the KiCad schematic
<!-- fabricate:entry 8359 -->

**What i did today**

Today I started building the NFC Wake Cube schematic in KiCad. 

Since it was my first time using KiCad, I found connecting the wires confusing at first. I connected the XIAO ESP32-C3 to the buttons, buzzer and TFT display, and started adding the PN532 NFC reader. I also had to change some display connections so D4 and D5 could be used for NFC. I found a mistake where the display's DC wire was connected to the buzzer and fixed it after checking the schematic. Next, I will finish the NFC connections and check the schematic with ERC.



## **1. My Idea**

The idea is that when the alarm rings, I have to physically bring my phone to the NFC area of the cube. After the NFC reader detects it, my phone will give me a random maths problem or quiz. I have to answer it correctly before I can stop the alarm or choose to snooze for another five minutes.

![](https://fabricate.hackclub-assets.com/878c3812e4f4f297cbe7af898255d2d9deac12d788d2cfad32a59052a6cd8087/image-png/image.png)

**Total time spent: 1h**

# December 29, 2026: Finished the main PCB and exported it as a STEP file
<!-- fabricate:entry 8441 -->

## What I Did

Today I finished the main PCB layout in KiCad and exported it as a .STEP file so I could view the board as a 3D model.

I placed the main components, including the buttons, buzzer and XIAO ESP32-C3, and routed the connections between them.

## What I Found Difficult

The most difficult part was understanding how the connections on the PCB worked compared to the schematic.

I was also confused about the large copper areas on the PCB and whether I needed to connect them manually. While working on the board, I changed the copper network to GND, which caused the number of errors to change from 1 to 2. I then investigated the connections and corrected the problems until the PCB had 0 errors.

Routing some of the tracks was also difficult because I had to find a way to connect the components without making the tracks overlap or creating incorrect connections.

## What I Learned

I learned that the copper tracks on a PCB work like the wires in the schematic. Instead of physically adding a wire between every component, the PCB uses copper tracks to make those electrical connections.

I also learned more about copper zones. In my PCB, the larger copper area is used for GND, so components that need a ground connection can connect to that copper area.

The main thing I learned from this was that I need to compare the PCB with the schematic instead of just looking at whether the board looks correct. The schematic tells me which components need to be electrically connected, while the PCB is where those connections are physically created.

## Problems I Solved

While finishing the PCB, I encountered errors that I had to investigate instead of simply ignoring them. After changing the GND connection, the error count increased from 1 to 2, so I checked the affected connections and corrected them.

Eventually, I got the PCB to 0 errors and was able to export it as a .STEP file.

Next Steps

My next step is to continue with the physical design of the alarm clock, including the cube enclosure and the openings and supports needed for the buttons and other components.

AI OBS : I used claude as an tutor to help me trough the project and to explain me how to use KiCad and Fusion.

![](https://fabricate.hackclub-assets.com/4f2b0a5f5eef4cf038f32d449a495ebc7daa7f6d28fe662e8e4ba7f1eae4e290/image-png/image.png)

**Total time spent: 2h 24m**

# December 29, 2026 (entry 2): Started making the design of the cube
<!-- fabricate:entry 8455 -->

## 1. The Idea

### Why the buttons are on the front

I put the four buttons on the front of the cube because I thought it would be more practical to have them there. I plan to put the screen above the buttons, and the NFC tag on the top of the cube.

### Starting with the box

I started with the box itself: a hollow cube with rounded corners, open at the back.

![Hollow cube, open at the back](https://fabricate.hackclub-assets.com/a049c2f3ad4052f701650e6d45a64c05226d42d64534d5face079053a34f1182/image-png/1%20cubo%20oco.png)

## 2. Putting the Board in Place

### The board landed outside the cube

I brought the board into the cube design, but it showed up lying flat and outside the box.

![The board, still out of place](https://fabricate.hackclub-assets.com/b14ab634b0a8047cc6c0186af4f8e73e4982ec4f306a999d32e989f704293fc8/image-png/2%20placa%20fora%20do%20sitio.png)

### Making room for the buttons

I had to stand the board up behind the front wall and cut a rectangle in that wall for the buttons.

![The board behind the button opening](https://fabricate.hackclub-assets.com/875cd1d3453c0d16e257dfea07fff2ebccb2d1c3b5581e8655f7ba422c81ab59/image-png/3%20abertura%20dos%20botoes.png)

## 3. Two Mistakes and How I Fixed Them

### Mistake 1: the supports were too thin

My first four board supports were too thin, so I made them thicker, with a hole in the middle.

![Mistake: supports too thin](https://fabricate.hackclub-assets.com/7227a4585eb4aa64e9907dd0eea7af1f0379683cd4647a687c5745dfbf08c5c9/image-png/4%20erro%20suportes%20finos.png)

### Mistake 2: the button opening was covered

Then I noticed that the button opening had been covered up.

![Mistake: button opening covered](https://fabricate.hackclub-assets.com/b7fe43390567c65f1750b8710bd72a2c4096f186a73eb4068f7e488a5d4e9cd6/image-png/5%20erro%20abertura%20tapada.png)

### The result

I fixed that too, so now the supports are done and the opening is clear.

![Supports and opening done](https://fabricate.hackclub-assets.com/c32ca6bf4f44ccbc9571d4ea0ec26684383b1d6902148b6856aec44dbaaa9e75/image-png/6%20suportes%20e%20abertura%20prontos.png)

## 4. What I'm Working on Now

### The USB-C opening

I'm making the opening for the USB-C cable. I've drawn the rectangle on the side wall, and next I need to cut it out.

![Rectangle for the USB-C opening](https://fabricate.hackclub-assets.com/e555e138f36f5ccaf4ccfcc097339e6e27f3ed95e7d175b97c38d01ed58d44f8/image-png/7%20retangulo%20do%20USB-C.png)

## 5. What's Left

- Cut the USB-C opening
- Make the support for the buttons
- Make the hole for the buzzer
- Add the screen above the buttons
- Add the NFC tag on the top of the cube
- Design the lid

## Time i spended on the design

On the cube part, i started doing its form, borders and inside - Spent around 30/40 minutes
Putting the board inside of it, doing the opening, supports and the USB-C hole - Spent around 2h 20m


**Total time spent: 3h**

# December 29, 2026 (entry 3): Started making the cat design on the clock 3d model
<!-- fabricate:entry 8476 -->

## The Idea

While I was making the cube for the PCB and the other parts, I started to think that it was looking too basic, so I decided to try making a black cat on it.

For the eyes of the cat, I am going to try implementing them in the firmware. I decided to make a black cat because it reminds me of my sister's cat, which is basically like a "nephew" to me :3

## What I Changed

I changed the 2.25" screen to a 1.9" one because I thought that the taller shape would fit the cat design better. I also considered a 2.0" screen, but the small gap made me decide not to use it.

I also made some changes to the first design of the ears because they were too sharp and I wanted them to be rounder.

## What I Still Have to Do

I still need to: Finish the mouth, Change the light pin on the board, Update the BOM, Continue refining the cat design.

AI Disclosure

I used Claude as a tutor to teach me how things work in Fusion and to suggest possible measurements, positions, and screen options. I also used it to check my model and review parts of this journal. However, I designed the model myself and made the final design decisions and changes.

![](https://fabricate.hackclub-assets.com/cbaca8a3a3e9afffa30c98547012fa6cdf94c16ec9d6b8f645001e5ee5c088fc/image-png/1%20ideia%20das%20orelhas.png)
![](https://fabricate.hackclub-assets.com/07be2014b19492f157fe1ef7d85f68a7c129633ae3caaf28a2985efbfa651399/image-png/2%20orelhas%20prontas.png)
![](https://fabricate.hackclub-assets.com/f2d7a2a2d89f833de717682ae9d514822c6341c27d9b13bf7d2716b727601574/image-png/3%20medir%20o%20espaco%20ate%20a%20placa.png)
![](https://fabricate.hackclub-assets.com/9a507c49939eac514ae1e537196d744e3ed2e004fb52012561a9ea34af3cd221/image-png/4%20janela%20do%20ecra.png)
![](https://fabricate.hackclub-assets.com/00398ee88ad1d40a67a9f11607556754ad8911c161d1d808b5430feb81ea99cd/image-png/5%20bigodes%20desiguais.png)
![](https://fabricate.hackclub-assets.com/18cd79f6744c6a4f8928b9c163a128f4152ecb1298420b2a61446b6eb268943d/image-png/6%20cara%20com%20nariz%20e%20bigodes.png)

**Total time spent: 1h 30m**

# December 30, 2026: Finished the cat face, the PCB files and a GitHub repo
<!-- fabricate:entry 8494 -->

## What I did

I finished the mouth, so the cat face now has a nose, whiskers and a mouth under the screen window.

I checked the board again: the schematic passes ERC with no errors and the PCB has no unconnected nets (22 silkscreen warnings remain). Then I exported the Gerbers.

I made the BOM with prices, shipping and import charges. With everything except the 3D printed case, it comes to about €104.05.

I put the project on GitHub: https://github.com/chicodsmelo/nfc-cat-alarm-clock. It has the KiCad files, Gerbers, BOM, a first version of the firmware and the Fusion and STEP files.

I also worked on the lid rim and on a frame inside the top of the cube to hold the NFC module.

## What is missing

- Add the XIAO, switches, screen and NFC module to the 3D assembly
- Update the BOM for the 1.9" screen (it still lists the 2.25" one)
- Check the light pin on the board
- Confirm the NFC frame and the lid fit with the real parts
- Order the parts, print the case and build it
- Compile and test the firmware (it is untested)

## AI disclosure

I used Claude to guide me in Fusion, to write the first version of the firmware, to organise the GitHub repository and the BOM, and to draft this journal entry.

![Cat face](https://fabricate.hackclub-assets.com/86a0c5736a65cdafcb73a8935dc133da60190303a250c8eec01fb9f77400d841/image-png/15-cat-face.png)
![PCB render](https://fabricate.hackclub-assets.com/6640df7e8f8fbd353784c6311e615410c3563cd98e75e54bd442dadc69611c06/image-png/pcb-angle.png)

**Total time spent: 3h 30m**

# December 30, 2026 (entry 2): Added the parts to the 3D assembly
<!-- fabricate:entry 8533 -->

## What I did

I added the missing parts to the 3D model of the cube: the XIAO ESP32-C3, the four switches, the screen and the NFC module. They are now in the same assembly as the case and the PCB, exported as a new STEP file.

I also settled on the 1.9" 170x320 screen (the module is 62 x 29 mm) and updated the BOM, the README and the firmware for it. The total is now about €104.84 without the 3D printed case. I set the firmware time zone to the Azores.

## What is missing

- Check that every part fits in the case without overlapping
- Decide what to do with the screen light pin, which is still always on
- Check the import charges at checkout (the estimate used the old screen)
- Order the parts, print the case and build it
- Compile and test the firmware (it is still untested)

## AI disclosure

I used Claude to update the BOM, and firmware for the new screen. Claude also guided me in Fusion.

![](https://fabricate.hackclub-assets.com/f8ae8657c787885749181a04538bfe9a4b0dcb21d61dde2ccb623b34d37b4b53/image-jpeg/16-assembly-front.jpg)
![](https://fabricate.hackclub-assets.com/24834855ac4a6e203d0168bc39f994aee83156c8b4126b3ee293e2fb30bba7e3/image-jpeg/17-assembly-inside.jpg)
![](https://fabricate.hackclub-assets.com/e44a91d39a61564d539f0e021d05dffa1ef03ce938a084958b90063938bf4638/image-jpeg/18-case-closed.jpg)

**Total time spent: 2h**

# December 30, 2026 (entry 3): Checking my 3D model for interference & finished the 3d mode
<!-- fabricate:entry 8538 -->

I've finished the front of the cat case in Fusion today. It has the cat ears, the rounded cutouts for the four MX switches, the display slot and the holes for the screws and heat set inserts.

One thing with the display and the NFC pin headers. They can't go on the front as I originally intended as the pins would hit the front wall of the case. They'll be soldered onto the back of the PCB, facing into the cube and away from the XIAO. Same holes, just the other side. I've added a note in the README to remind myself of this at a later date.

I also ran the interference check in Fusion to make sure the parts aren't clashing inside the case. It found a few small overlaps. Most are the usual 0.78mm³ sort of thing between the mirrored parts and some boss extrudes. There's also one very small one at 0.014mm³ between a chamfer and a cut. Nothing major really, just a few to clean up prior to printing. The fit inside the case hasn't been fully checked yet.

The rest is unchanged. PCB is designed, Gerbers are exported, firmware is written but never compiled or tested and nothing is printed or built at all.

Ai Disclosure: Claude guided me on fusion

![](https://fabricate.hackclub-assets.com/d4173b61c340f4e1942b6ef9f8fb74af31368c428a4355e5d2a0aacdaac39e5d/image-png/19-interference-check.png)

**Total time spent: 2h**

# December 30, 2026 (entry 4): Completed the schematic on KiCad
<!-- fabricate:entry 8543 -->

## What I Did

Today I finished the main KiCad schematic connections. I connected the PN532 to the XIAO ESP32-C3 using D4 (SDA) and D5 (SCL), added two 4.7kΩ pull-up resistors, and added PWR_FLAGs for the power connections. I fixed the D4 and D5 connections because the labels were not actually touching the wires, meaning the PN532 signals were not connected to the correct XIAO pins. I extended the wires so the labels were properly connected. I also assigned footprints to all 14 components, and the schematic now shows zero ERC warnings.

## What was difficult for me

Since I started this project today and didn't know how things worked, I was very confused at first, especially with GND, 3V3 and connecting wires in KiCad. After some time, I started understanding how KiCad works better.

I used Claude as my tutor while making the schematic. It explained what the different names and connections meant, suggested using D4 and D5 for the NFC, suggested footprints for the components, and helped me find the D4 and D5 label connection problem.

I decided to keep the buzzer even though it might be quiet because I want to test it first and see how it performs before changing it.

## What comes next

Next I will start working on the PCB and learn how to place the components and route the connections myself.

![](https://fabricate.hackclub-assets.com/9190b3c19cde062229ff29a3ecc2ae3cc2eb37cfde4fcfc678ae6792193e0f6e/image-png/Captura%20de%20ecr%C3%A3%202026-12-29%20000502.png)
![](https://fabricate.hackclub-assets.com/d0ee4f52ea6b632bfb3c1d3f8888cddbf01540fd6f8420bb456f7553caecc1ab/image-png/Captura%20de%20ecr%C3%A3%202026-12-29%20000518.png)
![](https://fabricate.hackclub-assets.com/1b8189b6f8b47d72636a8e4eec3ead7543a83663dc961b9caaf4676b1117c7ac/image-png/Captura%20de%20ecr%C3%A3%202026-12-29%20000549.png)

**Total time spent: 2h**
