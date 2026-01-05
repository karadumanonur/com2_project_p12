#include <SoftwareSerial.h>

SoftwareSerial BTSerial(10, 11); 

const int micPin = A0; 
const int sampleWindow = 50;
unsigned int sample;

void setup() {
  Serial.begin(9600);  
  BTSerial.begin(9600); 
  Serial.println("Enter AT commands:");
  pinMode(micPin, INPUT);
}

void loop() {
  unsigned long startMillis = millis();
  unsigned int signalMax = 0;
  unsigned int signalMin = 1024;

  while (millis() - startMillis < sampleWindow) {
    sample = analogRead(micPin);
    if (sample < 1024) {
      if (sample > signalMax) {
        signalMax = sample;
      }
      else if (sample < signalMin) {
        signalMin = sample;
      }
    }
  }

  int peakToPeak = signalMax - signalMin;  

  if (peakToPeak < 25) {
    peakToPeak = 0;
  }
  
  int outputLevel = map(peakToPeak, 25, 500, 0, 7); 
  outputLevel = constrain(outputLevel, 0, 7);

  Serial.print("Ham_Genlik:");
  Serial.print(peakToPeak);
  Serial.print(" ");
  Serial.print("Ses_Seviyesi_x10:"); 
  Serial.println(outputLevel * 10);
  if (BTSerial.available())
    Serial.write(BTSerial.read());

  if (Serial.available())
    BTSerial.write(Serial.read());

  BTSerial.println(peakToPeak); 
}
