#include <Arduino.h>
const int led = 9;
const int T1 = A5;
const int T2 = A3;
const int Q1 = 3;
const int Q2 = 5;


const int nAvg = 10;
const float factor = 3.3/1024*100;
int tempVal;


float readDeg(int channel){
  float val = 0;
  for(int i = 0;i<=nAvg;i++){ 
    val += analogRead(channel)*factor-50;
  }
  return val/nAvg;
}

void setHeater(int pin, float value){
  if (value<0) value=0;
  if (value>100) value=100;
  int pwm = (int)value*255/100;
  analogWrite(pin, pwm);
  analogWrite(led, pwm);
}

void setup() {

  pinMode(Q1, OUTPUT);
  pinMode(Q2, OUTPUT);  
  pinMode(led, OUTPUT);

  Serial.begin(115200);
  analogReference(EXTERNAL);

  delay(100);
}

void loop() {
  if(Serial.available()){
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if(cmd=="T1"){
      float T1Val = readDeg(T1);
      Serial.println(T1Val);
    } else if(cmd=="T2"){
      float T2Val = readDeg(T2);
      Serial.println(T2Val); 
    } else if(cmd.startsWith("Q1 ")){
      int val = cmd.substring(3).toInt(); 
      setHeater(Q1, val);
    } else if(cmd.startsWith("Q2 ")){
      int val = cmd.substring(3).toInt(); 
      setHeater(Q2, val);     
    } else {
      Serial.println("Command error");
    }
  }
}