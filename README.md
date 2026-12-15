# Morse Code Encoder & Decoder

A C-based bidirectional Morse code translator and documentation of an undergraduate microcontroller communication prototype developed at VIT in June 2020 (CSE2006: Microprocessors and Microcontrollers).

## Features

- Encode English letters, digits and supported punctuation into International Morse code.
- Decode space-separated Morse symbols, with / representing a word boundary.
- Case-insensitive text input; decoded letters are uppercase.
- Documented breadboard prototype with keypad, LCD, LEDs and audible output.

## Hardware architecture

The original report describes an AT89C51 (8051-family) design with a 16×2 LCD, keypad switches, piezo buzzer, LEDs, regulated 5 V supply and 12 MHz oscillator.

```mermaid
flowchart LR
    K[Keypad] --> M[Microcontroller]
    M --> L[16x2 LCD]
    M --> B[Piezo buzzer]
    M --> D[Status LEDs]
    P[5 V supply] --> M
```

| Interface | Documented connection |
|---|---|
| Keypad | P1.0–P1.7 |
| LCD data | P2.0–P2.7 |
| LCD control | P0.0–P0.2 |
| Status LEDs | P0.3–P0.6 |
| Buzzer driver | P0.7 |

The report describes 500 ms dots and 1500 ms dashes. These are historical prototype settings, not a measured performance guarantee. See pages 4–8 of the [original report](18BCE2199_MICRO_PROJECT.pdf) for circuit, block and PCB diagrams.

**Scope:** The included C programs run on a desktop terminal; they are not deployable Arduino or 8051 firmware. The report also refers to PIC and Mega32 devices, so the exact final hardware platform requires confirmation.

## Prototype

![Breadboard prototype, top view](media/MICRO%20J1.jpg)

![Breadboard prototype, side view](media/MICRO%20J2.jpg)

## Build and run

Requires a C11 compiler and Make. Python 3 is required for the integration tests.

```sh
git clone https://github.com/Kartikay77/MORSE-CODE-ENCODER.git
cd MORSE-CODE-ENCODER
make
./encoder
./decoder
make test
```

Example encoder input: `HELLO WORLD`

Output: `.... . .-.. .-.. --- / .-- --- .-. .-.. -..`

Example decoder input: `... --- ...`

Output: `SOS`

## Implementation

Both executables share one lookup table. The encoder normalizes ASCII lowercase letters and emits one token per character; the decoder resolves tokens against the same table. A single slash token separates words; the decoder also accepts the legacy double-slash sentence separator. Invalid input is reported to standard error with a nonzero exit status. Lines exceeding the fixed input buffer are rejected rather than silently truncated.

| File | Purpose |
|---|---|
| `morse.h` | Shared symbol table and line input helper |
| `micro MORSE CODE ENCODER.c` | Encoder CLI |
| `micro MORSE CODE DECODER.c` | Decoder CLI |
| `tests/test_morse.py` | End-to-end regression tests |
| `Makefile` | Build, test and clean targets |
| `media/` | Historical screenshots and hardware photos |
| [Project report](18BCE2199_MICRO_PROJECT.pdf) | Original academic documentation |

## Limitations and future work

The CLI does not generate physical signals or decode microphone input. The original report describes timing and memory constraints; hardware measurements have not been independently reproduced. Future extensions could include timer-driven firmware, adjustable audio signaling and an interactive web demo.

## Academic team

Kartikay Gupta, Prakhar Dungarwal, Yash Raj Singh and Agnim Chakraborty, under the guidance of Prof. Nallakaruppan M. K., Vellore Institute of Technology.

See the original report for references and historical results. No new open-source license is asserted for the team project.
