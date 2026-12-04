# Smart Chessboard ESP32

[![Build ESP32 Firmware](https://github.com/mareknardella-lgtm/smart-chessboard-esp32/actions/workflows/build-firmware.yml/badge.svg)](https://github.com/mareknardella-lgtm/smart-chessboard-esp32/actions/workflows/build-firmware.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/MCU-ESP32-red.svg)](https://www.espressif.com/en/products/socs/esp32)
[![Framework](https://img.shields.io/badge/Framework-Arduino%20%7C%20PlatformIO-orange.svg)](firmware/platformio.ini)
[![Connectivity](https://img.shields.io/badge/Connectivity-BLE%20%7C%20USB%20Serial-informational.svg)](docs/PROTOCOL.md)

Scacchiera magnetica **8×8** basata su **ESP32** con matrice di **Reed Switch + diodi 1N4148** (anti-ghosting), connettività **Bluetooth Low Energy (BLE)** e **USB Seriale**, display **OLED 1" (128×64 I2C)**, **buzzer** per feedback acustico, pulsante di reset e predisposizione per integrazione Python (`python-chess`) con **Lichess** (Board API), **Chess.com** (emulazione BLE) e analisi con **Stockfish**.

> **Indice:** [Architettura](#architettura-del-sistema) · [Schema del Progetto](#schema-del-progetto) · [Struttura Repository](#struttura-del-repository) · [Componenti (BOM)](#componenti-bom) · [Pinout ESP32](#pinout-esp32) · [Compilazione](#compilazione-e-caricamento) · [Test Seriale & BLE](#test-rapido-seriale-e-ble) · [Roadmap](#roadmap)

---

## Caratteristiche Principali

- **Rilevamento matrice 8×8 anti-ghosting:** scansione attiva a righe (`LOW`) con 64 Reed Switch e 64 diodi `1N4148` e debounce software configurato a `45 ms`.
- **Doppio canale BLE + USB Seriale:** invia eventi `UP:<casa>`, `DN:<casa>`, `MOVE:<da><a>` e `RESET` contemporaneamente su Seriale (`115200` baud) e BLE Nordic UART Service (`SmartChessboard_ESP32`).
- **Display OLED 1" (`128×64`, I2C `0x3C`):** mostra lo stato della connessione BLE, la casa sollevata, la tua ultima mossa e la mossa ricevuta dall'avversario.
- **Feedback acustico e reset rapido:** buzzer integrato con toni distinti per connessione, sollevamento, mossa, ricezione avversario e reset partita via pulsante fisico.

---

## Architettura del Sistema

```mermaid
flowchart LR
    Board["Scacchiera 8x8 (Reed Switch + Diodi 1N4148)"] --> ESP["ESP32 (Scansione + Debounce + OLED + Buzzer)"]
    ESP -->|"BLE NUS / USB Serial (115200)"| PC["PC (Python + python-chess: catture, arrocco, promozioni)"]
    PC --> Lichess["Lichess (Board API)"]
    PC --> ChessCom["Chess.com (Emulazione BLE)"]
    PC --> Stockfish["Analisi Stockfish"]
```

---

## Schema del Progetto

![Schema del progetto Smart Chessboard ESP32](docs/schema_progetto.png)

---

## Struttura del Repository

```text
smart-chessboard-esp32/
├── .github/
│   ├── ISSUE_TEMPLATE/         # Template per Bug Report e Feature Request
│   ├── PULL_REQUEST_TEMPLATE.md
│   └── workflows/
│       └── build-firmware.yml  # CI GitHub Actions (build PlatformIO esp32dev)
├── docs/
│   ├── PROTOCOL.md             # Specifiche protocollo Seriale & BLE (NUS)
│   ├── WIRING.md               # Guida cablaggio, polarità diodi 1N4148 e pull-up
│   └── schema_progetto.png     # Schema progettuale e architettura
├── firmware/
│   ├── ScacchieraESP32/
│   │   └── ScacchieraESP32.ino # Sketch principale Arduino/PlatformIO
│   └── platformio.ini          # Configurazione PlatformIO per esp32dev
├── CHANGELOG.md
├── CONTRIBUTING.md
├── LICENSE                     # Licenza MIT
└── README.md
```

---

## Componenti (BOM)

| Quantità | Componente | Note |
| :---: | :--- | :--- |
| 1 | **ESP32 DevKit** | Microcontrollore principale (C++ / BLE / USB Seriale) |
| 1 | **Display OLED 1" 128×64 I2C** | Controller SSD1306, indirizzo I2C `0x3C` (stato BLE, mosse e promozioni) |
| 1 | **Buzzer** | Feedback acustico per connessione, sollevamento/posizionamento, mosse e reset |
| 1 | **Pulsante tattile** | Tasto di reset partita (collegato a GPIO 36, attivo `LOW`) |
| 70–80 | **Reed Switch 2×14 mm N/O** | Interruttori magnetici normalmente aperti (64 per la matrice 8×8 + scorta) |
| 100 | **Diodi 1N4148** | 1 diodo in serie a ogni Reed Switch per evitare ghosting nella matrice 8×8 |
| 40–50 | **Magneti al neodimio 5×2 mm** | Da inserire sotto i pezzi (consigliata rondella in ferro sopra il magnete per stabilità e campo verso il basso) |
| 3 | **Resistenze 10 kΩ** | Pull-up esterne verso 3.3V **obbligatorie** per GPIO 34, GPIO 35 e GPIO 36 (input-only senza pull-up interno) |
| q.b. | **Filo in silicone 28 AWG** | Flessibile, ideale per attraversare la cerniera della scacchiera pieghevole |
| q.b. | **Basetta millefori + pin header** | Cablaggio ordinato di ESP32, resistenze di pull-up e connettori matrice |
| q.b. | **Stagno per saldatura** | Saldatura matrice Reed Switch, diodi e cablaggi |
| q.b. | **Nastro isolante / Kapton** | Isolamento elettrico della matrice e degli incroci |
| q.b. | **Colla a caldo + cianoacrilato + feltro** | Fissaggio Reed Switch, magneti sotto i pezzi e rivestimento base |
| q.b. | **Gomma EVA** | Fondo e protezione inferiore della scacchiera |
| 1 *(opz.)* | **Batteria LiPo 3.7V + modulo TP4056** | Alimentazione portatile ricaricabile via USB |

---

## Pinout ESP32

Ricavato direttamente da [`firmware/ScacchieraESP32/ScacchieraESP32.ino`](firmware/ScacchieraESP32/ScacchieraESP32.ino). Per la polarità dei diodi `1N4148` e lo schema dei pull-up esterni consulta [`docs/WIRING.md`](docs/WIRING.md).

### Periferiche

| Periferica | Pin / Parametro | GPIO ESP32 | Note |
| :--- | :--- | :---: | :--- |
| **OLED I2C (`0x3C`)** | `SDA` | `21` | `Wire.begin(21, 22)` |
| **OLED I2C (`0x3C`)** | `SCL` | `22` | `Wire.begin(21, 22)` |
| **Buzzer** | Segnale | `15` | `OUTPUT` (`tone()`) |
| **Pulsante Reset** | Ingresso | `36` | `INPUT` — **richiede pull-up esterno 10 kΩ** verso 3.3V (attivo `LOW`) |

### Matrice 8×8 (Righe e Colonne)

| Riga (`1`–`8`) | Indice `ROW_PINS` | GPIO | Modalità | | Colonna (`a`–`h`) | Indice `COL_PINS` | GPIO | Modalità |
| :---: | :--- | :---: | :--- | :---: | :---: | :--- | :---: | :--- |
| **Riga 1** | `ROW_PINS[0]` | `13` | `OUTPUT` | | **Colonna a** | `COL_PINS[0]` | `16` | `INPUT_PULLUP` |
| **Riga 2** | `ROW_PINS[1]` | `14` | `OUTPUT` | | **Colonna b** | `COL_PINS[1]` | `17` | `INPUT_PULLUP` |
| **Riga 3** | `ROW_PINS[2]` | `27` | `OUTPUT` | | **Colonna c** | `COL_PINS[2]` | `18` | `INPUT_PULLUP` |
| **Riga 4** | `ROW_PINS[3]` | `26` | `OUTPUT` | | **Colonna d** | `COL_PINS[3]` | `19` | `INPUT_PULLUP` |
| **Riga 5** | `ROW_PINS[4]` | `25` | `OUTPUT` | | **Colonna e** | `COL_PINS[4]` | `23` | `INPUT_PULLUP` |
| **Riga 6** | `ROW_PINS[5]` | `33` | `OUTPUT` | | **Colonna f** | `COL_PINS[5]` | `5` | `INPUT_PULLUP` |
| **Riga 7** | `ROW_PINS[6]` | `32` | `OUTPUT` | | **Colonna g** | `COL_PINS[6]` | `34` | `INPUT` (**pull-up 10 kΩ**) |
| **Riga 8** | `ROW_PINS[7]` | `4` | `OUTPUT` | | **Colonna h** | `COL_PINS[7]` | `35` | `INPUT` (**pull-up 10 kΩ**) |

---

## Compilazione e Caricamento

### Opzione 1: PlatformIO (consigliata)

Il file [`firmware/platformio.ini`](firmware/platformio.ini) punta già a `src_dir = ScacchieraESP32` e gestisce automaticamente le librerie `Adafruit SSD1306`, `Adafruit GFX Library` e `Adafruit BusIO`:

```bash
# Compila il firmware
pio run -d firmware

# Compila e carica su ESP32
pio run -d firmware -t upload

# Apri il monitor seriale a 115200 baud
pio device monitor -d firmware -b 115200
```

### Opzione 2: Arduino IDE

1. Installa il supporto schede **esp32 by Espressif Systems** dal *Gestore Schede*.
2. Installa dal *Gestore Librerie*: `Adafruit SSD1306`, `Adafruit GFX Library` e `Adafruit BusIO`.
3. Apri [`firmware/ScacchieraESP32/ScacchieraESP32.ino`](firmware/ScacchieraESP32/ScacchieraESP32.ino).
4. Seleziona la scheda **ESP32 Dev Module** e la porta COM corretta, quindi compila e carica.

---

## Test Rapido (Seriale e BLE)

Per i dettagli completi sul formato dei messaggi vedi [`docs/PROTOCOL.md`](docs/PROTOCOL.md).

- **USB Seriale (`115200` baud):**
  - Eventi in uscita: `UP:<casa>`, `DN:<casa>`, `MOVE:<da><a_casa>`, `RESET`.
  - Simulazione mossa avversario: invia una stringa terminata da `\n` (es. `e7e5`) per visualizzarla sull'OLED con segnale acustico.
- **BLE (`SmartChessboard_ESP32` — Nordic UART Service):**
  - **Service UUID:** `6E400001-B5A3-F393-E0A9-E50E24DCCA9E`
  - **TX (Notify, ESP32 → PC/App):** `6E400003-B5A3-F393-E0A9-E50E24DCCA9E`
  - **RX (Write, PC/App → ESP32):** `6E400002-B5A3-F393-E0A9-E50E24DCCA9E`
  - Testabile da smartphone con **nRF Connect** o da PC con Python (`bleak`).

---

## Roadmap

- [x] Firmware ESP32 matrice 8×8 con debounce, OLED, buzzer e pulsante reset
- [x] Comunicazione bidirezionale BLE (NUS) e USB Seriale
- [x] Documentazione hardware, protocollo e CI automatica PlatformIO
- [ ] Client Python (`python-chess`) con gestione completa di catture, arrocco, en passant e promozioni
- [ ] Integrazione **Lichess** (Board API) e **Chess.com** (emulazione BLE)
- [ ] Analisi partita locale in tempo reale con **Stockfish**

---

## Contribuire

I contributi sono benvenuti! Leggi [`CONTRIBUTING.md`](CONTRIBUTING.md) prima di aprire una Issue o una Pull Request.

## Licenza

Distribuito sotto licenza **MIT**. Vedi [`LICENSE`](LICENSE) per i dettagli.
