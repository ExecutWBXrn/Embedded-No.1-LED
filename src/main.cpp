#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

#define LED2 2
#define LED4 4
#define LED5 5
#define LED18 18
#define LED19 19
#define LED21 21

#define SERVICE_UUID "ec3c6c24-965a-4326-8597-1071f1672d1d"
#define CHARACTERISTIC_UUID "5dd46ba2-4887-4c4d-abde-403718340ff7"

static int a[] = {LED2, LED4, LED5, LED18, LED19, LED21};

bool isBlinking = false;

short mode = 1;

short dummyint = 0;

class MyCallbacks: public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *characteristic) {
    uint8_t* rawData = characteristic->getData();

    size_t lenght = characteristic->getLength();

    if(lenght > 0){
      uint8_t firstByte = rawData[0];
      if(firstByte == 1){
        isBlinking = true;
      } else if (firstByte == 0) {
        isBlinking = false;
      } else if(firstByte == 2) {
        mode = 1;
      } else if(firstByte == 3) {
        mode = 2;
      } else if(firstByte == 4) {
        mode = 3;
      }
    }

  }
};

class MyServerCallbacks: public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) {
    isBlinking = false;
    mode = 1;
    dummyint = 0;
  };

  void onDisconnect(BLEServer* pServer) {
    isBlinking = false;
    mode = 1;
    dummyint = 0;
    pServer->getAdvertising()->start();
  }
};

void mode1(){
  for(int i = 0, s = sizeof(a) / sizeof(a[0]); i < s; i++ ){
    if(!isBlinking) break;
    digitalWrite(a[i], HIGH);
    delay(100);
  }
  for(int i = 0, s = sizeof(a) / sizeof(a[0]); i < s; i++ ){
    if(!isBlinking) break;
    digitalWrite(a[i], LOW);
    delay(100);
  }
}

void mode2(){
  for(int i = 0, s = sizeof(a) / sizeof(a[0]); i < s; i++){
    if((i+dummyint)%2 == 0){
      digitalWrite(a[i], HIGH);
    } else {
      digitalWrite(a[i], LOW);
    }
  }
  delay(500);
}

void mode3(){
  for(int i = 0, s = sizeof(a) / sizeof(a[0]); i < s; i++){
    if(dummyint == 0){
      if(i<s/2){
      digitalWrite(a[i], HIGH);
    } else {
      digitalWrite(a[i], LOW);
    }
    } else {
      if(i>=s/2){
      digitalWrite(a[i], HIGH);
    } else {
      digitalWrite(a[i], LOW);
    }
    }
  }
  delay(300);
}

void setup() {
  Serial.begin(115200);

  BLEDevice::init("ESP32 LED");

  BLEServer *bServer = BLEDevice::createServer();

  bServer->setCallbacks(new MyServerCallbacks);

  BLEService *bService = bServer->createService(SERVICE_UUID);

  BLECharacteristic *bChar = bService->createCharacteristic(CHARACTERISTIC_UUID, BLECharacteristic::PROPERTY_WRITE);

  bChar->setCallbacks(new MyCallbacks);

  bService->start();

  BLEAdvertising *ads = BLEDevice::getAdvertising();
  ads->addServiceUUID(SERVICE_UUID);
  ads->setScanResponse(true);
  ads->start();

  for(int i = 0, s = sizeof(a) / sizeof(a[0]); i < s; i++ ){
    pinMode(a[i], OUTPUT);
  }
}

void loop() {
  if(isBlinking){
    if(mode == 1){
      mode1();
    } else if (mode == 2) {
      mode2();
    } else {
      mode3();
    }
    if(dummyint == 0){
    dummyint = 1;
  } else {
    dummyint = 0;
  }
  } else {
    for(int i = 0, s = sizeof(a) / sizeof(a[0]); i < s; i++ ){
    digitalWrite(a[i], LOW);
  }
  }
}
