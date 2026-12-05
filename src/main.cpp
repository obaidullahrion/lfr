
#include <Arduino.h>


const int led = LED_BUILTIN;

const int ir_right = 11;
const int ir_left = 12;

const int enb = 5; 
const int ena = 6;
const int in1 = 7;
const int in2 = 8; 
const int in3 = 9; 
const int in4 = 10;

const int speed = 180;

const int turning_speed = 120;

const int safe_speed = constrain(speed, 0, 255);
const int turn_speed = constrain(turning_speed, 0, 255);



void stopmotors();
void moveforward();
void turn_left();
void turn_right();




void setup() {
  pinMode(led, OUTPUT);
  pinMode(ir_right, INPUT);
  pinMode(ir_left, INPUT);

  pinMode(ena, OUTPUT);
  pinMode(enb, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  digitalWrite(led, LOW);  //led thing 
  stopmotors();

}


void loop() { 

  int raw_right = digitalRead(ir_right);
  int raw_left = digitalRead(ir_left);
  if (raw_left == LOW && raw_right == LOW) {
    moveforward();
  }

  else if(raw_left == HIGH && raw_right == LOW){
    turn_left();
  }

  else if(raw_left == LOW && raw_right == HIGH){
    turn_right();
  }

  else{
    stopmotors();
  }
  delay(20);


}





void stopmotors(){
  analogWrite(ena, 0);
  analogWrite(enb, 0);

  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);


}

void moveforward(){



  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(ena, safe_speed);

  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enb, safe_speed);

}


void turn_left(){
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(ena, turn_speed);

  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(enb, turn_speed);


}


void turn_right(){
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(enb, turn_speed);

    digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  analogWrite(ena, turn_speed);

}