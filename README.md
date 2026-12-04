# Smart Chessboard ESP32

Scacchiera magnetica **8×8** basata su **ESP32** con matrice di **Reed Switch + diodi 1N4148** (anti-ghosting), connettività **BLE (Bluetooth Low Energy)** e **USB Seriale**, display **OLED 1" (128×64 I2C)**, **buzzer** per feedback acustico, pulsante di reset e predisposizione per l'integrazione Python (`python-chess`) con **Lichess** (Board API), **Chess.com** (emulazione BLE) e analisi con **Stockfish**.

---

## Schema del Progetto

![Schema del progetto Smart Chessboard ESP32](docs/schema_progetto.png)

---

## Componenti (BOM)

| Quantità | Componente | Note |
| :---: | :--- | :--- |
| 1 | **ESP32 DevKit** | Microcontrollore principale (C++ / BLE / USB Seriale) |
| 1 | **Display OLED 1" 128×64 I2C** | Controller SSD1306, indirizzo I2C `0x3C` (mostra stato BLE, mosse e promozioni) |
| 1 | **Buzzer** | Feedback acustico per connessione BLE, sollevamento/posizionamento pezzi, mosse avversario e reset |
| 1 | **Pulsante tattile** | Tasto di reset partita (collegato a GPIO 36, attivo `LOW`) |
| 70–80 | **Reed Switch 2×14 mm N/O** | Interruttori magnetici normalmente aperti (64 per la matrice 8×8 + scorta) |
| 100 | **Diodi 1N4148** | 1 diodo in serie a ogni Reed Switch per evitare ghosting nella matrice 8×8 |
| 40–50 | **Magneti al neodimio 5×2 mm** | Da inserire sotto i pezzi (consigliata rondella in ferro sopra il magnete per stabilità e campo verso il basso) |
| 3 | **Resistenze 10 kΩ** | Pull-up esterne verso 3.3V obbligatorie per GPIO 34, GPIO 35 e GPIO 36 (input-only senza pull-up interno) |
| q.b. | **Filo in silicone 28 AWG** | Flessibile, ideale per il passaggio attraverso la cerniera della scacchiera pieghevole |
| q.b. | **Basetta millefori + pin header** | Per cablaggio ordinato di ESP32, resistenze di pull-up e connettori matrice |
| q.b. | **Stagno per saldatura** | Saldatura matrice Reed Switch, diodi e cablaggi |
| q.b. | **Nastro isolante / Kapton** | Isolamento elettrico della matrice e dei collegamenti |
| q.b. | **Colla a caldo + cianoacrilato + feltro** | Fissaggio Reed Switch, magneti sotto i pezzi e rivestimento base pezzi |
| q.b. | **Gomma EVA** | Fondo/protezione della scacchiera |
| 1 *(opz.)* | **Batteria LiPo 3.7V + modulo TP4056** | Alimentazione a batteria ricaricabile via USB |

---

## Pinout ESP32

Ricavato direttamente da [`firmware/ScacchieraESP32/ScacchieraESP32.ino`](firmware/ScacchieraESP32/ScacchieraESP32.ino).

### Periferiche

| Periferica | Pin / Parametro | GPIO ESP32 | Note |
| :--- | :--- | :---: | :--- |
| **OLED I2C (`0x3C`)** | `SDA` | `21` | `Wire.begin(21, 22)` |
| **OLED I2C (`0x3C`)** | `SCL` | `22` | `Wire.begin(21, 22)` |
| **Buzzer** | Segnale | `15` | `OUTPUT` (`tone()`) |
| **Pulsante Reset** | Ingresso | `36` | `INPUT` — **richiede pull-up esterno 10 kΩ** verso 3.3V (attivo `LOW`) |

### Matrice 8×8 (Righe e Colonne)

Le 8 righe (`1`–`8`) sono configurate come `OUTPUT` e scansionate portando una riga alla volta a `LOW`. Le 8 colonne (`a`–`h`) leggono lo stato dei Reed Switch (attivo `LOW`, debounce software `45 ms`).

| Riga (Scacchiera) | Indice `ROW_PINS` | GPIO ESP32 | Modalità |
| :---: | :---: | :---: | :--- |
| **Riga 1** | `ROW_PINS[0]` | `13` | `OUTPUT` |
| **Riga 2** | `ROW_PINS[1]` | `14` | `OUTPUT` |
| **Riga 3** | `ROW_PINS[2]` | `27` | `OUTPUT` |
| **Riga 4** | `ROW_PINS[3]` | `26` | `OUTPUT` |
| **Riga 5** | `ROW_PINS[4]` | `25` | `OUTPUT` |
| **Riga 6** | `ROW_PINS[5]` | `33` | `OUTPUT` |
| **Riga 7** | `ROW_PINS[6]` | `32` | `OUTPUT` |
| **Riga 8** | `ROW_PINS[7]` | `4` | `OUTPUT` |

| Colonna (Scacchiera) | Indice `COL_PINS` | GPIO ESP32 | Modalità |
| :---: | :---: | :---: | :--- |
| **Colonna a** | `COL_PINS[0]` | `16` | `INPUT_PULLUP` |
| **Colonna b** | `COL_PINS[1]` | `17` | `INPUT_PULLUP` |
| **Colonna c** | `COL_PINS[2]` | `18` | `INPUT_PULLUP` |
| **Colonna d** | `COL_PINS[3]` | `19` | `INPUT_PULLUP` |
| **Colonna e** | `COL_PINS[4]` | `23` | `INPUT_PULLUP` |
| **Colonna f** | `COL_PINS[5]` | `5` | `INPUT_PULLUP` |
| **Colonna g** | `COL_PINS[6]` | `34` | `INPUT` (**richiede pull-up esterno 10 kΩ** verso 3.3V) |
| **Colonna h** | `COL_PINS[7]` | `35` | `INPUT` (**richiede pull-up esterno 10 kΩ** verso 3.3V) |

---

## Compilazione e Caricamento

### Opzione 1: Arduino IDE

1. Installa il supporto schede **esp32 by Espressif Systems** dal *Gestore Schede*.
2. Installa dal *Gestore Librerie* le librerie:
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
   - `Adafruit BusIO`
3. Apri il file `firmware/ScacchieraESP32/ScacchieraESP32.ino`.
4. Seleziona la scheda **ESP32 Dev Module** e la porta COM corretta, quindi compila e carica.

### Opzione 2: PlatformIO

Il file di configurazione è già pronto in [`firmware/platformio.ini`](firmware/platformio.ini) con le dipendenze `Adafruit SSD1306`, `Adafruit GFX Library` e `Adafruit BusIO`.

> **Nota sulla struttura cartelle:** PlatformIO cerca di default i sorgenti in `src/`. Per compilare direttamente lo sketch presente in `firmware/ScacchieraESP32/ScacchieraESP32.ino`, aggiungi a `firmware/platformio.ini`:
> ```ini
> [platformio]
> src_dir = ScacchieraESP32
> ```
> oppure copia `ScacchieraESP32.ino` in `firmware/src/main.cpp`, poi esegui dalla cartella `firmware/`:
> ```bash
> pio run -t upload
> pio device monitor -b 115200
> ```

---

## Test Rapido (Seriale e BLE)

### Test via USB Seriale (`115200` baud)

Apri il Monitor Seriale a **115200 baud**:

- **Eventi inviati dall'ESP32:**
  - `UP:<casa>` — pezzo sollevato (es. `UP:e2`)
  - `DN:<casa>` — pezzo appoggiato (es. `DN:e4`)
  - `MOVE:<da><a_casa>` — mossa completata (es. `MOVE:e2e4`)
  - `RESET` — pressione del pulsante di reset
- **Comandi ricevuti dall'ESP32:**
  - Invia una stringa terminata da `\n` (es. `e7e5`) per simulare una mossa dell'avversario: l'ESP32 emetterà un beep e mostrerà `Mossa Avversario:` + `e7e5` sul display OLED.

### Test via BLE (Bluetooth Low Energy)

L'ESP32 espone un servizio **Nordic UART Service (NUS)** con nome dispositivo **`SmartChessboard_ESP32`**:

- **Service UUID:** `6E400001-B5A3-F393-E0A9-E50E24DCCA9E`
- **TX Characteristic (Notify — eventi scacchiera → PC/App):** `6E400003-B5A3-F393-E0A9-E50E24DCCA9E`
- **RX Characteristic (Write — mosse avversario → ESP32):** `6E400002-B5A3-F393-E0A9-E50E24DCCA9E`

Puoi testare facilmente la connessione con **nRF Connect** (smartphone) oppure da PC con Python usando la libreria `bleak`, attivando le notifiche sulla caratteristica TX e scrivendo una mossa (es. `e7e5`) sulla caratteristica RX.
