# Unter Strom

[Deutsch](README.md) | **English**

**A man made of wire, a red heart and 115 chapters.**

<img src="bilder/01-kapitel-41.jpg" width="520" alt="Wire figure on a black base, the display reads Kapitel 41">

"Unter Strom" is a sculpture that tells a story. The title is German for "live wire", and also for being wound up. The figure is shaped by hand from wire and stands on a black base. A red light beats in its chest. At its feet, a small display tells a story one sentence at a time.

## The story

A man arrives in Germany. He brings a suitcase, a pair of pliers and a big plan. He battles paperwork and German grammar, collects rejection letters, repairs his neighbour's lamp and finds his way from there. In the end he runs his own company.

It is also about being shut out, and about the people who come and stand beside you. The chapters are fictional and inspired by real experiences.

## The heart

<img src="bilder/02-herz.jpg" width="380" alt="Side view of the figure, the red heart glowing through the wire">

The heart plays along. It races during the exam, slows down with homesickness and dances at good news. Sometimes it stops for a moment.

| Mood in the code | Heart |
| --- | --- |
| `RUHIG` / `SCHLAF` | calm / very slow |
| `VERLIEBT` | in love, faster |
| `NERVOES` / `RASEND` | nervous / racing |
| `STOLPERN` | skips a beat |
| `TANZ` | dances |
| `FLACKERN` | flickers like a loose contact |
| `STILL` / `AN` | off / steady on |

## What is inside

- 115 chapters, plus everyday scenes that are remixed each time
- 48 pictures and 25 short animations
- About two hours for one full run
- After power-off it resumes at the same chapter

The story on the display is in German.

## Gallery

| | |
| --- | --- |
| <img src="bilder/03-figur.jpg" width="380" alt="The figure from the front"><br>The figure from the front | <img src="bilder/04-raum.jpg" width="380" alt="In the room"><br>In the room |
| <img src="bilder/05-seite.jpg" width="380" alt="From the side"><br>From the side | <img src="bilder/06-stille.jpg" width="380" alt="Display dark, a moment of silence"><br>Display dark, a moment of silence |

## Parts

- Wire, shaped by hand
- 3D-printed base
- Seeed Studio XIAO ESP32-C3
- OLED display, 1.3 inch, 128 x 64, I2C (SH1106)
- Red LED and a 220 ohm resistor
- LiPo battery, 3.7 V

## Wiring

| Part | XIAO |
| --- | --- |
| OLED SDA | D4 |
| OLED SCL | D5 |
| OLED VCC | 3V3 (the module must accept 3.3 V) |
| OLED GND | GND |
| LED + through 220 ohm | D3 |
| LED - | GND |
| Battery + / - | BAT+ / BAT- |

The 5V pin carries no voltage on battery power. The LED legs and the battery must be insulated from the bare wire of the figure.

## Installation

1. Download the whole `Drahtfigur_herz` folder. `src/filme.h` has to stay in the `src` subfolder.
2. Install the **U8g2** library in the Arduino IDE.
3. Select the **XIAO_ESP32C3** board and upload.
4. If you see "Sketch too big", set `FILM_STUFE` to 2 at the top of the code.

## Your own story

The sentences are in the `ROMAN` array. Line breaks happen automatically.

```cpp
{"I will not give up.", RASEND},
```

## About the project

I am Amir, a mechanical engineer. In my job everything has to be straight. Here everything was allowed to be crooked.

The figure is a symbol of me. I am writing a book about my own path. He has already started telling.

> "Your story is just beginning, too."
> Last sentence, chapter 115

## Note

The sculpture is handmade. Code, texts and animations were created with AI assistance.
