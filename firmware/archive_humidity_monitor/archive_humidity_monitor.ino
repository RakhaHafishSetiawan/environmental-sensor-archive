#include <LiquidCrystal_I2C.h>
#include <DHT.h>

namespace {

constexpr uint8_t LCD_ADDRESS = 0x27;
constexpr uint8_t LCD_COLUMNS = 16;
constexpr uint8_t LCD_ROWS = 2;

constexpr uint8_t DHT_PIN = 3;
constexpr uint8_t LED_GREEN_PIN = 11;
constexpr uint8_t LED_YELLOW_PIN = 12;
constexpr uint8_t LED_RED_PIN = 13;
constexpr uint8_t BUZZER_PIN = 10;

constexpr float RH_MIN = 30.0;
constexpr float RH_MAX = 50.0;
constexpr float WARNING_FLUCTUATION = 2.0;
constexpr float CRITICAL_FLUCTUATION = 5.0;

constexpr uint8_t BUZZER_PULSE_COUNT = 2;

constexpr unsigned long SERIAL_BAUD_RATE = 9600;
constexpr unsigned long STARTUP_DELAY_MS = 1000;
constexpr unsigned long SAMPLE_INTERVAL_MS = 4000;
constexpr unsigned long CYCLE_DELAY_MS = 3500;
constexpr unsigned long OFFLINE_DELAY_MS = 2000;
constexpr unsigned long INDICATOR_HOLD_MS = 1000;
constexpr unsigned long BUZZER_ON_MS = 3000;
constexpr unsigned long BUZZER_OFF_MS = 1000;

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);
DHT dht(DHT_PIN, DHT11);

enum AlertLevel {
  ALERT_NORMAL,
  ALERT_WARNING,
  ALERT_CRITICAL
};

AlertLevel classifyFluctuation(float fluctuation) {
  float magnitude = fabs(fluctuation);
  if (magnitude <= WARNING_FLUCTUATION) {
    return ALERT_NORMAL;
  }
  if (magnitude <= CRITICAL_FLUCTUATION) {
    return ALERT_WARNING;
  }
  return ALERT_CRITICAL;
}

const char* humidityRangeLabel(float humidity) {
  if (humidity > RH_MIN && humidity < RH_MAX) {
    return "RH: JR";
  }
  if (humidity <= RH_MIN) {
    return "RH: L ";
  }
  return "RH: H ";
}

void showSensorOffline() {
  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.print("Sensor Offline");
  delay(OFFLINE_DELAY_MS);
}

void showHumidityInfo(float humidity1, float humidity2, float fluctuation) {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("F:");
  lcd.print(fluctuation, 1);
  lcd.setCursor(8, 0);
  lcd.print("H1:");
  lcd.print(humidity1, 1);

  lcd.setCursor(0, 1);
  lcd.print(humidityRangeLabel(humidity2));
  lcd.setCursor(8, 1);
  lcd.print("H2:");
  lcd.print(humidity2, 1);

  Serial.print("H1: ");
  Serial.print(humidity1);
  Serial.print(" | H2: ");
  Serial.print(humidity2);
  Serial.print(" | Fluct: ");
  Serial.println(fluctuation);
}

void soundCriticalAlarm() {
  for (uint8_t pulse = 0; pulse < BUZZER_PULSE_COUNT; pulse++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(BUZZER_ON_MS);
    digitalWrite(BUZZER_PIN, LOW);
    delay(BUZZER_OFF_MS);
  }
}

void showAlert(AlertLevel level) {
  digitalWrite(LED_GREEN_PIN, HIGH);
  digitalWrite(LED_YELLOW_PIN, level >= ALERT_WARNING ? HIGH : LOW);
  digitalWrite(LED_RED_PIN, level >= ALERT_CRITICAL ? HIGH : LOW);

  if (level == ALERT_CRITICAL) {
    soundCriticalAlarm();
  }

  delay(INDICATOR_HOLD_MS);
}

}  // namespace

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);

  pinMode(LED_GREEN_PIN, OUTPUT);
  pinMode(LED_YELLOW_PIN, OUTPUT);
  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  dht.begin();

  lcd.init();
  lcd.backlight();
  lcd.clear();
  delay(STARTUP_DELAY_MS);
}

void loop() {
  float humidity1 = dht.readHumidity();
  delay(SAMPLE_INTERVAL_MS);
  float humidity2 = dht.readHumidity();

  if (isnan(humidity1) || isnan(humidity2)) {
    showSensorOffline();
    return;
  }

  float fluctuation = humidity2 - humidity1;

  showHumidityInfo(humidity1, humidity2, fluctuation);
  showAlert(classifyFluctuation(fluctuation));

  delay(CYCLE_DELAY_MS);
}
