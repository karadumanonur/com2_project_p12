#include <SoftwareSerial.h>

SoftwareSerial BTSerial(10, 11); 

const int pinBit0 = 2; 
const int pinBit1 = 3; 
const int pinBit2 = 4; 

void setup() {
  Serial.begin(9600);
  BTSerial.begin(38400); 
  
  pinMode(pinBit0, OUTPUT);
  pinMode(pinBit1, OUTPUT);
  pinMode(pinBit2, OUTPUT);
  
  Serial.println("SLAVE: 8 Custom Levels for Stability");
}

void loop() {
  if (BTSerial.available() > 0) {
    String data = BTSerial.readStringUntil('\n');
    int raw = data.toInt();

    int level = 0;
    
    if (raw < 20)       level = 0; 
    else if (raw < 45)  level = 1; 
    else if (raw < 85)  level = 2;
    else if (raw < 110) level = 3;
    else if (raw < 140) level = 4; 
    else if (raw < 180) level = 5; 
    else if (raw < 250) level = 6; 
    else                level = 7; 

    Serial.print("Raw: ");
    Serial.print(raw);
    Serial.print(" -> Level: ");
    Serial.println(level);

    if (level & 1) digitalWrite(pinBit0, HIGH); else digitalWrite(pinBit0, LOW);
    if (level & 2) digitalWrite(pinBit1, HIGH); else digitalWrite(pinBit1, LOW);
    if (level & 4) digitalWrite(pinBit2, HIGH); else digitalWrite(pinBit2, LOW);
  }
}
