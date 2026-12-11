#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;


unsigned long lastLoopTime = 0;
unsigned long lastPrintTime = 0;

const int hallPin = 4;
const int pwmPin = 23;

const int pwmFreq = 20000;
const int pwmResolution = 10;
const int pwmMax = 1023;

const float targetADC = 2450;
const float baseDuty = 9;
const float maxDuty = 28.0;

const float Kp = 0.03;
float KdUp = 0.013;
float KdDown = 0.013;
float Ki = 0.01f;

float integral = 0.0f;
const float integralLimit = 1.0f;

float previousADC = 0;
float filteredDerivative = 0;
unsigned long previousTime = 0;


const float maxCurrent = 1;
const float tooCloseADC = 0;
const float tooFarADC = 4000;
const float upperLimitADC = 2300;

bool fault = false;

void setMagnetDuty(float duty){

duty = constrain(duty, 0.0, 100.0);

int pwmValue = round((duty/100.0)*pwmMax);

ledcWrite(pwmPin, pwmValue);
}

float readHall() {

  const int samples = 50;
  long total = 0;

  for(int i = 0; i < samples; i++){
    total += analogRead(hallPin);
  }

  return total / (float)samples;
}


void setup() {
  Serial.begin(115200);

  ledcAttach(pwmPin, pwmFreq, pwmResolution);

  setMagnetDuty(0);

  Wire.begin(21, 22);

  if (!ina219.begin()) {
    Serial.println("INA219 not found");

    while(1) {
      setMagnetDuty(0);
      delay(20);
    }
  }
  Serial.println("INA219 Connected");
  Serial.println("System Ready");
}

void loop() {
  // put your main code here, to run repeatedly:

  unsigned long now = micros();

  if (lastLoopTime != 0){
    unsigned long loopTime = now - lastLoopTime;

    if (millis() - lastPrintTime >= 500) {
      Serial.print("Loop Time: ");
      Serial.print(loopTime);
      Serial.print( " us | Frequency: ");
      Serial.print(1000000.0 / loopTime);
      Serial.println(" Hz");

      lastPrintTime = millis();
    }
  }

  lastLoopTime = now;
  
  float hall = readHall();

  float currentA = ina219.getCurrent_mA() / 1000.0;

  if (currentA > maxCurrent){

    fault = true;

    Serial.println("OVERCURRENT - MAGNET SHUT DOWN");
  }

  if (hall <= tooCloseADC) {
    fault = true;

    Serial.println("Magnet too close - shutdown");
  }

   if (hall >= tooFarADC) {
    fault = true;

    Serial.println("Magnet too far - shutdown");
  }

  if (fault) {
    setMagnetDuty(0);

    Serial.print("FAULT | Sensor: ");
    Serial.print(hall);

    Serial.print(" | Current: ");
    Serial.println(currentA, 3);

    delay(400);
    return;
  }

  float error = hall - targetADC;


  float dt = (now - previousTime) / 1000000.0f;

  float derivative = 0;

  if (dt > 0.005f && dt < 0.05f){
      float derivative = (hall - previousADC)/ dt;
  }



  filteredDerivative =
    0.7f * filteredDerivative + 0.3f * derivative;
  
  float KdActive;

  if (filteredDerivative < 0){
    KdActive = KdUp;
  }
  else{
    KdActive = KdDown;
  }

  integral += error * dt;

  float iTerm = Ki * integral;

  iTerm = constrain(iTerm,  -integralLimit, integralLimit);

  if (Ki > 0.0f) {
    integral = iTerm / Ki;
  }


  float duty = baseDuty
   + (Kp * error)
   + (KdActive *filteredDerivative)
   + iTerm;
  
  if (hall <= upperLimitADC){
    duty = 0.0f;

  }





  duty = constrain(duty, 0.0, maxDuty);

  previousADC = hall;
  previousTime = now;


  setMagnetDuty(duty);

  Serial.print("Sensor: ");
  Serial.print(hall);

  Serial.print(" | Current: ");
  Serial.print(currentA, 3);

  Serial.print(" A | Duty: ");
  Serial.print(duty, 1);

  Serial.println("%");

  delay(1);
} 
