#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int ROW_PINS[8] = {13, 14, 27, 26, 25, 33, 32, 4};
const int COL_PINS[8] = {16, 17, 18, 19, 23, 5, 34, 35};
const int BUZZER_PIN  = 15;
const int BUTTON_PIN  = 36;

#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

BLECharacteristic *pTxCharacteristic;
bool deviceConnected = false;

bool boardState[8][8];
bool lastReading[8][8];
unsigned long lastDebounce[8][8];
const unsigned long DEBOUNCE_MS = 45;

String liftedSquare = "";
String lastMoveDisplay = "Pronto";

void beep(int freq, int durationMs) {
  tone(BUZZER_PIN, freq, durationMs);
}

String coordToAlgebraic(int r, int c) {
  char file = 'a' + c;
  char rank = '1' + r;
  return String(file) + String(rank);
}

void updateOLED(String statusLine, String mainText) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(deviceConnected ? "BLE: Connesso" : "BLE: In attesa...");
  display.drawLine(0, 11, 128, 11, SSD1306_WHITE);
  display.setCursor(0, 18);
  display.print(statusLine);
  display.setTextSize(2);
  display.setCursor(0, 36);
  display.print(mainText);
  display.display();
}

void sendData(String msg) {
  Serial.println(msg);
  if (deviceConnected) {
    pTxCharacteristic->setValue(msg.c_str());
    pTxCharacteristic->notify();
  }
}

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) {
    deviceConnected = true;
    beep(2500, 100);
    updateOLED("Connesso!", lastMoveDisplay);
  }
  void onDisconnect(BLEServer* pServer) {
    deviceConnected = false;
    BLEDevice::startAdvertising();
    updateOLED("Disconnesso", lastMoveDisplay);
  }
};

class MyCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    String rxValue = pCharacteristic->getValue().c_str();
    rxValue.trim();
    if (rxValue.length() > 0) {
      lastMoveDisplay = rxValue;
      beep(1800, 80);
      delay(90);
      beep(2400, 80);
      updateOLED("Mossa Avversario:", rxValue);
    }
  }
};

void setup() {
  Serial.begin(115200);
  for (int r = 0; r < 8; r++) {
    pinMode(ROW_PINS[r], OUTPUT);
    digitalWrite(ROW_PINS[r], HIGH);
  }
  for (int c = 0; c < 8; c++) {
    if (c < 6) {
      pinMode(COL_PINS[c], INPUT_PULLUP);
    } else {
      pinMode(COL_PINS[c], INPUT);
    }
  }
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);

  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      boardState[r][c] = false;
      lastReading[r][c] = false;
      lastDebounce[r][c] = 0;
    }
  }

  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Errore OLED: controlla i collegamenti SDA/SCL!");
  } else {
    updateOLED("Smart Chessboard", "Avvio...");
  }

  BLEDevice::init("SmartChessboard_ESP32");
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());
  BLEService *pService = pServer->createService(SERVICE_UUID);
  pTxCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID_TX, BLECharacteristic::PROPERTY_NOTIFY
  );
  pTxCharacteristic->addDescriptor(new BLE2902());
  BLECharacteristic *pRxCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID_RX, BLECharacteristic::PROPERTY_WRITE
  );
  pRxCharacteristic->setCallbacks(new MyCallbacks());
  pService->start();
  BLEDevice::getAdvertising()->start();

  beep(2000, 120);
  updateOLED("Pronta!", "Muovi...");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.length() > 0) {
      lastMoveDisplay = cmd;
      beep(2200, 100);
      updateOLED("Mossa Avversario:", cmd);
    }
  }

  if (digitalRead(BUTTON_PIN) == LOW) {
    liftedSquare = "";
    sendData("RESET");
    beep(1200, 200);
    updateOLED("Partita:", "RESET");
    delay(400);
  }

  for (int r = 0; r < 8; r++) {
    digitalWrite(ROW_PINS[r], LOW);
    delayMicroseconds(50);
    for (int c = 0; c < 8; c++) {
      bool reading = (digitalRead(COL_PINS[c]) == LOW);
      if (reading != lastReading[r][c]) {
        lastDebounce[r][c] = millis();
        lastReading[r][c] = reading;
      }
      if ((millis() - lastDebounce[r][c]) > DEBOUNCE_MS) {
        if (reading != boardState[r][c]) {
          boardState[r][c] = reading;
          String sq = coordToAlgebraic(r, c);
          if (!reading) {
            liftedSquare = sq;
            sendData("UP:" + sq);
            beep(1500, 40);
            updateOLED("Sollevato:", sq + " -> ?");
          } else {
            sendData("DN:" + sq);
            if (liftedSquare != "" && liftedSquare != sq) {
              String move = liftedSquare + sq;
              lastMoveDisplay = liftedSquare + "->" + sq;
              sendData("MOVE:" + move);
              beep(2500, 70);
              updateOLED("Tua mossa:", lastMoveDisplay);
              liftedSquare = "";
            } else {
              liftedSquare = "";
              updateOLED("Riposizionato:", sq);
            }
          }
        }
      }
    }
    digitalWrite(ROW_PINS[r], HIGH);
  }
}
