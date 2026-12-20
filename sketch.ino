/*
  SIMULASI SISTEM KONTROL LEVEL AIR OTOMATIS
  Platform : Wokwi
  Board    : Arduino Uno
  Sensor   : HC-SR04
  Output   : LED sebagai indikator pompa

  Logika kontrol histeresis:
  - Level <= 20% : pompa ON
  - Level >= 80% : pompa OFF
  - Di antara 20%-80%: status pompa dipertahankan
*/

const byte TRIG_PIN = 9;
const byte ECHO_PIN = 10;
const byte PUMP_PIN = 7;

const float TANK_HEIGHT_CM = 30.0;
const float LOW_LEVEL_PERCENT = 20.0;
const float HIGH_LEVEL_PERCENT = 80.0;

bool pumpState = false;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Timeout mencegah program tertahan jika sensor tidak menerima pantulan.
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (duration == 0) return -1.0;

  return duration * 0.0343 / 2.0;
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(PUMP_PIN, OUTPUT);

  digitalWrite(PUMP_PIN, LOW);
  Serial.begin(9600);

  Serial.println(F("======================================"));
  Serial.println(F(" SIMULASI KONTROL LEVEL AIR OTOMATIS "));
  Serial.println(F("======================================"));
  Serial.println(F("Level rendah <=20% : pompa ON"));
  Serial.println(F("Level tinggi >=80% : pompa OFF"));
}

void loop() {
  float distanceCm = readDistanceCm();

  if (distanceCm < 0) {
    pumpState = false; // kondisi aman jika pembacaan sensor gagal
    digitalWrite(PUMP_PIN, LOW);
    Serial.println(F("PERINGATAN: Sensor tidak terbaca. Pompa OFF."));
    delay(1000);
    return;
  }

  // Jarak sensor ke permukaan air dikonversi menjadi persentase isi tangki.
  float levelPercent =
      (TANK_HEIGHT_CM - distanceCm) / TANK_HEIGHT_CM * 100.0;
  levelPercent = constrain(levelPercent, 0.0, 100.0);

  if (levelPercent <= LOW_LEVEL_PERCENT) {
    pumpState = true;
  } else if (levelPercent >= HIGH_LEVEL_PERCENT) {
    pumpState = false;
  }

  digitalWrite(PUMP_PIN, pumpState ? HIGH : LOW);

  Serial.print(F("Jarak permukaan air: "));
  Serial.print(distanceCm, 1);
  Serial.print(F(" cm | Level: "));
  Serial.print(levelPercent, 1);
  Serial.print(F("% | Pompa: "));
  Serial.println(pumpState ? F("ON") : F("OFF"));

  delay(1000);
}
