#include <Servo.h>

const int buzzerPin = 3;
const int redLed = 4;
const int yellowLed = 5;
const int greenLed = 6;
const int irSensorPin = 7;
const int servoPin = 8;
const int rainSensorPin = A0;

Servo pemilah;
int posisiServo = 60;
bool sedangProses = false;

unsigned long lastDeteksi = 0;
const unsigned long cooldownDeteksi = 2250;  // jeda antar deteksi (ms)

void setServo(int pos) {
  if (pos != posisiServo) {
    pemilah.write(pos);
    posisiServo = pos;
  }
}

int bacaRainSensor() {
  long total = 0;
  for (int i = 0; i < 5; i++) {
    total += analogRead(rainSensorPin);
    delay(10);
  }
  return total / 5;
}

void setup() {
  Serial.begin(9600);

  pinMode(buzzerPin, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(irSensorPin, INPUT);

  pemilah.attach(servoPin);
  setServo(60);

  digitalWrite(redLed, LOW);
  digitalWrite(yellowLed, LOW);
  digitalWrite(greenLed, HIGH);

  Serial.println("Sistem Pemilah Sampah Siap!");
}

void loop() {
  bool adaSampah = digitalRead(irSensorPin) == LOW;
  unsigned long sekarang = millis();

  if (adaSampah && !sedangProses && (sekarang - lastDeteksi > cooldownDeteksi)) {
    sedangProses = true;
    lastDeteksi = sekarang;

    Serial.println("Sampah Terdeteksi! Memverifikasi...");
    digitalWrite(redLed, LOW);
    digitalWrite(yellowLed, HIGH);
    digitalWrite(greenLed, LOW);

    unsigned long mulaiVerifikasi = millis();
    bool tetapAdaSampah = true;

    while (millis() - mulaiVerifikasi < 1500) {
      if (digitalRead(irSensorPin) == HIGH) {
        tetapAdaSampah = false;
        Serial.println("Sampah hilang sebelum waktunya, dibatalkan.");
        break;
      }
      delay(100);
    }

    if (tetapAdaSampah) {
      int rainValue = bacaRainSensor();
      bool sampahBasah = rainValue < 500;

      Serial.print("Nilai Rain Sensor: ");
      Serial.println(rainValue);

      if (sampahBasah) {
        Serial.println("✅ Sampah Basah -> Geser ke kiri");
        setServo(10);
      } else {
        Serial.println("🟩 Sampah Kering -> Geser ke kanan");
        setServo(110);
      }

      digitalWrite(redLed, HIGH);
      digitalWrite(yellowLed, LOW);
      digitalWrite(greenLed, LOW);

      digitalWrite(buzzerPin, HIGH);
      unsigned long buzzerMulai = millis();
      while (millis() - buzzerMulai < 1500) {
      }
      digitalWrite(buzzerPin, LOW);

      setServo(60);
    }

    digitalWrite(yellowLed, LOW);
    digitalWrite(greenLed, HIGH);
    digitalWrite(redLed, LOW);

    sedangProses = false;
  }

  if (!adaSampah && !sedangProses) {
    digitalWrite(redLed, LOW);
    digitalWrite(yellowLed, LOW);
    digitalWrite(greenLed, HIGH);
    setServo(60);
  }
}
