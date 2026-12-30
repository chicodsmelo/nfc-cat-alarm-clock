# Build journal

## 28 December 2026: the idea and the circuit

I want an alarm clock shaped like a cube that only turns off with NFC. When I tap it with my phone, a page opens with a random quiz or math equation. After I solve it, the alarm stops and the phone asks if I want to wake up or sleep 5 more minutes. That means the clock needs Wi-Fi, so it can hear back from the phone.

The circuit is built around a XIAO ESP32-C3, with a PN532 NFC module, a small ST7789 screen, four keyboard switches and a passive buzzer.

![Schematic](images/schematic.svg)

## 29 December 2026: the hollow cube

The case started in Fusion as a cube with rounded edges, hollowed out with one face open.

![Hollow cube](images/journal/01-hollow-cube.png)

## 29 December 2026: fitting the board

I imported the PCB into the case model. It first landed in the wrong place, sticking out through the wall.

![Board out of place](images/journal/02-board-out-of-place.png)

After moving it inside, I cut an opening low on the front for the four buttons.

![Button opening](images/journal/03-button-opening.png)

## 29 December 2026: supports

I added round supports inside for screws. The first sketch was only thin circles, with no material around the holes.

![Thin supports](images/journal/04-thin-supports.png)

The next try made thicker supports, but the button opening ended up covered.

![Blocked opening](images/journal/05-blocked-opening.png)

Here the supports are done and the opening is clear again.

![Supports fixed](images/journal/06-supports-fixed.png)

## 29 December 2026: USB-C

I cut a rectangle in the side wall for the XIAO's USB-C port.

![USB-C cutout](images/journal/07-usb-c-cutout.png)

## 29 December 2026: it becomes a cat

The idea was to give the cube ears. The red lines show the shape I was after, compared with the first triangle.

![Ear idea](images/journal/08-ear-idea.png)

Both ears done:

![Ears](images/journal/09-ears-done.png)

## 29 December 2026: the screen window

Before cutting the window, I measured the space between the front wall and the board.

![Measuring](images/journal/10-measuring-to-board.png)

Then I cut the rectangle for the screen.

![Screen window](images/journal/11-screen-window.png)

## 29 December 2026: the face

A nose and whiskers went under the screen. In this version the whiskers came out uneven.

![Uneven whiskers](images/journal/12-uneven-whiskers.png)

Fixed:

![Nose and whiskers](images/journal/13-nose-and-whiskers.png)

And the mouth:

![Mouth](images/journal/14-mouth-done.png)

## 30 December 2026: PCB files and first firmware

The board passes ERC with no errors and DRC with no unconnected nets (22 silkscreen warnings remain). I exported the Gerbers and wrote a first version of the firmware. It has not been compiled or tested.

![PCB render](images/pcb-angle.png)

### Next
- Add the XIAO, switches, display and NFC module to the 3D assembly
- Add a mount for the NFC module and close the open face
- Order the parts, build it and test the firmware
