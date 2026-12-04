# Protocollo di Comunicazione (Seriale & BLE)

Il firmware `ScacchieraESP32.ino` espone esattamente lo stesso protocollo testuale orientato alle righe su due canali contemporaneamente: **USB Seriale** e **Bluetooth Low Energy (BLE)**.

---

## 1. Livelli di Trasporto

### USB Seriale
- **Baud rate:** `115200` (`8N1`)
- **Terminatore:** `\n` (`Serial.println()` in uscita, `Serial.readStringUntil('\n')` in ingresso, con `.trim()`).

### Bluetooth Low Energy (BLE — Nordic UART Service)
- **Nome dispositivo pubblicizzato:** `SmartChessboard_ESP32`
- **Service UUID:** `6E400001-B5A3-F393-E0A9-E50E24DCCA9E`
- **RX Characteristic (`WRITE` — PC/App → ESP32):** `6E400002-B5A3-F393-E0A9-E50E24DCCA9E`
- **TX Characteristic (`NOTIFY` — ESP32 → PC/App):** `6E400003-B5A3-F393-E0A9-E50E24DCCA9E` (con descrittore `BLE2902`)

---

## 2. Mappatura Coordinate e Debounce

- Le coordinate vengono convertite in notazione algebrica standard:
  - Colonne `c = 0..7` → `'a'..'h'` (`'a' + c`)
  - Righe `r = 0..7` → `'1'..'8'` (`'1' + r`)
- Debounce software per ogni casella: **`45 ms`** (`DEBOUNCE_MS = 45`).

---

## 3. Messaggi in Uscita (`ESP32 → PC / App`)

Ogni evento viene stampato su `Serial` e, se un client BLE è connesso, inviato anche come notifica sulla caratteristica TX.

| Messaggio | Quando viene emesso | Esempio | Note |
| :--- | :--- | :--- | :--- |
| `UP:<casa>` | Un pezzo viene sollevato da `<casa>` | `UP:e2` | Imposta `liftedSquare = "<casa>"` sul firmware |
| `DN:<casa>` | Un pezzo viene appoggiato su `<casa>` | `DN:e4` | Emesso sempre prima dell'eventuale `MOVE:` |
| `MOVE:<da><a>` | Un pezzo viene appoggiato su una casella diversa da `liftedSquare` | `MOVE:e2e4` | Azzerato `liftedSquare` dopo l'invio |
| `RESET` | Viene premuto il pulsante collegato a `GPIO 36` | `RESET` | Azzera `liftedSquare`, pausa anti-rimbalzo `400 ms` |

> **Nota per l'integrazione Python (`python-chess`):**
> Il firmware gestisce `MOVE:<da><a>` per le mosse semplici (sollevamento + appoggio). Per **catture**, **arrocco**, **en passant** e **promozioni**, il client Python lato PC deve utilizzare il flusso completo di eventi `UP:<casa>` e `DN:<casa>` confrontandolo con lo stato logico della scacchiera (`python-chess`).

---

## 4. Messaggi in Ingresso (`PC / App → ESP32`)

Inviando una stringa non vuota via Seriale (terminata da `\n`) oppure scrivendola sulla caratteristica BLE RX (`6E400002-...`):

- Il testo viene mostrato sull'OLED sotto l'intestazione **`Mossa Avversario:`** (in font dimensione 2).
- Il buzzer emette un feedback acustico:
  - Da **BLE RX**: doppio tono `1800 Hz (80 ms)` + `2400 Hz (80 ms)`.
  - Da **USB Seriale**: tono singolo `2200 Hz (100 ms)`.

Esempi tipici di stringhe inviabili:
- `e7e5` oppure `e7->e5`
- `e8g8` (arrocco)
- `e7e8q` (promozione)

---

## 5. Esempio di Sessione

```text
# Il giocatore muove da e2 a e4:
ESP32 -> PC: UP:e2
ESP32 -> PC: DN:e4
ESP32 -> PC: MOVE:e2e4

# Il client Python (es. Lichess / Stockfish) invia la risposta avversaria:
PC -> ESP32: e7e5

# Il giocatore preme il pulsante Reset:
ESP32 -> PC: RESET
```

---

## 6. Tabella Feedback Buzzer e OLED

| Evento | Buzzer | OLED (Riga stato / Testo grande) |
| :--- | :--- | :--- |
| Avvio completato | `2000 Hz` (120 ms) | `Pronta!` / `Muovi...` |
| Connessione BLE | `2500 Hz` (100 ms) | `Connesso!` / ultima mossa |
| Disconnessione BLE | — | `Disconnesso` / ultima mossa |
| Pezzo sollevato (`UP`) | `1500 Hz` (40 ms) | `Sollevato:` / `<casa> -> ?` |
| Mossa completata (`MOVE`) | `2500 Hz` (70 ms) | `Tua mossa:` / `<da>-><a_casa>` |
| Pezzo riposizionato sulla stessa casa | — | `Riposizionato:` / `<casa>` |
| Mossa avversario (BLE / Seriale) | `1800+2400 Hz` / `2200 Hz` | `Mossa Avversario:` / `<cmd>` |
| Reset (`BUTTON_PIN`) | `1200 Hz` (200 ms) | `Partita:` / `RESET` |
