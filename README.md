# Unter Strom

Eine Skulptur aus Draht mit einem Herz, das schlägt, und einem kleinen Display, das eine Geschichte erzählt.

**Idee und Bau:** Amir, Maschinenbauingenieur

Die Figur steht symbolisch für mich. Sie erzählt von einem, der mit einem Koffer, einer Zange und einem großen Plan nach Deutschland kommt. Ein Buch zum Thema ist in Arbeit.

## Was sie kann

- 115 Kapitel, dazu zufällig gemischte Alltagsszenen
- 48 Bilder und 25 kurze Animationen
- Ein rotes Herz, dessen Rhythmus zur Stimmung jedes Satzes passt
- Merkt sich nach dem Ausschalten das aktuelle Kapitel

## Bauteile

- Seeed Studio XIAO ESP32-C3
- OLED-Display 1,3 Zoll, 128 x 64, I2C (SH1106)
- Rote LED und Widerstand 220 Ohm
- LiPo-Akku 3,7 V
- Draht und ein Sockel

## Verdrahtung

| Bauteil | XIAO |
| --- | --- |
| OLED SDA | D4 |
| OLED SCL | D5 |
| OLED VCC | 3V3 (Modul muss 3,3 V vertragen) |
| OLED GND | GND |
| LED + über 220 Ohm | D3 |
| LED - | GND |
| Akku + / - | BAT+ / BAT- |

Der 5V-Pin führt im Akkubetrieb keine Spannung. LED-Beine und Akku müssen gegen den blanken Draht der Figur isoliert sein.

## Installation

1. Den ganzen Ordner `Drahtfigur_herz` herunterladen. `src/filme.h` muss im Unterordner `src` bleiben.
2. In der Arduino IDE die Bibliothek **U8g2** installieren.
3. Board **XIAO_ESP32C3** wählen und hochladen.
4. Bei der Meldung "Sketch too big" oben im Code `FILM_STUFE` auf 2 stellen.

## Eigene Geschichte

Sätze stehen im Feld `ROMAN`, zum Beispiel:

```cpp
{"Ich gebe nicht auf.", RASEND},
```

Der Zeilenumbruch passiert automatisch.

## Hinweis

Die Kapitel sind erfunden und von echten Erfahrungen inspiriert. Code, Texte und Animationen entstanden mit KI-Unterstützung. Die Skulptur ist Handarbeit.
