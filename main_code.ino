#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// --- Setup LCD and DHT sensor ---
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define DHTTYPE DHT11
#define DHTPIN 3
DHT dht(DHTPIN, DHTTYPE);

// --- LED & Buzzer Pins ---
#define LED_GREEN 11
#define LED_YELLOW 12
#define LED_RED 13
#define BUZZER 10

// --- Function Prototypes ---
void showHumidityInfo(float h1, float h2, float fluct);
void indicateFluctuation(float fluct);
void HiFluct();

void setup() {
  Serial.begin(9600);

  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  dht.begin();

  lcd.init();
  lcd.backlight();
  lcd.clear();
  delay(1000);
}

void loop() {
  // Read humidity twice (two timestamps)
  float humid1 = dht.readHumidity();
  delay(4000);
  float humid2 = dht.readHumidity();

  // Check sensor connection
  if (isnan(humid1) || isnan(humid2)) {
    lcd.clear();
    lcd.setCursor(2, 0);
    lcd.print("Sensor Offline");
    delay(2000);
    return;
  }

  float fluct = humid2 - humid1;

  showHumidityInfo(humid1, humid2, fluct);
  indicateFluctuation(fluct);

  delay(3500); // pause before next cycle
}

// --- Display humidity and fluctuation info ---
void showHumidityInfo(float h1, float h2, float fluct) {
  lcd.clear();

  // Top row
  lcd.setCursor(0, 0);
  lcd.print("F:");
  lcd.print(fluct, 1); // one decimal
  lcd.setCursor(8, 0);
  lcd.print("H1:");
  lcd.print(h1, 1);

  // Bottom row
  lcd.setCursor(8, 1);
  lcd.print("H2:");
  lcd.print(h2, 1);

  // ISO 11799 humidity range display
  lcd.setCursor(0, 1);
  if (h2 > 30 && h2 < 50) {
    lcd.print("RH: JR");  // Recommended
  } else if (h2 <= 30) {
    lcd.print("RH: L ");  // Low
  } else {
    lcd.print("RH: H ");  // High
  }

  Serial.print("H1: "); Serial.print(h1);
  Serial.print(" | H2: "); Serial.print(h2);
  Serial.print(" | Fluct: "); Serial.println(fluct);
}

// --- Handle LED indicators and buzzer based on fluctuation ---
void indicateFluctuation(float fluct) {
  float absFluct = abs(fluct); // merge ± logic

  // Default: all off
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, LOW);
  digitalWrite(LED_RED, LOW);

  if (absFluct <= 2) {
    digitalWrite(LED_GREEN, HIGH);
  } else if (absFluct <= 5) {
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_YELLOW, HIGH);
  } else { // > 5
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_YELLOW, HIGH);
    digitalWrite(LED_RED, HIGH);
    HiFluct();
  }

  delay(1000);
}

// --- High fluctuation buzzer pattern ---
void HiFluct() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(3000);
    digitalWrite(BUZZER, LOW);
    delay(1000);
  }
}