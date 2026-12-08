# Voice-based smart door lock

**ENGR 132 Transforming Ideas into Innovations II · Fall 2022 · American University of the Middle East (AUM), Kuwait**

## The problem

Children walking into a company fitness centre disturb members and can get hurt on heavy machines. The centre needed a lock that lets adults in and keeps young children out, without keys or cards.

## The idea

Children's voices sit at a higher pitch than adults'. An Arduino listens through a sound sensor, estimates the dominant frequency of the voice, and only turns a servo to open the bolt when the pitch falls in the adult range.

## How it works

1. The LM393 sound sensor captures the voice in front of the door.
2. The Arduino samples the signal (128 samples at 2048 Hz), runs an FFT and takes the strongest frequency as the voice pitch.
3. If the frequency is in the adult range (about 85–250 Hz), the servo rotates 0° → 180° to slide the bolt open, waits 5 s, then locks again.
4. Children's voices (about 255–400 Hz) and frequencies outside the range leave the servo at 0°, so the door stays locked.

## Hardware

| Part | Part number | Type |
|---|---|---|
| Arduino Uno R3 | – | Controller |
| Sound sensor | LM393 | Analog input |
| Servo motor | S51 | Digital output |
| Breadboard, wires, 9 V battery | – | – |

## Software and tools

Arduino IDE (C++), [arduinoFFT](https://github.com/kosme/arduinoFFT) 1.x, `Servo`.

## How to run it

1. Install **arduinoFFT version 1.x** from the Library Manager (version 2 changed the API).
2. Open `src/voice_door_lock/voice_door_lock.ino`, select **Arduino Uno** and upload.
3. Connect the sound sensor's analog output to **A0** and the servo signal to **pin 9**.
4. Open the Serial Monitor at 115200 baud to see the detected peak frequency.

The sketch takes 128 samples at 2048 Hz, applies a Hamming window and FFT, and uses `MajorPeak` as the voice pitch.

## Results

A working wooden-frame prototype (see below) that opens for adult voices and stays locked for children's voices.

![Prototype](images/prototype.jpeg)

## Figures

**Wiring: sound sensor to A0, servo to pin 9**

![Wiring: sound sensor to A0, servo to pin 9](images/wiring-diagram.jpg)

**Control flowchart**

![Control flowchart](images/flowchart.jpg)

## Team

- Reemas AlSubaiei
- Farah AlHayek
- Dhuha AlShammari

Instructor: Dr. Ahmed Amer

## What's in this repo

| Path | What it is |
|---|---|
| `src/voice_door_lock/voice_door_lock.ino` | Arduino sketch |
| `docs/report.pdf` | Project report: problem, design, constraints, standards, flowchart |
| `docs/poster.pdf` | Project poster |
| `images/` | Photos, plots, diagrams and screenshots |

## License

Code is under the [MIT License](LICENSE). Reports, slides and figures in `docs/`, `circuits/` and `images/` are under [CC BY 4.0](docs/LICENSE).

Student ID numbers have been removed from the published reports, slides and figures.

---
Part of [Farah AlHayek's portfolio](https://hayooka.github.io/#coursework).
