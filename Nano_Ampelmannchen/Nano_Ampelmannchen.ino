

#include <Arduino_LSM6DS3.h>
#define GREEN 3
#define RED 2

float x, y, z, T;
int degreesX = 0;
int degreesY = 0;
int idx = 0, n_max = 24;
float jolt[25];
float move_threshold = 200;

void lights_moving(int moving_state){
  if (moving_state == 1 ) {
    digitalWrite(PIN_LED,HIGH);
    digitalWrite(RED,LOW);
    digitalWrite(GREEN,HIGH);
  }
  else {
    digitalWrite(PIN_LED,LOW);
    digitalWrite(RED,HIGH);
    digitalWrite(GREEN,LOW);
  }
  return;
}

int get_moving_state(){
  int move_state = 0, count = 0;
  for (int i=0; i<= n_max; i++){
    if(jolt[i] > move_threshold) count++;
  }
  if (count >= 3) move_state =1;
  return move_state;
}

void update_jolt_array(float new_jolt){
  jolt[idx] = new_jolt;
  idx++;
  if (idx > n_max) idx = 0;
}


float get_instantaneous_gyro_jolt(void){
  if (IMU.gyroscopeAvailable()) {
    IMU.readGyroscope(x, y, z);
  }
  return x*x + y*y + z*z;
}

void setup() {
  Serial.begin(9600);
  //while (!Serial);
  Serial.println("Started");

  if (!IMU.begin()) {
    Serial.println("Failed to initialize IMU!");
    while (1);
  }
  pinMode(PIN_LED, OUTPUT);
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  digitalWrite(PIN_LED,LOW);
  digitalWrite(RED,LOW);
  digitalWrite(GREEN,LOW);
}
 

void loop() {
  float jolt = 0;
  for (int i = 0; i<25; i++){
  jolt = get_instantaneous_gyro_jolt();
  update_jolt_array(jolt);
  delay(20);
  }
  //Serial.println(jolt);
  lights_moving(get_moving_state());
  delay(20);
}