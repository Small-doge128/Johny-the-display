# DS-Style E-Ink Handheld

A super duper cool handheld game console in the style of a Nintendo DS. Instead of two normal displays, I used **two e-ink displays**, and the brains are an **ESP32-C6 devkitM-1**. Designed and built by me: the electronics, the PCB, the enclosure and the firmware.

[Onshape model](https://cad.onshape.com/documents/83ef874d3ccfa56200e6023a/w/a87d7caa77b42cb7a5e8646c/e/4d0260f9aa258dbf1f4f45d8)

### AI Disclosure:
During this project, I used AI only to assist in writing firmware, but I tried to understand everything that I wrote.

## Features

- Two e-ink displays (with two e-ink adapter boards)
- Eight buttons
- Single-cell 3.7 V Li-Po battery (**10 000 mAh**)
- Step-up converter + battery charger in one module
- USB-C charging port
- ESP32-C6 devkitM-1
- Games: Dino, Snake, and more to come (or write your own and share!)
- 3D-printed enclosure with a printed hinge

## Firmware: step by step

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and, in Boards Manager, install **esp32 by Espressif Systems**.
2. In Library Manager, install **GxEPD2** and **Adafruit GFX Library**.
3. Under Tools, set:
   - Board: **ESP32C6 Dev Module**
   - USB CDC On Boot: **Enabled** (so `Serial` prints over the USB cable)
   - Flash Size: **16MB**
   - Port: your board's port
4. Open the project folder. The sketch has one tab per file: `pins.h`, `buttons.cpp`, `display.cpp` and so on, plus the main `.ino`.
5. Click Upload. If it won't start, hold **BOOT**, tap **RESET**, then release BOOT and try again.
6. Test and hope that it works :)

## Hardware

- Screws: 4x M3x20 mm and 4x M3x10 mm
- 8x heat-set inserts

## Dimensions

- PCB: 123.6 mm x 68 mm
- Enclosure (folded) : 135.6 mm x 80 mm x 36.5 mm

## Why I made it

I always wanted a Nintendo DS. It felt like the coolest thing ever. Now I have the knowledge and practice in electronics to build my own. I also picked e-ink because it's just so cool, and the black-and-white look and slow refresh rate make it feel even more like a real DS.

## wiring diagram

<img width="1116" height="1226" alt="Screenshot_20261226-212200~2" src="https://github.com/user-attachments/assets/ac201d35-bc7d-49d7-a96c-0f17b4e8e0da" />

## Pictures

<img width="915" height="761" alt="image" src="https://github.com/user-attachments/assets/67bac1fa-e86e-4b00-8bd8-0dce9d5a484c" />

<img width="1107" height="601" alt="image" src="https://github.com/user-attachments/assets/ec377430-6007-431e-b052-d19f0579b6b3" />

<img width="897" height="499" alt="image" src="https://github.com/user-attachments/assets/3f52bef1-eaee-4b7a-a52a-e3f18e37207a" />

<img width="1104" height="595" alt="image" src="https://github.com/user-attachments/assets/51c785e9-bbd4-4c5a-acbc-46d9a5d8f04a" />

<img width="1235" height="879" alt="image" src="https://github.com/user-attachments/assets/e1e20a31-04d5-49e5-9b26-2ef70af49c9d" />

## BOM

| Part | Qty | purpose | Price USD (all for one piece) | distributor | Link |
|------|-----|---------------|-----|------------|------|
| ESP32-C6 devkitM-1 | 1 | Brains of the operation | $ 21.83 (already at home) | laskakit | [Link](https://www.laskakit.cz/en/espressif-esp32-c6-devkitm-1-wifi-6--bluetooth-5--zigbee/) |
| E-ink display bigger | 1 | Display | $ 34.98 | laskakit | [Link](https://www.laskakit.cz/en/good-display-gdeq0426t82-4-26--800x480-epaper-displej-grayscale/#) |
| E-ink display smaller | 1 | Display | $ 4.30 | laskakit | [Link](https://www.laskakit.cz/en/good-display-gdew0154t8d-1-54--152x152-epaper-displej-grayscale/) |
| E-ink adapter board | 2 | E-ink cable to pins | $ 7.80 | laskakit | [Link](https://www.laskakit.cz/en/good-display-despi-c02-univerzalni-spi-e-paper-adapter/) |
| Tactile buttons | 8 | For navigating | $ 0.09 | laskakit | [Link](https://www.laskakit.cz/en/tlacitko-smd-6x6x8mm/) |
| Sliding switch | 1 | Power switch | $ 0.96 | laskakit | [Link](https://www.laskakit.cz/en/posuvny-prepinac-3a-250vac-ss-12d06l5/) |
| Li-Po battery 3.7 V 1 000mAh | 1 | Power | $ 6.46 | laskakit | [Link](https://www.laskakit.cz/en/laskakit-lipol-baterie-902545-1000mah-3-7v-jst-sh-1-0/) |
| Step-up converter + charger module | 1 | Giving power to battery | $ 1.22 | laskakit | [Link](https://www.laskakit.cz/en/mikro-nabijecka-boost-pro-usb-powerbank-5v--usb-c/) |
| FFC FPC adapter (24pin) | 1 | Lengthening e-ink cable | $ 1.67 | laskakit | [Link](https://www.laskakit.cz/en/laskakit-e-paper-ffc-fpc-24pin-atapter/) |
| FFC FPC cable (24pin) | 1 | Lengthening e-ink cable | $ 0.35 | laskakit | [Link](https://www.laskakit.cz/en/ffc-fpc-nestineny-flexibilni-kabel-awm-20624-80c-60v-0-5mm-24pin--6cm/) |
| Custom PCB | 1 | For more clean look and thinner just better | $ 8.10 | JLCPCB | [Link](https://jlcpcb.com/) |
| M3x20 mm screws | 4 | Holding it together |  (already at home) |  |  |
| M3x10 mm screws | 4 | Holding it together |  (already at home) |  |  |
| M3 heat-set inserts | 8 | Holding screws |  (already at home) |  |  |
| All without shipping (things I'll buy) |  |  | $ 67.36|  |  |
| All with shipping (laskakit free shipping yay) (things I'll buy) |  |  | $ 83.98 |  |  |

