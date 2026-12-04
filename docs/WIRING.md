# Guida al Cablaggio Hardware (Wiring)

Questa guida descrive nel dettaglio i collegamenti elettrici della **Smart Chessboard ESP32**, la polarità dei diodi anti-ghosting nella matrice 8×8, le resistenze di pull-up obbligatorie e gli accorgimenti meccanici.

---

## 1. Pinout ESP32

### Periferiche

| Periferica | Segnale | GPIO ESP32 | Configurazione Firmware | Note |
| :--- | :--- | :---: | :--- | :--- |
| **Display OLED 1" 128×64** | `SDA` | `21` | `Wire.begin(21, 22)` | Indirizzo I2C `0x3C`, alimentazione `3.3V` |
| **Display OLED 1" 128×64** | `SCL` | `22` | `Wire.begin(21, 22)` | Indirizzo I2C `0x3C` |
| **Buzzer** | `+` / Segnale | `15` | `OUTPUT` (`tone()`) | Negativo verso `GND` |
| **Pulsante Reset** | Ingresso | `36` | `INPUT` (attivo `LOW`) | **Obbligatorio pull-up esterno 10 kΩ verso 3.3V**; altro polo a `GND` |

### Matrice 8×8 — Righe (`ROW_PINS`, `OUTPUT`)

Le 8 righe corrispondono alle traverse `1`–`8` della scacchiera (`'1' + r`). A riposo tutte le righe sono tenute `HIGH`; durante la scansione il firmware porta una riga alla volta a `LOW` per 50 µs.

| Traversa | Indice Firmware | GPIO ESP32 | Modalità |
| :---: | :--- | :---: | :--- |
| **Riga 1** | `ROW_PINS[0]` | `13` | `OUTPUT` |
| **Riga 2** | `ROW_PINS[1]` | `14` | `OUTPUT` |
| **Riga 3** | `ROW_PINS[2]` | `27` | `OUTPUT` |
| **Riga 4** | `ROW_PINS[3]` | `26` | `OUTPUT` |
| **Riga 5** | `ROW_PINS[4]` | `25` | `OUTPUT` |
| **Riga 6** | `ROW_PINS[5]` | `33` | `OUTPUT` |
| **Riga 7** | `ROW_PINS[6]` | `32` | `OUTPUT` |
| **Riga 8** | `ROW_PINS[7]` | `4` | `OUTPUT` |

### Matrice 8×8 — Colonne (`COL_PINS`, `INPUT`)

Le 8 colonne corrispondono alle colonne `a`–`h` della scacchiera (`'a' + c`). Il firmware legge `LOW` quando il magnete chiude il Reed Switch sulla riga attualmente attiva (`LOW`).

| Colonna | Indice Firmware | GPIO ESP32 | Modalità | Pull-up |
| :---: | :--- | :---: | :--- | :--- |
| **a** | `COL_PINS[0]` | `16` | `INPUT_PULLUP` | Interno ESP32 |
| **b** | `COL_PINS[1]` | `17` | `INPUT_PULLUP` | Interno ESP32 |
| **c** | `COL_PINS[2]` | `18` | `INPUT_PULLUP` | Interno ESP32 |
| **d** | `COL_PINS[3]` | `19` | `INPUT_PULLUP` | Interno ESP32 |
| **e** | `COL_PINS[4]` | `23` | `INPUT_PULLUP` | Interno ESP32 |
| **f** | `COL_PINS[5]` | `5` | `INPUT_PULLUP` | Interno ESP32 |
| **g** | `COL_PINS[6]` | `34` | `INPUT` | **Esterno 10 kΩ verso 3.3V** |
| **h** | `COL_PINS[7]` | `35` | `INPUT` | **Esterno 10 kΩ verso 3.3V** |

---

## 2. Schema di ogni Casella e Polarità Diodi 1N4148

In una matrice 8×8 con molti pezzi presenti contemporaneamente sulla scacchiera (32 a inizio partita), **ogni singolo Reed Switch deve avere in serie un diodo 1N4148** per evitare percorsi di ritorno (*ghosting*).

Poiché il firmware scansiona portando le righe a `LOW` e leggendo le colonne tenute a `HIGH` dai pull-up, il diodo deve permettere alla corrente di scorrere dalla **Colonna (`HIGH`)** verso la **Riga (`LOW`)**:

```text
COL (Pull-up 3.3V) ────[ Reed Switch 2x14mm ]────▷|──── ROW (Active LOW)
                                                Anodo   Catodo
                                                       (banda nera)
```

- **Anodo** (lato senza banda): collegato al Reed Switch / verso la **Colonna**.
- **Catodo** (lato con **banda nera**): collegato al bus di **Riga**.

> **Attenzione:** invertendo il verso del diodo la matrice non rileverà alcun pezzo su quella casella.

---

## 3. Resistenze di Pull-up Esterne Obbligatorie (`GPIO 34, 35, 36`)

Sull'ESP32 i pin **GPIO 34, 35, 36 e 39** sono **solo ingresso (*input-only*)** e **non dispongono di resistenze di pull-up/pull-down interne**.

Per questo motivo il firmware configura `COL_PINS[6]` (GPIO 34), `COL_PINS[7]` (GPIO 35) e `BUTTON_PIN` (GPIO 36) come `INPUT` semplice. È **obbligatorio** collegare **3 resistenze da 10 kΩ** tra ciascuno di questi pin e la linea **3.3V**:

```text
        3.3V
         │
       [10 kΩ]
         │
GPIO ────┴────► verso Matrice (Col g / Col h) oppure Pulsante Reset → GND
```

Senza queste 3 resistenze i pin restano flottanti e generano letture casuali o falsi `RESET`.

---

## 4. Accorgimenti Meccanici e Alimentazione

- **Cerniera della scacchiera pieghevole:** usa **filo in silicone 28 AWG** per attraversare la cerniera tra le due metà della scacchiera (molto più resistente alle piegature ripetute rispetto ai cavi rigidi o PVC standard).
- **Magneti sotto i pezzi:** inserisci un magnete al neodimio **5×2 mm** alla base di ogni pezzo. Come indicato nello schema in [`docs/schema_progetto.png`](schema_progetto.png), posizionare una **rondella in ferro sopra il magnete** concentra il flusso magnetico verso il basso e migliora la stabilità, coprendo poi la base con **feltro**.
- **Isolamento matrice:** fissa Reed Switch e diodi con colla a caldo o cianoacrilato e separa gli incroci tra righe e colonne con **nastro Kapton** o nastro isolante; proteggi il fondo con **gomma EVA**.
- **Alimentazione portatile (opzionale):** puoi alimentare l'ESP32 tramite USB oppure con una batteria **LiPo 3.7V** gestita da un modulo di ricarica **TP4056**.
