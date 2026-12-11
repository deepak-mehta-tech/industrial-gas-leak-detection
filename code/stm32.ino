#include <DHT.h>
#include <HardwareSerial.h>
#include <math.h>

HardwareSerial Serial1(PA10, PA9);

#define MQ2_PIN_1 PA1
#define MQ2_PIN_2 PA0
#define MQ4_PIN_1 PA6
#define MQ4_PIN_2 PA7

#define LED_1 PB12
#define LED_2 PB13
#define LED_3 PB14

#define BUZZER PA15
#define DHTPIN PA8
#define DHTTYPE DHT22
#define RELAY_PIN PC14

const float RL_1 = 0.994;
const float RL_2 = 0.984;
const float RL_3 = 0.950;
const float RL_4 = 0.951;

const float Ro_1 = 7.51;
const float Ro_2 = 2.37;
const float Ro_3 = 1.95;
const float Ro_4 = 2.13;

const float Vcc_1 = 5.0;
const float Vcc_2 = 5.0;
const float Vcc_3 = 5.0;
const float Vcc_4 = 5.0;

const float a = -2.1978;
const float b = 2.7810;
const float c = -2.9545;
const float d = 3.0000;

float ppm_1 = 0, ppm_2 = 0;
float ppm_3 = 0, ppm_4 = 0;

float mq2_ppm = 0;
float mq4_ppm = 0;

float temp = 0;
float hum = 0;

bool buzzerActive = false;

DHT dht(DHTPIN, DHTTYPE);

enum AlertType {
  NONE,
  ALERT1,
  ALERT2,
  ALERT3
};

AlertType currentAlert = NONE;

void readMQ2_1();
void readMQ2_2();
void readMQ4_1();
void readMQ4_2();
void readDHT22();

void alert1_step();
void alert2_step();
void alert3_step();

void sendSensorDataToNodeMCU();

void setup() {
  Serial1.begin(9600);
  delay(500);

  pinMode(BUZZER, OUTPUT);
  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);
  pinMode(LED_3, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  dht.begin();
}

void loop() {
  readMQ2_1();
  readMQ2_2();
  readMQ4_1();
  readMQ4_2();
  readDHT22();

  mq2_ppm = (ppm_1 + ppm_2) / 2;
  mq4_ppm = (ppm_3 + ppm_4) / 2;

  AlertType newAlert = NONE;

  if (mq2_ppm > 50) {
    digitalWrite(LED_1, HIGH);

    if (mq2_ppm > 80) {
      newAlert = ALERT1;
      digitalWrite(RELAY_PIN, LOW);
    } else {
      newAlert = NONE;
      digitalWrite(RELAY_PIN, HIGH);
    }
  }
  else if (mq4_ppm > 60) {
    digitalWrite(LED_2, HIGH);

    if (mq4_ppm > 90) {
      newAlert = ALERT2;
      digitalWrite(RELAY_PIN, LOW);
    } else {
      newAlert = NONE;
      digitalWrite(RELAY_PIN, HIGH);
    }
  }
  else if (hum <= 40.0 || temp >= 55.0) {
    digitalWrite(LED_3, HIGH);

    if (hum <= 35.0 || temp >= 65.0) {
      newAlert = ALERT3;
      digitalWrite(RELAY_PIN, LOW);
    } else {
      newAlert = NONE;
      digitalWrite(RELAY_PIN, HIGH);
    }
  }
  else {
    digitalWrite(LED_1, LOW);
    digitalWrite(LED_2, LOW);
    digitalWrite(LED_3, LOW);

    newAlert = NONE;
    digitalWrite(RELAY_PIN, HIGH);
  }

  if (newAlert != currentAlert) {
    noTone(BUZZER);
    buzzerActive = false;
    currentAlert = newAlert;
  }

  switch (currentAlert) {
    case ALERT1:
      alert1_step();
      buzzerActive = true;
      break;

    case ALERT2:
      alert2_step();
      buzzerActive = true;
      break;

    case ALERT3:
      alert3_step();
      buzzerActive = true;
      break;

    case NONE:
      noTone(BUZZER);
      buzzerActive = false;
      break;
  }

  sendSensorDataToNodeMCU();

  delay(900);
}

void readMQ2_1() {
  int adcValue = analogRead(MQ2_PIN_1);
  float Vout = (adcValue * Vcc_1) / 4095.0;
  float Rs = ((Vcc_1 * RL_1) / Vout) - RL_1;
  float ratio = Rs / Ro_1;

  ppm_1 = pow(10, (a * log10(ratio) + b));
}

void readMQ2_2() {
  int adcValue = analogRead(MQ2_PIN_2);
  float Vout = (adcValue * Vcc_2) / 4095.0;
  float Rs = ((Vcc_2 * RL_2) / Vout) - RL_2;
  float ratio = Rs / Ro_2;

  ppm_2 = pow(10, (a * log10(ratio) + b));
}

void readMQ4_1() {
  int adcValue = analogRead(MQ4_PIN_1);
  float Vout = (adcValue * Vcc_3) / 4095.0;
  float Rs = ((Vcc_3 * RL_3) / Vout) - RL_3;
  float ratio = Rs / Ro_3;

  ppm_3 = pow(10, (c * log10(ratio) + d));
}

void readMQ4_2() {
  int adcValue = analogRead(MQ4_PIN_2);
  float Vout = (adcValue * Vcc_4) / 4095.0;
  float Rs = ((Vcc_4 * RL_4) / Vout) - RL_4;
  float ratio = Rs / Ro_4;

  ppm_4 = pow(10, (c * log10(ratio) + d));
}

void readDHT22() {
  hum = dht.readHumidity();
  temp = dht.readTemperature();

  if (isnan(hum) || isnan(temp)) {
    return;
  }
}

void alert1_step() {
  static int freq = 400;
  static bool rising = true;
  static unsigned long lastUpdate = 0;

  if (millis() - lastUpdate >= 20) {
    lastUpdate = millis();
    tone(BUZZER, freq);

    if (rising) {
      freq += 50;

      if (freq >= 2000) {
        rising = false;
      }
    } else {
      freq -= 50;

      if (freq <= 400) {
        rising = true;
      }
    }
  }
}

void alert2_step() {
  static int step = 0;
  static unsigned long lastUpdate = 0;

  static unsigned long stepDuration[] = {300, 300, 350};

  if (millis() - lastUpdate >= stepDuration[step]) {
    lastUpdate = millis();

    switch (step) {
      case 0:
        tone(BUZZER, 1500, 200);
        break;

      case 1:
        tone(BUZZER, 1000, 200);
        break;

      case 2:
        tone(BUZZER, 2000, 150);
        break;
    }

    step = (step + 1) % 3;
  }
}

void alert3_step() {
  static int step = 0;
  static unsigned long lastUpdate = 0;

  const int delayBetween = 120;

  if (millis() - lastUpdate >= delayBetween) {
    lastUpdate = millis();

    switch (step) {
      case 0:
        tone(BUZZER, 1000, 100);
        break;

      case 1:
        tone(BUZZER, 1400, 100);
        break;

      case 2:
        tone(BUZZER, 1800, 100);
        break;
    }

    step = (step + 1) % 3;
  }
}

void sendSensorDataToNodeMCU() {
  int buzzer = buzzerActive ? 1 : 0;

  int led1 = digitalRead(LED_1);
  int led2 = digitalRead(LED_2);
  int led3 = digitalRead(LED_3);

  int relay = !digitalRead(RELAY_PIN);

  Serial1.print(mq2_ppm);
  Serial1.print(" ");

  Serial1.print(mq4_ppm);
  Serial1.print(" ");

  Serial1.print(temp);
  Serial1.print(" ");

  Serial1.print(hum);
  Serial1.print(" ");

  Serial1.print(buzzer);
  Serial1.print(" ");

  Serial1.print(led1);
  Serial1.print(" ");

  Serial1.print(led2);
  Serial1.print(" ");

  Serial1.print(led3);
  Serial1.print(" ");

  Serial1.print(relay);
  Serial1.print("\n");
}
