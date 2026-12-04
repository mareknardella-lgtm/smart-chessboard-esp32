# Changelog

Tutte le modifiche rilevanti a questo progetto saranno documentate in questo file.

Il formato è basato su [Keep a Changelog](https://keepachangelog.com/it/1.1.0/) e il progetto adotta il [Semantic Versioning](https://semver.org/lang/it/).

## [Unreleased]

- Script Python (`python-chess`) per bridge BLE/USB verso Lichess Board API, Chess.com e analisi locale con Stockfish.

## [0.1.0] - 2026-12-04

### Added

- Firmware iniziale ESP32 (`firmware/ScacchieraESP32/ScacchieraESP32.ino`) con scansione matrice 8×8 (Reed Switch + diodi 1N4148), debounce 45 ms, display OLED 128×64 I2C (`0x3C`), buzzer e pulsante reset.
- Supporto connettività doppia: USB Seriale (`115200` baud) e BLE Nordic UART Service (`SmartChessboard_ESP32`).
- Configurazione PlatformIO (`firmware/platformio.ini`) e compatibilità Arduino IDE.
- Documentazione tecnica completa (`README.md`, `docs/WIRING.md`, `docs/PROTOCOL.md`) e schema progettuale (`docs/schema_progetto.png`).
- Workflow CI GitHub Actions per la compilazione automatica del firmware ESP32 con PlatformIO.
- Licenza MIT, template per Issue/PR e linee guida per i contributi.
