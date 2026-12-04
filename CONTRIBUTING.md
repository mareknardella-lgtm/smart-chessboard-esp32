# Contribuire a Smart Chessboard ESP32

Grazie per l'interesse nel migliorare **Smart Chessboard ESP32**! Ogni contributo su firmware, documentazione hardware, script Python o segnalazioni di bug è benvenuto.

## Come contribuire

1. **Segnala un bug o proponi un'idea:** apri una *Issue* utilizzando i template in `.github/ISSUE_TEMPLATE/` descrivendo chiaramente il contesto (hardware, versione firmware, log seriale o BLE).
2. **Proponi una modifica (Pull Request):**
   - Esegui il fork del repository e crea un branch dedicato a partire da `main` (es. `feat/python-lichess-bridge` oppure `fix/ble-reconnect`).
   - Mantieni le modifiche mirate e coerenti con lo stile del progetto.
   - Se modifichi il firmware o `platformio.ini`, verifica la compilazione locale con PlatformIO (`pio run -d firmware`) o Arduino IDE e assicurati che la CI GitHub Actions passi.
   - Se aggiungi o modifichi pin, comandi o dipendenze, aggiorna di conseguenza `README.md`, `docs/WIRING.md` o `docs/PROTOCOL.md`.
   - Apri una Pull Request verso `main` compilando la checklist proposta.

## Convenzioni per i commit

Ti consigliamo di usare prefissi chiari in stile *Conventional Commits*:
- `feat:` nuova funzionalità (es. `feat: add python-chess lichess bridge`)
- `fix:` correzione bug (es. `fix: handle ble disconnect cleanly`)
- `docs:` aggiornamenti a README o guide in `docs/`
- `chore:` manutenzione, CI, configurazione
