# Unter Strom

**Deutsch** | [English](README.en.md)

**Ein Mann aus Draht, ein rotes Herz und 115 Kapitel.**

<img src="bilder/01-kapitel-41.jpg" width="520" alt="Drahtfigur auf schwarzem Sockel, das Display zeigt Kapitel 41">

„Unter Strom“ ist eine Skulptur, die erzählt. Die Figur ist von Hand aus Draht gewickelt und steht auf einem schwarzen Sockel. In ihrer Brust schlägt ein rotes Licht. Zu ihren Füßen erscheint auf einem kleinen Display Satz für Satz eine Geschichte.

## Die Geschichte

Einer kommt nach Deutschland. Im Gepäck hat er einen Koffer, eine Zange und einen großen Plan. Er kämpft mit Formularen und dem Dativ, sammelt Absagen, repariert die Lampe seiner Nachbarin und findet so seinen Weg. Am Ende steht eine eigene Firma.

Es geht auch um Ausgrenzung und um die Menschen, die sich danebenstellen. Die Kapitel sind erfunden und von echten Erfahrungen inspiriert.

## Das Herz

<img src="bilder/02-herz.jpg" width="380" alt="Seitlicher Blick auf die Figur, das rote Herz leuchtet durch den Draht">

Das Herz spielt mit. In der Prüfung rast es, beim Heimweh wird es langsam, bei guten Nachrichten tanzt es. Manchmal setzt es einen Moment aus.

| Stimmung im Code | Herz |
| --- | --- |
| `RUHIG` / `SCHLAF` | ruhig / sehr langsam |
| `VERLIEBT` | schneller |
| `NERVOES` / `RASEND` | nervös / rasend |
| `STOLPERN` | ein Schlag fällt aus |
| `TANZ` | im Rhythmus |
| `FLACKERN` | wie ein Wackelkontakt |
| `STILL` / `AN` | aus / dauerhaft an |

## Was drinsteckt

- 115 Kapitel, dazu Alltagsszenen, die immer wieder neu gemischt werden
- 48 Bilder und 25 kurze Animationen
- Rund zwei Stunden für einen kompletten Durchlauf
- Nach dem Ausschalten geht es beim selben Kapitel weiter

Die Geschichte auf dem Display ist auf Deutsch.

## Galerie

| | |
| --- | --- |
| <img src="bilder/03-figur.jpg" width="380" alt="Die Figur von vorn"><br>Die Figur von vorn | <img src="bilder/04-raum.jpg" width="380" alt="Im Raum"><br>Im Raum |
| <img src="bilder/05-seite.jpg" width="380" alt="Von der Seite"><br>Von der Seite | <img src="bilder/06-stille.jpg" width="380" alt="Display dunkel, ein Moment Stille"><br>Display dunkel, ein Moment Stille |

## Bauteile

- Draht, von Hand geformt
- Sockel aus dem 3D-Drucker
- Seeed Studio XIAO ESP32-C3
- OLED-Display 1,3 Zoll, 128 x 64, I2C (SH1106)
- Rote LED und Widerstand 220 Ohm
- LiPo-Akku 3,7 V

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

Sätze stehen im Feld `ROMAN`. Der Zeilenumbruch passiert automatisch.

```cpp
{"Ich gebe nicht auf.", RASEND},
```

## Über das Projekt

Ich bin Amir, Maschinenbauingenieur. In meinem Beruf muss alles gerade sein. Hier durfte alles krumm werden.

Die Figur ist ein Symbol für mich. Ich schreibe an einem Buch über meinen eigenen Weg. Sie hat schon einmal angefangen zu erzählen.

> „Deine Geschichte fängt auch gerade an.“
> Letzter Satz, Kapitel 115

## Hinweis

Die Skulptur ist Handarbeit. Code, Texte und Animationen entstanden mit KI-Unterstützung.
