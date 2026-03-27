//MIDI通信用ライブラリ
#include <Arduino.h>
#include <MIDI.h>

//モニタ用ライブラリ
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

//モニタ設定
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

//Picoシリアル設定(TX=GP0,RX=GP1) 
MIDI_CREATE_INSTANCE(HardwareSerial, Serial1, MIDI_IN);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
int ChNote[4] = {-1,-1,-1,-1};

const char* noteNames[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

String getNoteName(int midiNote) {
  if (midiNote < 0 || midiNote > 127) return "---"; // 範囲外

  int octave = (midiNote / 12) - 1; // オクターブ計算
  int noteIndex = midiNote % 12;    // 音名決定

  // 音名とオクターブ結合
  return String(noteNames[noteIndex]) + String(octave);
}

void setup() {
  //モニタと通信速度合わせ

  Serial1.setRX(1);
  Serial1.setTX(0);

  //チャンネル監視
  MIDI_IN.begin(MIDI_CHANNEL_OMNI);
  // スルー
  MIDI_IN.turnThruOff();

  //Arduinoと通信速度合わせ
  Serial1.begin(115200); 
  
  // コールバック
  MIDI_IN.setHandleNoteOn(handleNoteOn);
  MIDI_IN.setHandleNoteOff(handleNoteOff);

  //モニタ初期設定
  Wire.setSDA(4);  //SDA
  Wire.setSCL(5);  // SCL
  Wire.begin();
  display.setTextSize(1);

  //モニタ未接続時は実行停止
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306:0 allocation failed"));
    for (;;);
  }

  display.setTextColor(SSD1306_WHITE);
  display.clearDisplay();
  display.setCursor(0,0);
  display.println("WAITING MIDI...");
  display.display();
}

void loop() {
  MIDI_IN.read();
}

// ノートON受信時
void handleNoteOn(byte channel, byte note, byte velocity) {
  if (channel >= 1 && channel <= 4) ChNote[channel - 1] = note;
  display.clearDisplay();
  
  display.setCursor(0, 0);
  display.println("CH : 1");
  display.setCursor(0, 8);
  display.print("NOTE : ");
  display.println(getNoteName(ChNote[0]));
  display.println();

  display.setCursor(0, 16);
  display.println("CH : 2");
  display.setCursor(0, 24);
  display.print("NOTE : ");
  display.println(getNoteName(ChNote[1]));

  display.setCursor(0, 32);
  display.print("CH : 3");
  display.setCursor(0, 40);
  display.print("NOTE : ");
  display.println(getNoteName(ChNote[2]));

  display.setCursor(0, 48);
  display.print("CH : 4");
  display.setCursor(0, 56);
  display.print("NOTE : ");
  display.println(getNoteName(ChNote[3]));

  display.display();
}

// ノートOFF受信時
void handleNoteOff(byte channel, byte note, byte velocity) {
}