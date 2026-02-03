Parking Sistem sa Rampom i Ultrazvučnim Senzorima

Ovaj projekat koristi Arduino za kontrolu rampe parkinga, LED indikatora i praćenje slobodnih parking mesta koristeći ultrazvučne senzore. Sistem detektuje kada vozilo ulazi ili izlazi i automatski ažurira broj slobodnih mesta.

Funkcionalnosti

Kontrola servo rampe (otvaranje i zatvaranje)

LED indikatori:

Crvena LED: rampa zatvorena / nema ulaska

Zelena LED: rampa otvorena / vozilo prolazi

Detekcija vozila pomoću dva ultrazvučna senzora

Brojanje slobodnih parking mesta

Početni broj mesta: 100

Vozilo ulaskom smanjuje broj mesta za 1

Vozilo izlaskom povećava broj mesta za 1

Serial ispis trenutnog broja slobodnih mesta

Korišćene komponente

Arduino UNO

Servo motor (za rampu)

2x Ultrazvučni senzora (HC-SR04)

2x LED diode (crvena i zelena)

Otpornici: 220Ω ili 330Ω za LED diode

Jumper kablovi i protoboard

Povezivanje

Senzor 1 (izlaz):

TRIG -> pin 2

ECHO -> pin 3

Senzor 2 (ulaz):

TRIG -> pin 4

ECHO -> pin 5

Servo motor -> pin 9

LED diode:

Crvena LED -> pin 11

Zelena LED -> pin 12

Napomena: LED diode povežite preko otpornika da ne bi pregorele.

Softver

Arduino IDE

Servo biblioteka (ugrađena u Arduino IDE)

Rad sistema

Kada vozilo detektuje ulazni senzor, rampa se podiže i zelena LED svetli.

Kada vozilo detektuje izlazni senzor, rampa se takođe podiže.

Kada vozilo potpuno prođe, rampa se spušta, crvena LED svetli, a broj slobodnih mesta se ažurira.

Broj slobodnih mesta se prikazuje na Serial monitoru.

Primer izlaza na Serial monitoru
Sistem spreman!
Slobodnih mesta: 100
Vozilo ušlo. Slobodnih mesta: 99
Vozilo izašlo. Slobodnih mesta: 100

Kod

Ceo kod se nalazi u parking.ino fajlu (priložen).
