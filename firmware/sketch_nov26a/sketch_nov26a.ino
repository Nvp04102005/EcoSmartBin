#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// 1. KHAI BAO CHAN

// Cam bien do am
#define PIN_MOISTURE A0

// Servo
#define PIN_SERVO D7

// Hai cam bien sieu am
#define PIN_TRIG D0
#define PIN_ECHO_DRY D5
#define PIN_ECHO_WET D6

// Nut nhan
#define PIN_BUTTON D3

// 2. KHOI TAO LINH KIEN

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gateServo;

// 3. CAC THONG SO CAN HIEU CHINH

// Nguong do am FC-28
// Gia tri khoi dau, can thu nghiem mau rac
const int MOISTURE_THRESHOLD = 600;

// Goc servo
const int ANGLE_LEFT = 45;
const int ANGLE_RIGHT = 135;
const int ANGLE_CENTER = 90;

// Nguong bao day
const int FULL_THRESHOLD = 90;

// Kich thuoc ngan kho
const float DRY_EMPTY_CM = 30.0;
const float DRY_FULL_CM = 5.0;

// Kich thuoc ngan uot
const float WET_EMPTY_CM = 30.0;
const float WET_FULL_CM = 5.0;

// Thoi gian giu canh gat
const unsigned long SORT_TIME = 1800;

// Chu ky doc cam bien
const unsigned long SENSOR_INTERVAL = 1000;

// Chong doi nut nhan
const unsigned long DEBOUNCE_TIME = 40;

// 4. BIEN HE THONG

enum SystemState {
  READY,
  SORTING
};

SystemState systemState = READY;

float dryDistance = -1;
float wetDistance = -1;

int dryFill = -1;
int wetFill = -1;

int moistureValue = 0;

unsigned long sortStartTime = 0;
unsigned long lastSensorTime = 0;

bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;
unsigned long lastDebounceTime = 0;

String systemMessage = "SAN SANG";

// 5. HAM LCD

void printLCDLine(int row, String content) {

  lcd.setCursor(0, row);

  if (content.length() > 16) {
    content = content.substring(0, 16);
  }

  lcd.print(content);

  for (int i = content.length(); i < 16; i++) {
    lcd.print(" ");
  }
}

String percentText(int value) {

  if (value < 0) {
    return "--";
  }

  return String(value) + "%";
}

void updateLCD() {

  String line1 =
    "K:" + percentText(dryFill) +
    " U:" + percentText(wetFill);

  printLCDLine(0, line1);
  printLCDLine(1, systemMessage);
}

// 6. DOC CAM BIEN DO AM FC-28

int readMoisture() {

  long total = 0;

  for (int i = 0; i < 10; i++) {

    total += analogRead(PIN_MOISTURE);

    delay(10);
  }

  return total / 10;
}

// 7. DOC CAM BIEN SIEU AM

float readDistance(int echoPin) {

  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(3);

  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(PIN_TRIG, LOW);

  unsigned long duration =
    pulseIn(echoPin, HIGH, 25000);

  if (duration == 0) {
    return -1;
  }

  float distance =
    duration * 0.0343 / 2.0;

  if (distance < 2 || distance > 400) {
    return -1;
  }

  return distance;
}

// 8. TINH PHAN TRAM DAY

int calculateFill(
  float distance,
  float emptyDistance,
  float fullDistance
) {

  if (distance < 0) {
    return -1;
  }

  if (emptyDistance <= fullDistance) {
    return -1;
  }

  float percent =
    (emptyDistance - distance) /
    (emptyDistance - fullDistance) * 100.0;

  percent = constrain(percent, 0, 100);

  return (int)(percent + 0.5);
}

// 9. CAP NHAT MUC DAY HAI NGAN

void updateSensors() {

  // Doc ngan kho
  dryDistance = readDistance(PIN_ECHO_DRY);

  // Cho cam bien thu nhat ket thuc
  delay(60);

  // Doc ngan uot
  wetDistance = readDistance(PIN_ECHO_WET);

  // Tinh phan tram day
  dryFill = calculateFill(
    dryDistance,
    DRY_EMPTY_CM,
    DRY_FULL_CM
  );

  wetFill = calculateFill(
    wetDistance,
    WET_EMPTY_CM,
    WET_FULL_CM
  );

  Serial.println("--------------------");

  Serial.print("Ngan kho: ");
  Serial.print(dryDistance);
  Serial.print(" cm | ");
  Serial.print(dryFill);
  Serial.println("%");

  Serial.print("Ngan uot: ");
  Serial.print(wetDistance);
  Serial.print(" cm | ");
  Serial.print(wetFill);
  Serial.println("%");
}

// 10. KIEM TRA TRANG THAI DAY

bool dryBinFull() {

  return dryFill >= FULL_THRESHOLD;
}

bool wetBinFull() {

  return wetFill >= FULL_THRESHOLD;
}

bool bothBinsFull() {

  return dryBinFull() && wetBinFull();
}

// 11. PHAN LOAI RAC

void classifyWaste() {

  // Khong phan loai neu cam bien muc day loi
  if (dryFill < 0 || wetFill < 0) {

    systemMessage = "CHECK HC-SR04";

    updateLCD();

    Serial.println("LOI CAM BIEN MUC DAY");

    return;
  }

  // Ca hai ngan deu day
  if (bothBinsFull()) {

    systemMessage = "THUNG RAC DAY";

    updateLCD();

    Serial.println("CA HAI NGAN DA DAY");

    return;
  }

  // Doc cam bien do am
  moistureValue = readMoisture();

  Serial.print("Gia tri FC-28: ");
  Serial.println(moistureValue);

  // RAC UOT

  if (moistureValue < MOISTURE_THRESHOLD) {

    // Kiem tra ngan uot
    if (wetBinFull()) {

      systemMessage = "NGAN UOT DAY";

      updateLCD();

      Serial.println("KHONG NHAN RAC UOT");

      return;
    }

    // Gat sang phai
    gateServo.write(ANGLE_RIGHT);

    systemMessage = "RAC UOT -> PHAI";

    Serial.println("RAC UOT - GAT SANG PHAI");
  }

  // RAC KHO

  else {

    // Kiem tra ngan kho
    if (dryBinFull()) {

      systemMessage = "NGAN KHO DAY";

      updateLCD();

      Serial.println("KHONG NHAN RAC KHO");

      return;
    }

    // Gat sang trai
    gateServo.write(ANGLE_LEFT);

    systemMessage = "RAC KHO -> TRAI";

    Serial.println("RAC KHO - GAT SANG TRAI");
  }

  updateLCD();

  sortStartTime = millis();

  systemState = SORTING;
}

// 12. XU LY NUT NHAN

void checkButton() {

  bool reading = digitalRead(PIN_BUTTON);

  if (reading != lastButtonReading) {

    lastDebounceTime = millis();

    lastButtonReading = reading;
  }

  if (millis() - lastDebounceTime >= DEBOUNCE_TIME) {

    if (reading != stableButtonState) {

      stableButtonState = reading;

      // Nut duoc nhan
      if (stableButtonState == LOW &&
          systemState == READY) {

        Serial.println("NHAN NUT - BAT DAU PHAN LOAI");

        classifyWaste();
      }
    }
  }
}

// 13. KHOI DONG HE THONG

void setup() {

  Serial.begin(115200);

  // Cam bien sieu am
  pinMode(PIN_TRIG, OUTPUT);

  pinMode(PIN_ECHO_DRY, INPUT);
  pinMode(PIN_ECHO_WET, INPUT);

  digitalWrite(PIN_TRIG, LOW);

  // Nut nhan
  pinMode(PIN_BUTTON, INPUT_PULLUP);

  // LCD
  Wire.begin(D2, D1);

  lcd.init();
  lcd.backlight();

  // Servo
  gateServo.attach(PIN_SERVO);

  gateServo.write(ANGLE_CENTER);

  printLCDLine(0, "SMART BIN");
  printLCDLine(1, "SYSTEM START");

  Serial.println();
  Serial.println("SMART BIN STARTED");

  delay(2000);

  // Doc muc day ban dau
  updateSensors();

  systemMessage = "SAN SANG";

  updateLCD();
}

// 14. CHUONG TRINH CHINH

void loop() {

  // Cap nhat hai cam bien muc day
  if (millis() - lastSensorTime >= SENSOR_INTERVAL) {

    lastSensorTime = millis();

    updateSensors();

    if (bothBinsFull()) {

      systemMessage = "THUNG RAC DAY";
    }
    else if (systemState == READY) {

      systemMessage = "SAN SANG";
    }

    updateLCD();
  }

  // Xu ly nut nhan
  checkButton();

  // Neu dang gat rac
  if (systemState == SORTING) {

    if (millis() - sortStartTime >= SORT_TIME) {

      // Tro ve vi tri giua
      gateServo.write(ANGLE_CENTER);

      systemState = READY;

      systemMessage = "SAN SANG";

      updateLCD();

      Serial.println("SERVO VE GIUA");
      Serial.println("CHO LUOT RAC TIEP THEO");
    }
  }
}
