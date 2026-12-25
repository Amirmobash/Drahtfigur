// Drahtfigur: Ein Roman in Kapiteln auf 1,3-Zoll-OLED + Herz-LED, die mitspielt
// Board: Seeed XIAO  |  Bibliothek: U8g2 (Library Manager)
//
// LED +  -> Widerstand 220 Ohm -> D3
// LED -  -> GND
// OLED SDA -> D4,  SCL -> D5,  VCC -> 3V3,  GND -> GND

#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#if defined(ARDUINO_ARCH_ESP32)
#include <Preferences.h>
Preferences speicher;
#endif

// 1,3 Zoll hat meistens den Chip SH1106.
U8G2_SH1106_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);
// Falls das Bild verschoben oder gestoert ist: Zeile oben loeschen, diese nehmen:
// U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);

// ---------- Einstellungen ----------
const int LED_PIN = D3;

// true  = LED blinkt von selbst (eingebauter Chip): nur kurz AN / AUS
// false = normale rote LED: weiches Auf- und Abblenden
const bool SELBSTBLINKEND = true;

const unsigned long PAUSE_NACH_GESCHICHTE = 5000;  // ms, Display dunkel

// Stimmungen fuer das Herz
enum Herz {
  RUHIG,     // 62 Schlaege/min
  SCHLAF,    // 38, nur ein sanfter Schlag
  VERLIEBT,  // 95
  NERVOES,   // 120
  RASEND,    // 150
  STOLPERN,  // jeder dritte Schlag faellt aus
  TANZ,      // Rhythmus
  FLACKERN,  // Wackelkontakt
  STILL,     // Herz haelt den Atem an (aus)
  AN,        // dauerhaft an
  TITEL      // Kapitelanfang (Herz ruhig)
};

struct Satz {
  const char* text;  // beliebig lang, wird automatisch umgebrochen
  Herz herz;
};
#define ENDE {nullptr, RUHIG}

// ---------- 1. Der Roman (laeuft der Reihe nach) ----------
const Satz ROMAN[] = {
  // Kapitel 1
  {"Der Koffer", TITEL},
  {"Ich kam mit einem Koffer.", RUHIG},
  {"Darin: zwei Hemden, ein Foto, eine Zange.", RUHIG},
  {"Und ein großer Plan.", NERVOES},
  {"Der Koffer hatte nur drei Räder.", STOLPERN},
  {"Ich auch. Aber ich rollte.", VERLIEBT},
  ENDE,
  // Kapitel 2
  {"Ankunft", TITEL},
  {"Der Bahnhof war riesig.", NERVOES},
  {"Tausend Schilder. Ich verstand keins.", FLACKERN},
  {"Ich blieb kurz stehen.", STILL},
  {"Dann las ich ein Wort: Ausgang.", RUHIG},
  {"Für mich war es der Eingang.", VERLIEBT},
  ENDE,
  // Kapitel 3
  {"Die erste Nacht", TITEL},
  {"Das Zimmer war klein.", SCHLAF},
  {"Das Bett war fremd.", SCHLAF},
  {"Ich hörte nur mein Herz.", STOLPERN},
  {"Es sprach meine Sprache.", RUHIG},
  {"Es sagte: Morgen fangen wir an.", VERLIEBT},
  ENDE,
  // Kapitel 4
  {"Guten Morgen", TITEL},
  {"Ich übte vor dem Spiegel.", RUHIG},
  {"Guten Morgen. Guten Morgen. Guten Morgen.", NERVOES},
  {"Dann traf ich den Nachbarn.", RUHIG},
  {"Ich sagte: Gute Nacht!", RASEND},
  {"Er schaute auf die Uhr.", STILL},
  {"Dann lachten wir beide.", TANZ},
  ENDE,
  // Kapitel 5
  {"Der Anruf", TITEL},
  {"Mama rief an.", RUHIG},
  {"Wie geht es dir, mein Kind?", NERVOES},
  {"Gut, sagte ich. Alles gut.", STOLPERN},
  {"Das Zimmer war sehr still.", STILL},
  {"Sie wusste es. Mütter wissen es immer.", VERLIEBT},
  ENDE,
  // Kapitel 6
  {"Das Amt", TITEL},
  {"Nummer 148.", NERVOES},
  {"Ich wartete drei Stunden.", SCHLAF},
  {"Endlich: 147!", RASEND},
  {"Mittagspause.", STILL},
  {"Ich lernte ein neues Wort: Geduld.", RUHIG},
  ENDE,
  // Kapitel 7
  {"Das Formular", TITEL},
  {"Ein Formular hat acht Seiten.", RUHIG},
  {"Seite neun erklärt Seite drei.", NERVOES},
  {"Ich brauchte einen Stift. Und einen Tee.", FLACKERN},
  {"Und noch ein Formular.", STOLPERN},
  {"Am Ende: ein Stempel! Bumm!", TANZ},
  ENDE,
  // Kapitel 8
  {"Mein Name", TITEL},
  {"Wie heißen Sie?", RUHIG},
  {"Ich sagte meinen Namen.", RUHIG},
  {"Wie bitte?", STOLPERN},
  {"Ich buchstabierte ihn.", STOLPERN},
  {"Wie bitte?", FLACKERN},
  {"Eines Tages werdet ihr ihn kennen.", VERLIEBT},
  ENDE,
  // Kapitel 9
  {"Brot", TITEL},
  {"In der Bäckerei gibt es hundert Brote.", RUHIG},
  {"Welches möchten Sie?", NERVOES},
  {"Hinter mir: eine lange Schlange.", RASEND},
  {"Ich zeigte auf eins.", RUHIG},
  {"Es war warm. Wie Zuhause.", VERLIEBT},
  ENDE,
  // Kapitel 10
  {"Der Pfand", TITEL},
  {"Ich warf eine Flasche weg.", RUHIG},
  {"Halt! rief eine Frau.", RASEND},
  {"Da ist Pfand drauf!", NERVOES},
  {"Sie zeigte mir den Automaten.", RUHIG},
  {"Mein erstes deutsches Geld: 25 Cent.", TANZ},
  ENDE,
  // Kapitel 11
  {"Sonntag", TITEL},
  {"Sonntag. Alles zu.", SCHLAF},
  {"Die Straße schläft.", SCHLAF},
  {"Ich wollte ein Loch bohren.", RUHIG},
  {"Der Nachbar klopfte sofort.", RASEND},
  {"Neues Wort: Ruhetag.", RUHIG},
  ENDE,
  // Kapitel 12
  {"Winter", TITEL},
  {"Der erste Schnee.", RUHIG},
  {"Ich stand einfach da.", STILL},
  {"So leise kann eine Welt sein.", SCHLAF},
  {"Meine Schuhe waren aus Stoff.", NERVOES},
  {"Aber ich musste lächeln.", VERLIEBT},
  ENDE,
  // Kapitel 13
  {"Der, die, das", TITEL},
  {"Der Tisch. Die Lampe. Das Kabel.", NERVOES},
  {"Warum?", FLACKERN},
  {"Die Lehrerin sagte: Das ist so.", RUHIG},
  {"Der Löffel, die Gabel, das Messer.", STOLPERN},
  {"Mein Kopf tanzte im Kreis.", TANZ},
  ENDE,
  // Kapitel 14
  {"Das lange Wort", TITEL},
  {"Heute lernte ich ein Wort.", RUHIG},
  {"Es begann um neun Uhr.", NERVOES},
  {"Es endete kurz vor zehn.", SCHLAF},
  {"Ich habe es vergessen.", FLACKERN},
  {"Aber ich war dabei!", TANZ},
  ENDE,
  // Kapitel 15
  {"Kursfreunde", TITEL},
  {"Wir waren zwölf im Kurs.", RUHIG},
  {"Zwölf Länder. Zwölf Akzente.", RUHIG},
  {"Ein gemeinsamer Fehler: der Dativ.", TANZ},
  {"In der Pause teilten wir das Essen.", VERLIEBT},
  {"Dafür braucht man keine Grammatik.", VERLIEBT},
  ENDE,
  // Kapitel 16
  {"Nachtschicht", TITEL},
  {"Drei Uhr nachts.", SCHLAF},
  {"Ich putzte ein leeres Büro.", SCHLAF},
  {"Auf den Tischen standen Namen.", RUHIG},
  {"Ich stellte mir meinen vor.", STILL},
  {"Dann putzte ich weiter. Schneller.", NERVOES},
  ENDE,
  // Kapitel 17
  {"Der Bus", TITEL},
  {"Der Bus fuhr mir davon.", RASEND},
  {"Der nächste kam in einer Stunde.", SCHLAF},
  {"Also ging ich zu Fuß.", RUHIG},
  {"Ich lernte zwanzig Wörter dabei.", RUHIG},
  {"Danke, Bus!", TANZ},
  ENDE,
  // Kapitel 18
  {"Die Prüfung", TITEL},
  {"Prüfungstag. Meine Hände zitterten.", RASEND},
  {"Hören. Lesen. Schreiben. Sprechen.", NERVOES},
  {"Eine Frage verstand ich nicht.", STILL},
  {"Ich atmete tief ein.", STOLPERN},
  {"Dann redete ich einfach. Mit Herz.", VERLIEBT},
  ENDE,
  // Kapitel 19
  {"Das Ergebnis", TITEL},
  {"Ein Brief im Kasten.", NERVOES},
  {"Ich öffnete ihn auf der Treppe.", RASEND},
  {"Ein Wort zählte nur.", STILL},
  {"Bestanden!", TANZ},
  {"Der Nachbar hörte es auch. Alle hörten es.", TANZ},
  ENDE,
  // Kapitel 20
  {"Der erste Witz", TITEL},
  {"Ein Kollege erzählte einen Witz.", RUHIG},
  {"Alle lachten.", STILL},
  {"Ich verstand ihn!", NERVOES},
  {"Ich lachte. Zu laut. Zu lange.", TANZ},
  {"Es war gar kein guter Witz. Der beste!", VERLIEBT},
  ENDE,
  // Kapitel 21
  {"Heimweh", TITEL},
  {"Heute roch es nach Regen.", SCHLAF},
  {"Nach Regen wie früher.", STOLPERN},
  {"Ich vermisste die Straße, die Stimmen.", SCHLAF},
  {"Heimweh ist kein Fehler.", RUHIG},
  {"Es zeigt nur, dass man liebt.", VERLIEBT},
  ENDE,
  // Kapitel 22
  {"Das Foto", TITEL},
  {"Das Foto hängt jetzt an der Wand.", RUHIG},
  {"Vater steht in seiner Werkstatt.", SCHLAF},
  {"Er sagte: Ein Mensch ist wie Draht.", RUHIG},
  {"Man kann ihn biegen.", STOLPERN},
  {"Aber er behält seine Kraft.", VERLIEBT},
  ENDE,
  // Kapitel 23
  {"Bewerbung Nr. 1", TITEL},
  {"Ich schrieb die erste Bewerbung.", NERVOES},
  {"Drei Abende. Vier Wörterbücher.", RUHIG},
  {"Ich gab dem Umschlag einen Kuss.", VERLIEBT},
  {"Eine Woche. Zwei Wochen.", SCHLAF},
  {"Leider müssen wir Ihnen mitteilen...", STOLPERN},
  ENDE,
  // Kapitel 24
  {"Leider", TITEL},
  {"Leider ist ein höfliches Wort.", RUHIG},
  {"Bewerbung 7: Leider.", STOLPERN},
  {"Bewerbung 15: Leider.", STOLPERN},
  {"Bewerbung 28: Leider.", FLACKERN},
  {"Ich kaufte neue Briefmarken.", NERVOES},
  ENDE,
  // Kapitel 25
  {"Der schlechte Tag", TITEL},
  {"Heute stand ich nicht auf.", SCHLAF},
  {"Heute nicht.", STILL},
  {"Der Koffer schaute mich an.", SCHLAF},
  {"Zurück? fragte er.", RUHIG},
  {"Nein, sagte ich. Nur eine Pause.", NERVOES},
  ENDE,
  // Kapitel 26
  {"Die Nachbarin", TITEL},
  {"Es klopfte. Frau Weber von oben.", RUHIG},
  {"Meine Lampe ist kaputt.", NERVOES},
  {"Ich nahm Vaters Zange.", RUHIG},
  {"Klick. Klick.", FLACKERN},
  {"Licht!", AN},
  {"Sie sagte: Sie haben goldene Hände.", VERLIEBT},
  ENDE,
  // Kapitel 27
  {"Goldene Hände", TITEL},
  {"Ich schaute meine Hände an.", RUHIG},
  {"Sie waren rau. Und müde.", RUHIG},
  {"Golden? Vielleicht.", VERLIEBT},
  {"Frau Weber erzählte es allen.", RUHIG},
  {"Bald klopfte das ganze Haus.", TANZ},
  ENDE,
  // Kapitel 28
  {"Der Toaster", TITEL},
  {"Dritter Stock: ein Toaster.", RUHIG},
  {"Zweiter Stock: eine Klingel.", RUHIG},
  {"Erdgeschoss: ein altes Radio.", RUHIG},
  {"Ich drehte. Es spielte Musik!", TANZ},
  {"Bezahlt wurde ich mit Kuchen.", VERLIEBT},
  ENDE,
  // Kapitel 29
  {"Der Tipp", TITEL},
  {"Frau Weber hatte einen Neffen.", RUHIG},
  {"Der Neffe hatte eine Firma.", NERVOES},
  {"Kabel, Stecker, Maschinen.", RUHIG},
  {"Er sucht jemanden, sagte sie.", RASEND},
  {"Manchmal ist Glück eine Nachbarin.", VERLIEBT},
  ENDE,
  // Kapitel 30
  {"Das Gespräch", TITEL},
  {"Mein Hemd war gebügelt. Zweimal.", RASEND},
  {"Was können Sie? fragte der Chef.", NERVOES},
  {"Mir fiel kein Wort ein.", STILL},
  {"Ich sah das kaputte Gerät im Regal.", RUHIG},
  {"Darf ich? fragte ich.", NERVOES},
  {"Es lief.", AN},
  {"Er sagte: Montag, sieben Uhr.", TANZ},
  ENDE,
  // Kapitel 31
  {"Montag", TITEL},
  {"Ich war um sechs Uhr da.", NERVOES},
  {"Das Tor war noch zu.", SCHLAF},
  {"Der Hausmeister gab mir Kaffee.", RUHIG},
  {"Neu hier? Ja, sagte ich.", RUHIG},
  {"Neu. Aber hier.", VERLIEBT},
  ENDE,
  // Kapitel 32
  {"Der erste Tag", TITEL},
  {"Tausend Kabel. Tausend Farben.", FLACKERN},
  {"Rot, blau, grün, braun.", NERVOES},
  {"Wenigstens Farben kannte ich.", RUHIG},
  {"Ich machte drei Fehler.", STOLPERN},
  {"Und tausend Dinge richtig.", VERLIEBT},
  ENDE,
  // Kapitel 33
  {"Mahlzeit!", TITEL},
  {"Um zwölf sagten alle: Mahlzeit!", RUHIG},
  {"Ich suchte das Wort im Buch.", NERVOES},
  {"Ist es ein Gruß? Ein Essen? Ein Gebet?", RUHIG},
  {"Ich rief zurück: Mahlzeit!", TANZ},
  {"Jetzt gehörte ich dazu.", VERLIEBT},
  ENDE,
  // Kapitel 34
  {"Der Meister", TITEL},
  {"Der Meister sprach wenig.", RUHIG},
  {"Hm, sagte er am Montag.", SCHLAF},
  {"Hm, sagte er am Dienstag.", SCHLAF},
  {"Am Freitag sah er meine Arbeit an.", STILL},
  {"Passt, sagte er.", RUHIG},
  {"Passt! Das ist hier ein Gedicht.", TANZ},
  ENDE,
  // Kapitel 35
  {"Der Fehler", TITEL},
  {"Ein lauter Knall. Alles dunkel.", RASEND},
  {"Das war ich.", STILL},
  {"Ich dachte: Jetzt ist es vorbei.", NERVOES},
  {"Der Meister suchte die Sicherung.", RUHIG},
  {"Klick. Licht.", AN},
  {"Er sagte: Beim zweiten Mal weißt du es.", VERLIEBT},
  ENDE,
  // Kapitel 36
  {"Abendschule", TITEL},
  {"Tagsüber Werkstatt.", RUHIG},
  {"Abends Schule.", SCHLAF},
  {"Formeln. Normen. Fachwörter.", NERVOES},
  {"Einmal schlief ich auf dem Buch ein.", STOLPERN},
  {"Seite 94 kenne ich seitdem sehr gut.", RUHIG},
  ENDE,
  // Kapitel 37
  {"Der Zweifel", TITEL},
  {"Du bist zu alt, sagte der Zweifel.", SCHLAF},
  {"Du bist zu fremd, sagte er.", STOLPERN},
  {"Ich hörte ihm zu.", STILL},
  {"Dann machte ich den Lötkolben an.", RUHIG},
  {"Er redet leiser, wenn ich arbeite.", NERVOES},
  ENDE,
  // Kapitel 38
  {"Der Spruch", TITEL},
  {"Einer sagte etwas Dummes.", RUHIG},
  {"Über Menschen wie mich.", STILL},
  {"Mein Herz wurde heiß.", NERVOES},
  {"Der Meister legte sein Werkzeug hin.", RUHIG},
  {"Er sagte: Der bleibt. Du gehst.", RUHIG},
  {"Manche Sätze vergisst man nie.", VERLIEBT},
  ENDE,
  // Kapitel 39
  {"Feierabend", TITEL},
  {"Es gibt ein schönes Wort hier.", RUHIG},
  {"Feierabend.", SCHLAF},
  {"Feier und Abend. In einem Wort!", RUHIG},
  {"Wir saßen vor der Werkstatt.", TANZ},
  {"Niemand sagte viel. Es war perfekt.", VERLIEBT},
  ENDE,
  // Kapitel 40
  {"Das Fest", TITEL},
  {"Ich kochte für die Kollegen.", RUHIG},
  {"War es zu scharf?", NERVOES},
  {"Der Meister wurde rot.", RASEND},
  {"Er trank drei Gläser Wasser.", STILL},
  {"Dann nahm er noch einen Teller.", TANZ},
  ENDE,
  // Kapitel 41
  {"Der Gesellenbrief", TITEL},
  {"Der große Tag. Die große Prüfung.", RASEND},
  {"Messen. Schalten. Erklären.", NERVOES},
  {"Der Prüfer schwieg.", STILL},
  {"Dann gab er mir die Hand.", RUHIG},
  {"Bestanden. Mit Auszeichnung!", TANZ},
  {"Papa, hast du das gesehen?", VERLIEBT},
  ENDE,
  // Kapitel 42
  {"Das zweite Foto", TITEL},
  {"Ich schickte ein Foto nach Hause.", RUHIG},
  {"Ich. Im Hemd. Mit dem Brief.", RUHIG},
  {"Lange kam keine Antwort.", SCHLAF},
  {"Dann schrieb Mama:", STOLPERN},
  {"Vater zeigt es der ganzen Straße.", VERLIEBT},
  ENDE,
  // Kapitel 43
  {"Die Idee", TITEL},
  {"Drei Uhr nachts. Wieder wach.", SCHLAF},
  {"Aber diesmal war es eine Idee.", FLACKERN},
  {"Ein kleines Gerät. Ganz einfach.", NERVOES},
  {"Es findet Fehler im Kabel!", RASEND},
  {"Ich zeichnete es auf eine Serviette.", RUHIG},
  ENDE,
  // Kapitel 44
  {"Der Küchentisch", TITEL},
  {"Mein Labor war 80 Zentimeter breit.", RUHIG},
  {"Links das Brot. Rechts der Lötkolben.", RUHIG},
  {"Versuch 1: Rauch.", FLACKERN},
  {"Versuch 2: mehr Rauch.", FLACKERN},
  {"Versuch 3: weniger Rauch! Fortschritt!", TANZ},
  ENDE,
  // Kapitel 45
  {"Versuch 41", TITEL},
  {"Versuch 41.", SCHLAF},
  {"Ich war müde und drückte den Knopf.", RUHIG},
  {"Nichts.", STILL},
  {"Immer noch nichts.", STILL},
  {"Dann: ein kleines Licht.", AN},
  {"Ich weckte vor Freude das ganze Haus.", VERLIEBT},
  ENDE,
  // Kapitel 46
  {"Zeig mal", TITEL},
  {"Ich zeigte es dem Meister.", NERVOES},
  {"Er drehte es hin und her.", RUHIG},
  {"Hm.", SCHLAF},
  {"Hm.", STILL},
  {"Dann holte er seine Brille.", RUHIG},
  {"Er holt die Brille nur für gute Dinge.", TANZ},
  ENDE,
  // Kapitel 47
  {"Der Sprung", TITEL},
  {"Mach das, sagte der Meister.", NERVOES},
  {"Mach deine eigene Firma.", NERVOES},
  {"Ich? Eine Firma? Hier?", RASEND},
  {"Mein Herz stolperte.", STOLPERN},
  {"Dann ging es los.", RUHIG},
  ENDE,
  // Kapitel 48
  {"Die Bank", TITEL},
  {"Die Bank hatte weiche Stühle.", NERVOES},
  {"Und harte Fragen.", RUHIG},
  {"Haben Sie Sicherheiten?", STOLPERN},
  {"Ich legte mein Gerät auf den Tisch.", RUHIG},
  {"Der Berater lächelte höflich.", STILL},
  {"Leider, sagte er.", SCHLAF},
  ENDE,
  // Kapitel 49
  {"Nochmal", TITEL},
  {"Zweite Bank: Leider.", STOLPERN},
  {"Dritte Bank: Leider.", STOLPERN},
  {"Das Wort kannte ich ja schon.", RUHIG},
  {"Vierte Bank: Erzählen Sie mal.", NERVOES},
  {"Ich erzählte. Eine Stunde lang.", RASEND},
  {"Ja, sagte sie. Ja!", TANZ},
  ENDE,
  // Kapitel 50
  {"Die Garage", TITEL},
  {"Meine Firma war eine Garage.", RUHIG},
  {"Im Winter kalt. Im Sommer heiß.", SCHLAF},
  {"Ein Tisch. Zwei Stühle.", RUHIG},
  {"Der zweite Stuhl war für später.", NERVOES},
  {"Ich glaubte fest an später.", VERLIEBT},
  ENDE,
  // Kapitel 51
  {"Das Schild", TITEL},
  {"Ich schraubte ein Schild an die Tür.", RUHIG},
  {"Darauf stand mein Name.", STILL},
  {"Richtig geschrieben.", RUHIG},
  {"Ich stand lange davor.", VERLIEBT},
  {"Dann regnete es. Das Schild hielt.", TANZ},
  ENDE,
  // Kapitel 52
  {"Kein Kunde", TITEL},
  {"Montag: kein Anruf.", SCHLAF},
  {"Dienstag: kein Anruf.", SCHLAF},
  {"Mittwoch: Es klingelt!", RASEND},
  {"Falsch verbunden.", RUHIG},
  {"Wir redeten trotzdem zehn Minuten.", STOLPERN},
  ENDE,
  // Kapitel 53
  {"Der erste Kunde", TITEL},
  {"Donnerstag. Ein Mann mit Kabeln.", NERVOES},
  {"Er suchte den Fehler seit Wochen.", RUHIG},
  {"Ich schloss mein Gerät an.", FLACKERN},
  {"Da. Genau da.", AN},
  {"Er sagte lange nichts.", STILL},
  {"Dann bestellte er zehn Stück!", TANZ},
  ENDE,
  // Kapitel 54
  {"Die Rechnung", TITEL},
  {"Ich schrieb meine erste Rechnung.", RUHIG},
  {"Ich prüfte sie fünfmal.", NERVOES},
  {"Der Kunde zahlte pünktlich.", RUHIG},
  {"Ich kaufte ein Brot.", VERLIEBT},
  {"Diesmal wusste ich, wie es heißt!", TANZ},
  ENDE,
  // Kapitel 55
  {"Der Sturm", TITEL},
  {"Ein Rohr brach. Wasser überall!", RASEND},
  {"Die ganze Arbeit war nass.", STILL},
  {"Ich setzte mich auf den Boden.", STOLPERN},
  {"Vielleicht war es das.", SCHLAF},
  {"Da hörte ich Schritte vor der Tür.", RUHIG},
  ENDE,
  // Kapitel 56
  {"Die Eimer", TITEL},
  {"Frau Weber kam mit einem Eimer.", RUHIG},
  {"Der Meister kam mit zwei.", RUHIG},
  {"Dann kam der halbe Sprachkurs.", NERVOES},
  {"Wir wischten die ganze Nacht.", TANZ},
  {"Allein ist man Draht. Zusammen ein Kabel.", VERLIEBT},
  ENDE,
  // Kapitel 57
  {"Wieder aufstehen", TITEL},
  {"Wir bauten alles neu.", RUHIG},
  {"Besser. Trockener.", NERVOES},
  {"Die Regale hängen jetzt höher.", RUHIG},
  {"Man lernt ja dazu.", TANZ},
  {"Mein Herz schlug wieder ruhig.", VERLIEBT},
  ENDE,
  // Kapitel 58
  {"Der zweite Stuhl", TITEL},
  {"Heute kam eine junge Frau.", RUHIG},
  {"Sie war neu im Land.", NERVOES},
  {"Ihr Deutsch war klein, ihre Augen wach.", STOLPERN},
  {"Können Sie löten? fragte ich.", RUHIG},
  {"Sie konnte es besser als ich!", TANZ},
  {"Der zweite Stuhl war besetzt.", VERLIEBT},
  ENDE,
  // Kapitel 59
  {"Die Messe", TITEL},
  {"Eine große Halle. Große Firmen.", RASEND},
  {"Unser Stand war zwei Meter breit.", NERVOES},
  {"Eine Stunde kam niemand.", SCHLAF},
  {"Dann blieb ein Kind stehen.", RUHIG},
  {"Es drückte den Knopf. Das Licht ging an.", FLACKERN},
  {"Plötzlich standen da fünfzig Leute.", TANZ},
  ENDE,
  // Kapitel 60
  {"Der große Auftrag", TITEL},
  {"Eine E-Mail. Ganz kurz.", RUHIG},
  {"Wir möchten bestellen.", NERVOES},
  {"Ich las die Zahl.", STILL},
  {"Ich las sie nochmal.", RASEND},
  {"Tausend Stück!", RASEND},
  {"Wir tanzten zwischen den Kabeln.", TANZ},
  ENDE,
  // Kapitel 61
  {"Die lange Woche", TITEL},
  {"Tausend Geräte in vier Wochen.", NERVOES},
  {"Löten. Prüfen. Packen.", RASEND},
  {"Schlafen? Später.", SCHLAF},
  {"Mama schickte Tee.", RUHIG},
  {"Nummer 1000 bekam eine Schleife.", TANZ},
  ENDE,
  // Kapitel 62
  {"Die Halle", TITEL},
  {"Die Garage wurde zu klein.", RUHIG},
  {"Jetzt haben wir eine Halle.", RUHIG},
  {"Mit Fenstern! Mit Heizung!", VERLIEBT},
  {"Zwölf Menschen arbeiten hier.", NERVOES},
  {"Zwölf Akzente. Ein Team.", TANZ},
  ENDE,
  // Kapitel 63
  {"Der Preis", TITEL},
  {"Ein Saal. Viele Lichter.", NERVOES},
  {"Sie sagten meinen Namen.", RASEND},
  {"Ganz richtig ausgesprochen.", STILL},
  {"Ich vergaß meine ganze Rede.", STOLPERN},
  {"Ich sagte nur: Danke, Frau Weber.", RUHIG},
  {"Sie saß in der ersten Reihe.", VERLIEBT},
  ENDE,
  // Kapitel 64
  {"Besuch", TITEL},
  {"Ich wartete am Flughafen.", NERVOES},
  {"Die Tür ging auf.", RASEND},
  {"Mama. Papa.", STILL},
  {"Niemand sagte ein Wort.", VERLIEBT},
  {"Vater sah die Halle. Sah die Lampen.", RUHIG},
  {"Er sagte: Passt.", VERLIEBT},
  ENDE,
  // Kapitel 65
  {"Die alte Zange", TITEL},
  {"Die Zange liegt noch da.", RUHIG},
  {"Sie ist alt und ein bisschen rostig.", RUHIG},
  {"Kaufen Sie doch eine neue, sagt man.", NERVOES},
  {"Nein.", STILL},
  {"Mit ihr hat alles angefangen.", VERLIEBT},
  ENDE,
  // Kapitel 66
  {"Der Brief zurück", TITEL},
  {"Heute schrieb mir jemand.", RUHIG},
  {"Er ist neu hier. Er hat Angst.", SCHLAF},
  {"Er fragte: Wie schafft man das?", NERVOES},
  {"Ich schrieb: Einen Tag.", RUHIG},
  {"Und dann noch einen.", RUHIG},
  {"Und mach den Nachbarn die Lampe ganz.", VERLIEBT},
  ENDE,
  // Kapitel 67
  {"Nummer 148", TITEL},
  {"Ich war wieder auf dem Amt.", RUHIG},
  {"Neben mir saß ein junger Mann.", SCHLAF},
  {"Er hielt sein Formular falsch herum.", NERVOES},
  {"Ich drehte es um. Wir lachten.", RUHIG},
  {"Seite neun erklärt Seite drei, sagte ich.", VERLIEBT},
  ENDE,
  // Kapitel 68
  {"Zwei Heimaten", TITEL},
  {"Man fragt mich: Wo ist Zuhause?", RUHIG},
  {"Früher tat die Frage weh.", STOLPERN},
  {"Heute habe ich zwei Antworten.", RUHIG},
  {"Ein Herz hat ja auch zwei Kammern.", VERLIEBT},
  {"Oder vier. Da ist noch Platz!", TANZ},
  ENDE,
  // Kapitel 69
  {"Gewonnen", TITEL},
  {"Habe ich gewonnen?", RUHIG},
  {"Ich habe tausendmal verloren.", NERVOES},
  {"Und bin tausendundeinmal aufgestanden.", RUHIG},
  {"Ja. Das ist gewonnen.", TANZ},
  ENDE,
  // Kapitel 70
  {"Und du?", TITEL},
  {"Jetzt stehe ich hier im Glas.", RUHIG},
  {"Aus einem Draht gemacht.", RUHIG},
  {"Oft gebogen.", STOLPERN},
  {"Nie gebrochen.", STILL},
  {"Hörst du mein Herz?", VERLIEBT},
  {"Deine Geschichte fängt auch gerade an.", RUHIG},
  ENDE,
};

// ---------- 2. Alltag: wird nach jedem Kapitel zufaellig gemischt ----------
const Satz ZEIT[] = {
  {"Montag, sechs Uhr.", RUHIG},
  {"Dienstag früh.", RUHIG},
  {"Mittwoch, kurz vor acht.", RUHIG},
  {"Donnerstagabend.", RUHIG},
  {"Freitag, endlich.", RUHIG},
  {"Samstag im Supermarkt.", RUHIG},
  {"Sonntag im Park.", RUHIG},
  {"Heute im Treppenhaus.", RUHIG},
  {"Neulich im Zug.", RUHIG},
  {"Gestern an der Kasse.", RUHIG},
  {"Heute in der Pause.", RUHIG},
  {"Abends in der Küche.", RUHIG},
  {"Morgens an der Haltestelle.", RUHIG},
  {"Heute im Wartezimmer.", RUHIG},
  {"Spät in der Werkstatt.", RUHIG},
  {"Im April, ohne Schirm.", RUHIG},
};
const Satz DETAIL[] = {
  {"Es regnet.", RUHIG},
  {"Es regnet waagerecht.", RUHIG},
  {"Die Sonne scheint. Alle sind draußen.", RUHIG},
  {"Es ist neblig.", RUHIG},
  {"Der Kaffee ist kalt.", RUHIG},
  {"Der Kaffee ist perfekt.", RUHIG},
  {"Ein Hund schaut mich an.", RUHIG},
  {"Mein Schuh ist offen.", RUHIG},
  {"Jemand pfeift ein Lied.", RUHIG},
  {"Es riecht nach Brot.", RUHIG},
  {"Mein Handy hat 3 Prozent.", RUHIG},
  {"Die Uhr tickt laut.", RUHIG},
  {"Ich habe zwei verschiedene Socken an.", RUHIG},
  {"Der Zug hat Verspätung.", RUHIG},
  {"Ein Kind winkt mir zu.", RUHIG},
  {"Mein Rucksack ist zu schwer.", RUHIG},
};
const Satz EREIGNIS[] = {
  {"Ein Brief vom Amt ist da.", NERVOES},
  {"Jemand fragt mich nach dem Weg.", NERVOES},
  {"Ich bestelle Tee und bekomme Suppe.", NERVOES},
  {"Ich sage der Kabel statt das Kabel.", NERVOES},
  {"Ich repariere eine alte Lampe.", NERVOES},
  {"Der Drucker sagt: Papierstau.", NERVOES},
  {"Ich trenne den Müll. Richtig!", NERVOES},
  {"Ein Fremder hält mir die Tür auf.", NERVOES},
  {"Ich träume zum ersten Mal auf Deutsch.", NERVOES},
  {"Ich verstehe die Durchsage nicht.", NERVOES},
  {"Die Durchsage versteht niemand.", NERVOES},
  {"Ich verpasse den Bus.", NERVOES},
  {"Ich finde den Fehler im Kabel.", NERVOES},
  {"Ich finde den Fehler nicht.", NERVOES},
  {"Die Nachbarin bringt Kuchen.", NERVOES},
  {"Ich telefoniere auf Deutsch.", NERVOES},
  {"Jemand sagt meinen Namen richtig.", NERVOES},
  {"Ich erkläre jemandem den Weg.", NERVOES},
  {"Ich lerne das Wort Fingerspitzengefühl.", NERVOES},
  {"Ich lerne das Wort Kabelsalat.", NERVOES},
  {"Ich grüße. Jemand grüßt zurück.", NERVOES},
  {"Ich warte an der roten Ampel. Nachts. Allein.", NERVOES},
  {"Ich schreibe eine E-Mail. Eine Stunde lang.", NERVOES},
  {"Mama schickt eine Sprachnachricht.", NERVOES},
};
const Satz GEFUEHL[] = {
  {"Mein Herz bleibt kurz stehen.", STILL},
  {"Mein Herz rennt.", RASEND},
  {"Mein Herz stolpert.", STOLPERN},
  {"Mein Herz tanzt.", TANZ},
  {"Mein Herz flackert.", FLACKERN},
  {"Ich atme tief ein.", SCHLAF},
  {"Ich muss lachen.", TANZ},
  {"Ich werde nervös.", NERVOES},
  {"Mir wird warm.", VERLIEBT},
  {"Ich denke an zu Hause.", SCHLAF},
  {"Ich zähle bis zehn.", RUHIG},
  {"Ich richte mich auf.", RUHIG},
};
const Satz SCHLUSS[] = {
  {"Ein kleiner Schritt. Aber meiner.", VERLIEBT},
  {"Morgen geht es weiter.", VERLIEBT},
  {"Ich gebe nicht auf.", VERLIEBT},
  {"Wieder etwas gelernt.", VERLIEBT},
  {"Das Leben ist ein langer Draht.", VERLIEBT},
  {"Passt.", VERLIEBT},
  {"Ich schreibe es in mein Heft.", VERLIEBT},
  {"Heute war ein guter Tag.", VERLIEBT},
  {"Auch das gehört dazu.", VERLIEBT},
  {"So fängt es an.", VERLIEBT},
  {"Ich bin noch da.", VERLIEBT},
  {"Stück für Stück.", VERLIEBT},
  {"Man wächst beim Gehen.", VERLIEBT},
  {"Das erzähle ich später allen.", VERLIEBT},
  {"Geduld ist auch eine Kraft.", VERLIEBT},
  {"Und dann mache ich weiter.", VERLIEBT},
  {"Vater wäre stolz.", VERLIEBT},
  {"Ein Tag mehr geschafft.", VERLIEBT},
  {"Ich bin schon weiter als gestern.", VERLIEBT},
  {"Das Ziel ist noch da. Ich auch.", VERLIEBT},
};

// ---------- 3. Kleine Geschichten der Figur (nach dem Roman, gemischt) ----------
const Satz FIGUR[] = {
  {"Psst...", RUHIG},
  {"Ja, du.", NERVOES},
  {"Außen still.", RUHIG},
  {"Innen Chaos.", RASEND},
  {"Und du?", RUHIG},
  ENDE,
  {"Gestern kam jemand", RUHIG},
  {"ganz nah ans Glas.", VERLIEBT},
  {"Mein Herz:", STILL},
  {"Bumm.", RASEND},
  {"Das warst du.", VERLIEBT},
  ENDE,
  {"Mir geht es gut.", RUHIG},
  {"Wirklich.", FLACKERN},
  {"Nur ein kleiner", FLACKERN},
  {"Wackelkontakt.", FLACKERN},
  {"Schon vorbei.", RUHIG},
  ENDE,
  {"Man sagt, ich sei", RUHIG},
  {"immer auf Draht.", TANZ},
  {"Stimmt.", RUHIG},
  {"Ich habe ja nichts", RUHIG},
  {"anderes.", STOLPERN},
  ENDE,
  {"Es ist spät.", RUHIG},
  {"Ich mache kurz die", SCHLAF},
  {"Augen zu.", SCHLAF},
  {"", SCHLAF},
  {"Moment.", STILL},
  {"Ich habe gar keine!", RASEND},
  ENDE,
  {"Ich hatte ein Problem.", NERVOES},
  {"Es war ein Knoten.", NERVOES},
  {"Ich habe ihn behalten.", RUHIG},
  {"Jetzt ist er mein Herz.", VERLIEBT},
  ENDE,
  {"Wenn du schläfst,", SCHLAF},
  {"tanze ich.", TANZ},
  {"Links.", TANZ},
  {"Rechts.", TANZ},
  {"Drehung!", TANZ},
  {"Du glaubst mir nicht?", STILL},
  ENDE,
  {"Heute wollte ich mutig", NERVOES},
  {"sein.", NERVOES},
  {"Ich blieb stehen.", STILL},
  {"Einfach stehen.", RUHIG},
  {"Das war mutig.", RUHIG},
  ENDE,
  {"Zwischen uns ist", RUHIG},
  {"nur Glas.", RUHIG},
  {"Drei Millimeter.", RUHIG},
  {"Ich höre dein Herz.", STILL},
  {"Hörst du meins?", VERLIEBT},
  ENDE,
  {"Jemand hat einen Witz", RUHIG},
  {"erzählt.", RUHIG},
  {"Letzte Woche.", RUHIG},
  {"...", STILL},
  {"Ha!", TANZ},
  {"Ich habe eine lange", TANZ},
  {"Leitung.", RUHIG},
  ENDE,
  {"Am Anfang war ich", RUHIG},
  {"eine Rolle Draht.", STILL},
  {"Dann kamen zwei Hände.", RUHIG},
  {"Biegen. Drehen.", NERVOES},
  {"Und plötzlich:", STILL},
  {"ich.", VERLIEBT},
  ENDE,
  {"Komm näher.", RUHIG},
  {"Noch näher.", NERVOES},
  {"Ich habe ein Geheimnis:", RASEND},
  {"", STILL},
  {"Vergessen.", STOLPERN},
  ENDE,
  {"Montag: müde.", SCHLAF},
  {"Dienstag: Kaffee.", RUHIG},
  {"Mittwoch: mehr Kaffee.", NERVOES},
  {"Jetzt stehe ich unter", RASEND},
  {"Strom.", FLACKERN},
  ENDE,
  {"Nachts zähle ich", SCHLAF},
  {"Sterne.", SCHLAF},
  {"Eins.", STILL},
  {"Es ist mein Herz", RUHIG},
  {"im Glas.", RUHIG},
  {"Schön.", VERLIEBT},
  ENDE,
  {"Ich warte.", RUHIG},
  {"Worauf?", RUHIG},
  {"Weiß ich nicht mehr.", STOLPERN},
  {"Aber jetzt bist du da.", VERLIEBT},
  ENDE,
  {"Meine Superkraft?", RUHIG},
  {"Ich kann stillstehen.", STILL},
  {"Tagelang.", STILL},
  {"Und deine?", RUHIG},
  ENDE,
  {"Alle haben an mir", NERVOES},
  {"gebogen.", NERVOES},
  {"Ich bin nicht gebrochen.", RUHIG},
  {"Ich habe jetzt Form.", RUHIG},
  ENDE,
  {"Wer zuerst blinzelt,", RUHIG},
  {"verliert.", NERVOES},
  {"3", RASEND},
  {"2", RASEND},
  {"1", RASEND},
  {"", STILL},
  {"Gewonnen.", TANZ},
  ENDE,
  {"Liebes Herz,", RUHIG},
  {"bitte etwas langsamer.", RASEND},
  {"Danke.", RUHIG},
  {"Noch langsamer.", SCHLAF},
  {"Nicht so langsam!", RASEND},
  ENDE,
  {"Ich war spazieren.", RUHIG},
  {"Ganz weit.", NERVOES},
  {"Bis zum Glas.", STILL},
  {"Und zurück.", RUHIG},
  {"Schöne Aussicht.", RUHIG},
  ENDE,
  {"Zieh hier an einem", RUHIG},
  {"Draht,", NERVOES},
  {"und dort bewegt sich", NERVOES},
  {"etwas.", STOLPERN},
  {"Wie bei Menschen.", RUHIG},
  ENDE,
  {"Kopf: Geh!", NERVOES},
  {"Herz: Bleib!", VERLIEBT},
  {"Kopf: Warum?", NERVOES},
  {"Herz:", STILL},
  {"Darum.", VERLIEBT},
  ENDE,
  {"Draußen regnet es.", RUHIG},
  {"Tropf.", STOLPERN},
  {"Tropf.", STOLPERN},
  {"Ich mag mein Glas.", RUHIG},
  {"Rost steht mir nicht.", TANZ},
  ENDE,
  {"Mach mal das Licht", RUHIG},
  {"aus.", STILL},
  {"", STILL},
  {"Siehst du?", AN},
  {"Ich leuchte selbst.", VERLIEBT},
  ENDE,
};
// ---------------------------------

#define LAENGE(a) (int)(sizeof(a) / sizeof(a[0]))
const int MAX_GESCHICHTEN = 1000;
uint16_t kapitel[MAX_GESCHICHTEN], figur[MAX_GESCHICHTEN], folge[MAX_GESCHICHTEN];
int nKapitel = 0, nFigur = 0;
int position = 0;             // erst alle Kapitel, dann alle Figur-Geschichten
uint32_t mischzahl = 1;

Satz alltag[6];
const Satz* satz = nullptr;   // aktueller Satz
const char* rest = "";        // noch nicht gezeigter Text dieses Satzes
bool imAlltag = false;
Herz stimmung = RUHIG;
unsigned long bildStart = 0, bildDauer = 0;

// ---------- Herz ----------
float puls(unsigned long t, unsigned long start, unsigned long laenge) {
  if (t < start || t >= start + laenge) return 0.0f;
  float x = float(t - start + 1) / float(laenge + 1);
  return x < 0.25f ? x / 0.25f : (1.0f - x) / 0.75f;
}

void licht(float h) {
  if (SELBSTBLINKEND) {
    digitalWrite(LED_PIN, h > 0.0f ? HIGH : LOW);
  } else {
    if (h > 1.0f) h = 1.0f;
    analogWrite(LED_PIN, int(h * h * 255.0f));
  }
}

int bpm() {
  switch (stimmung) {
    case SCHLAF:   return 38;
    case VERLIEBT: return 95;
    case NERVOES:  return 120;
    case RASEND:   return 150;
    case TANZ:     return 125;
    default:       return 62;
  }
}

void herz() {
  static unsigned long schlagStart = 0, naechstes = 0;
  static unsigned int nr = 0;
  static bool flacker = false;
  const unsigned long jetzt = millis();

  if (stimmung == STILL) { licht(0); return; }
  if (stimmung == AN)    { licht(1); return; }
  if (stimmung == FLACKERN) {
    if ((long)(jetzt - naechstes) >= 0) {
      flacker = !flacker;
      naechstes = jetzt + random(30, 220);
    }
    licht(flacker ? 1.0f : 0.0f);
    return;
  }

  const unsigned long periode = 60000UL / bpm();
  if (jetzt - schlagStart >= periode) { schlagStart = jetzt; nr++; }
  const unsigned long t = jetzt - schlagStart;

  const unsigned long grenze = periode * 28 / 100;
  const unsigned long lub = min(SELBSTBLINKEND ? 120UL : 220UL, grenze);
  const unsigned long dub = min(SELBSTBLINKEND ? 100UL : 260UL, grenze);
  const unsigned long dubStart = min(280UL, periode * 45 / 100);

  float h = puls(t, 0, lub);
  bool zweiter = true;
  if (stimmung == SCHLAF) { zweiter = false; h *= 0.7f; }
  if (stimmung == TANZ) zweiter = (nr % 4 == 3);
  if (stimmung == STOLPERN && nr % 3 == 2) { zweiter = false; h = 0; }
  if (zweiter) h += 0.6f * puls(t, dubStart, dub);
  licht(h);
}

// ---------- Display ----------
const int BREITE = 126;

void zentriert(const char* text, int y) {
  oled.setFont(u8g2_font_helvB14_tf);
  if ((int)oled.getUTF8Width(text) > BREITE) oled.setFont(u8g2_font_helvB10_tf);
  if ((int)oled.getUTF8Width(text) > BREITE) oled.setFont(u8g2_font_helvB08_tf);
  int x = (128 - (int)oled.getUTF8Width(text)) / 2;
  if (x < 0) x = 0;
  oled.drawUTF8(x, y, text);
}

void zeige(const char* a, const char* b) {
  oled.clearBuffer();
  if (b[0] == '\0') {
    zentriert(a, 39);
  } else {
    zentriert(a, 27);
    zentriert(b, 52);
  }
  oled.sendBuffer();
}

// Nimmt so viele Woerter aus "rest", wie in eine Displayzeile passen.
void holeZeile(char* ziel, size_t groesse) {
  ziel[0] = '\0';
  oled.setFont(u8g2_font_helvB14_tf);
  while (*rest) {
    while (*rest == ' ') rest++;
    size_t wort = strcspn(rest, " ");
    if (wort == 0) break;
    size_t alt = strlen(ziel);
    if (alt + wort + 2 > groesse) {
      if (alt == 0) rest += wort;   // unmoeglich langes Wort ueberspringen
      break;
    }
    if (alt) strcat(ziel, " ");
    strncat(ziel, rest, wort);
    if (alt && (int)oled.getUTF8Width(ziel) > BREITE) {
      ziel[alt] = '\0';
      break;
    }
    rest += wort;
  }
}

void bild() {
  char a[64], b[64];
  holeZeile(a, sizeof(a));
  holeZeile(b, sizeof(b));
  zeige(a, b);
  bildStart = millis();
  bildDauer = a[0] == '\0' ? 2500 : 1500 + 90UL * (strlen(a) + strlen(b));
}

// ---------- Reihenfolge und Speicher ----------
void mischen() {
  uint32_t z = mischzahl;
  for (int i = 0; i < nFigur; i++) folge[i] = i;
  for (int i = nFigur - 1; i > 0; i--) {
    z = z * 1664525UL + 1013904223UL;
    int j = (z >> 8) % (i + 1);
    uint16_t tmp = folge[i]; folge[i] = folge[j]; folge[j] = tmp;
  }
}

void laden() {
#if defined(ARDUINO_ARCH_ESP32)
  speicher.begin("adamak2", false);
  if (speicher.getInt("anzahl", 0) == nKapitel * 1000 + nFigur) {
    mischzahl = speicher.getUInt("misch", 1);
    position = speicher.getInt("pos", 0);
    mischen();
    return;
  }
#else
  randomSeed(analogRead(A0) ^ micros());
#endif
  mischzahl = random(1, 2147483647L);
  mischen();
}

void merken() {
#if defined(ARDUINO_ARCH_ESP32)
  speicher.putInt("anzahl", nKapitel * 1000 + nFigur);
  speicher.putUInt("misch", mischzahl);
  speicher.putInt("pos", position);
#endif
}

int zaehle(const Satz* t, int n, uint16_t* anfang) {
  int k = 0;
  bool neu = true;
  for (int i = 0; i < n; i++) {
    if (neu && k < MAX_GESCHICHTEN) anfang[k++] = i;
    neu = (t[i].text == nullptr);
  }
  return k;
}

// ---------- Ablauf ----------
void zeigeSatz() {
  if (satz->text == nullptr) {            // Geschichte zu Ende: Display dunkel
    stimmung = RUHIG;
    rest = "";
    zeige("", "");
    bildStart = millis();
    bildDauer = PAUSE_NACH_GESCHICHTE;
    return;
  }
  rest = satz->text;
  if (satz->herz == TITEL) {              // erst "Kapitel 7", dann der Titel
    char k[20];
    snprintf(k, sizeof(k), "Kapitel %d", position + 1);
    stimmung = RUHIG;
    zeige(k, "");
    bildStart = millis();
    bildDauer = 2000;
    return;
  }
  stimmung = satz->herz;
  bild();
}

void starteAlltag() {
  imAlltag = true;
  alltag[0] = ZEIT[random(0, LAENGE(ZEIT))];
  alltag[1] = DETAIL[random(0, LAENGE(DETAIL))];
  alltag[2] = EREIGNIS[random(0, LAENGE(EREIGNIS))];
  alltag[3] = GEFUEHL[random(0, LAENGE(GEFUEHL))];
  alltag[4] = SCHLUSS[random(0, LAENGE(SCHLUSS))];
  alltag[5] = Satz ENDE;
  satz = alltag;
  zeigeSatz();
}

void starteGeschichte() {
  imAlltag = false;
  if (position >= nKapitel + nFigur) {
    position = 0;
    mischzahl = random(1, 2147483647L);
    mischen();
  }
  merken();                               // nach dem Ausschalten geht es hier weiter
  if (position < nKapitel) satz = &ROMAN[kapitel[position]];
  else satz = &FIGUR[figur[folge[position - nKapitel]]];
  zeigeSatz();
}

void weiter() {
  if (*rest) { bild(); return; }          // Satz ist noch nicht fertig
  if (satz->text != nullptr) { satz++; zeigeSatz(); return; }
  if (!imAlltag && position < nKapitel) { position++; starteAlltag(); return; }
  if (!imAlltag) position++;
  starteGeschichte();
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  oled.setBusClock(400000);
  oled.begin();
  nKapitel = zaehle(ROMAN, LAENGE(ROMAN), kapitel);
  nFigur = zaehle(FIGUR, LAENGE(FIGUR), figur);
  laden();
  starteGeschichte();
}

void loop() {
  herz();  // laeuft staendig, ohne delay()
  if (millis() - bildStart >= bildDauer) weiter();
}
