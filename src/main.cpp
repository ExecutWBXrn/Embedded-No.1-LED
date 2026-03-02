#include <Arduino.h>

#define LED2 2
#define LED4 4
#define LED5 5
#define LED18 18
#define LED19 19
#define LED21 21

static int a[] = {LED2, LED4, LED5, LED18, LED19, LED21};

void setup() {
  Serial.begin(115200);
  for(int i = 0, s = sizeof(a) / sizeof(a[0]); i < s; i++ ){
    pinMode(a[i], OUTPUT);
  }
}

void loop() {
  for(int i = 0, s = sizeof(a) / sizeof(a[0]); i < s; i++ ){
    digitalWrite(a[i], HIGH);
    delay(100);
  }
  for(int i = 0, s = sizeof(a) / sizeof(a[0]); i < s; i++ ){
    delay(100);
    digitalWrite(a[i], LOW);
  }
}
