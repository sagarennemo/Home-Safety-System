
#include "TFT_eSPI.h"
TFT_eSPI tft;

int loudness;
int speakerPin = D6;
int loudnessPin = A0;
int motionPin = D5;
int flamePin = D8;
//int redLedPin = D7;

void setup() {

  tft.begin();
  tft.setRotation(3); 
  tft.fillScreen(TFT_BLACK);

  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  pinMode(speakerPin, OUTPUT);
// pinMode(redLedPin, OUTPUT);
  pinMode(motionPin, INPUT);
  pinMode(WIO_BUZZER, OUTPUT);
  pinMode(flamePin, INPUT);
}

void loop() {
  loudness = analogRead(loudnessPin);  
  int motion = digitalRead(motionPin);
  int flame = digitalRead(flamePin);
  
  //printing on terminal
  tft.fillRect(20, 50, 200, 30, TFT_BLACK); 
  tft.setCursor(20, 50);
  tft.print("Loudness: ");
  tft.print(loudness);

  tft.setCursor(20,80);
  tft.print("Motion: ");
  tft.print(motion);

  tft.setCursor(20,140);
  tft.print("Flame: ");
  tft.print(flame);

//trigger for alarm/speaker on
  if((motion == HIGH) || (loudness >= 900) || (flame == HIGH)){
    tone(speakerPin, 2200);
    delay(50);
    tone(speakerPin, 800);
    delay(50);
//trigger for warning/wio buzzer on
  } else if (loudness >= 200 ) {
    analogWrite(WIO_BUZZER, 128);
    delay(1000);
    analogWrite(WIO_BUZZER, 0);
    delay(1000);
  } else {
    noTone(speakerPin);
    //digitalWrite(redLedPin, LOW);
  }

  delay(50);
}