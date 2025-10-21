#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C screen(U8G2_R0);

const int buttonUp = 2;
const int buttonDown = 3;
const int buzzerPin = 7;

const char* channels[] = {"Zen9a", "Ga3da", "#Thegill","#Bulky"};
const int numofCha = 4;
int currentChannel = 0;
#define NOTE_C4  262
#define NOTE_E4  330
#define NOTE_G4  392
#define NOTE_C5  523
int melody[] = { NOTE_C4, NOTE_E4, NOTE_G4, NOTE_C5 };

int durations[] = { 600, 600, 1200, 2600 };  
void setup() {
  pinMode(buttonUp, INPUT_PULLUP);
  pinMode(buttonDown, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);

  screen.begin();
  screen.clearBuffer();
  screen.setFont(u8g2_font_Born2bSportyV2_tr);
  screen.drawStr(20,20,"Welcome To");
  screen.drawStr(0,40,"University and");
  screen.drawStr(30,60,"STUUUFFF");
  screen.sendBuffer();

  for (int i = 0; i < 4; i++) {
    tone(buzzerPin, melody[i], durations[i]);
    delay(durations[i] * 1.1); 
  }
}

void loop() {
  
  screen.clearBuffer();

  for (int i = 0; i < numofCha; i++) {
    if (i == currentChannel) {
      screen.setFont(u8g2_font_6x13O_tf);
      screen.drawStr(5, 15 + i * 15, ">");
      screen.drawStr(20, 15 + i * 15, channels[i]);
    } else {
      screen.setFont(u8g2_font_6x10_tf);
      screen.drawStr(20, 15 + i * 15, channels[i]);
    }
  }
  screen.sendBuffer();

 
  if (digitalRead(buttonUp) == LOW) {
    currentChannel--;
    if (currentChannel < 0) currentChannel = numofCha - 1;
    tone(buzzerPin, 1200, 100);  
    delay(150); 
  }

  if (digitalRead(buttonDown) == LOW) {
    currentChannel++;
    if (currentChannel >= numofCha) currentChannel = 0; 
    tone(buzzerPin, 800, 100);   
    delay(150);
  }
}
