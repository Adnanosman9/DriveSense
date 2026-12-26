#include <Wire.h>
#include <Adafruit_INA219.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>

// ==================== EXACT DRIVESENSE PINOUT ====================
// Motor 1 (TB6612FNG Channel A)
#define M1_PWM      0
#define M1_IN1      1
#define M1_IN2      2

// Motor 2 (TB6612FNG Channel B)
#define M2_PWM      3
#define M2_IN1      4
#define M2_IN2      5

// I2C1 Bus (INA219 + External OLED J7)
#define I2C_SDA     6
#define I2C_SCL     7

// Hardware UART1 (External Host Telemetry J8)
#define UART_TX     8
#define UART_RX     9

// Quadrature Encoders (J9 & J10)
#define ENC1_A      10
#define ENC1_B      11
#define ENC2_A      12
#define ENC2_B      13

// Status RGB LED (D3 - WS2812B) & Thermistor (TH1)
#define LED_PIN     14
#define TEMP_ADC    26  // GP26_A0

// ==================== HARDWARE PARAMETERS ====================
#define ENCODER_PPR       11.0f   // Pulses per motor shaft revolution (adjust for your motor)
#define GEAR_RATIO        30.0f   // Gearbox ratio (e.g., 30:1 for N20/JGA25; set 1.0 if un-geared)
#define MAX_TEMP_C        75.0f   // Thermal cutoff threshold (°C)
#define MAX_CURRENT_MA    2500.0f // Over-current warning threshold (mA)
#define TELEMETRY_MS      100     // Send telemetry every 100ms (10 Hz)

// ==================== OBJECTS & GLOBALS ====================
Adafruit_INA219 ina219;
Adafruit_SSD1306 display(128, 64, &Wire1, -1);
Adafruit_NeoPixel statusLed(1, LED_PIN, NEO_GRB + NEO_KHZ800);

volatile long enc1Ticks = 0;
volatile long enc2Ticks = 0;
long prevEnc1Ticks = 0;
long prevEnc2Ticks = 0;

float busVoltage = 0.0f;
float current_mA = 0.0f;
float power_mW   = 0.0f;
float rpm1       = 0.0f;
float rpm2       = 0.0f;
float driverTemp = 25.0f;

int targetM1 = 0;
int targetM2 = 0;
bool faultActive = false;
String uartBuffer = "";
unsigned long lastTelemetryTime = 0;

// ==================== ENCODER INTERRUPTS ====================
void isrEnc1() {
  if (digitalRead(ENC1_B) == HIGH) enc1Ticks++;
  else enc1Ticks--;
}

void isrEnc2() {
  if (digitalRead(ENC2_B) == HIGH) enc2Ticks++;
  else enc2Ticks--;
}

// ==================== MOTOR CONTROL ====================
void setMotor(int pwmPin, int in1Pin, int in2Pin, int speed) {
  speed = constrain(speed, -255, 255);
  if (faultActive || speed == 0) {
    digitalWrite(in1Pin, LOW);
    digitalWrite(in2Pin, LOW);
    analogWrite(pwmPin, 0);
  } else if (speed > 0) {
    digitalWrite(in1Pin, HIGH);
    digitalWrite(in2Pin, LOW);
    analogWrite(pwmPin, speed);
  } else {
    digitalWrite(in1Pin, LOW);
    digitalWrite(in2Pin, HIGH);
    analogWrite(pwmPin, -speed);
  }
}

void applyMotorSpeeds(int m1, int m2) {
  targetM1 = m1;
  targetM2 = m2;
  setMotor(M1_PWM, M1_IN1, M1_IN2, targetM1);
  setMotor(M2_PWM, M2_IN1, M2_IN2, targetM2);
}

// ==================== SENSOR & LED HELPERS ====================
float readTemperatureC() {
  // TH1 (10k NTC) connected to +3V3, R12 (10k) connected to GND
  int raw = analogRead(TEMP_ADC);
  if (raw <= 0 || raw >= 4095) return -99.0f;
  float vOut = (raw / 4095.0f) * 3.3f;
  float rNtc = 10000.0f * (3.3f - vOut) / vOut;
  // Beta equation (B = 3950, R0 = 10k at 25°C)
  float steinhart = log(rNtc / 10000.0f) / 3950.0f;
  steinhart += 1.0f / (25.0f + 273.15f);
  return (1.0f / steinhart) - 273.15f;
}

void updateStatusLed() {
  if (faultActive) {
    statusLed.setPixelColor(0, statusLed.Color(255, 0, 0));     // Red: Over-temp / Over-current
  } else if (current_mA > (MAX_CURRENT_MA * 0.7f)) {
    statusLed.setPixelColor(0, statusLed.Color(255, 140, 0));   // Amber: Heavy motor load
  } else if (targetM1 != 0 || targetM2 != 0) {
    statusLed.setPixelColor(0, statusLed.Color(0, 120, 255));   // Blue: Motors active
  } else {
    statusLed.setPixelColor(0, statusLed.Color(0, 200, 40));    // Green: Ready / Idle
  }
  statusLed.show();
}

void updateOled() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print("DriveSense v1.0 ");
  display.println(faultActive ? "[ERR]" : "[OK]");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  display.setCursor(0, 15);
  display.printf("V: %.2fV  I: %.0fmA\n", busVoltage, current_mA);
  display.setCursor(0, 27);
  display.printf("Pwr: %.2fW  T: %.1fC\n", power_mW / 1000.0f, driverTemp);
  display.setCursor(0, 41);
  display.printf("M1: %.0f RPM\n", rpm1);
  display.setCursor(0, 53);
  display.printf("M2: %.0f RPM\n", rpm2);

  display.display();
}

// ==================== SERIAL COMMAND PARSER ====================
// Accepts: "CMD:150,-150\n" or "STOP\n" over USB or UART1
void parseCommand(String cmd) {
  cmd.trim();
  if (cmd == "STOP") {
    applyMotorSpeeds(0, 0);
  } else if (cmd == "CLEAR") {
    faultActive = false;
  } else if (cmd.startsWith("CMD:")) {
    int commaIdx = cmd.indexOf(',');
    if (commaIdx > 4) {
      int m1 = cmd.substring(4, commaIdx).toInt();
      int m2 = cmd.substring(commaIdx + 1).toInt();
      applyMotorSpeeds(m1, m2);
    }
  }
}

void pollSerialInputs() {
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n') { parseCommand(uartBuffer); uartBuffer = ""; }
    else uartBuffer += c;
  }
  while (Serial2.available()) {
    char c = (char)Serial2.read();
    if (c == '\n') { parseCommand(uartBuffer); uartBuffer = ""; }
    else uartBuffer += c;
  }
}

// ==================== SETUP & MAIN LOOP ====================
void setup() {
  Serial.begin(115200);

  // Configure Hardware UART1 on GP8 (TX) & GP9 (RX)
  Serial2.setTX(UART_TX);
  Serial2.setRX(UART_RX);
  Serial2.begin(115200);

  // Configure I2C1 on GP6 (SDA) & GP7 (SCL)
  Wire1.setSDA(I2C_SDA);
  Wire1.setSCL(I2C_SCL);
  Wire1.begin();

  // Motor pins (20 kHz silent PWM)
  analogWriteFreq(20000);
  analogWriteRange(255);
  pinMode(M1_PWM, OUTPUT); pinMode(M1_IN1, OUTPUT); pinMode(M1_IN2, OUTPUT);
  pinMode(M2_PWM, OUTPUT); pinMode(M2_IN1, OUTPUT); pinMode(M2_IN2, OUTPUT);
  applyMotorSpeeds(0, 0);

  // Encoder inputs (external 10k pull-ups already on PCB)
  pinMode(ENC1_A, INPUT); pinMode(ENC1_B, INPUT);
  pinMode(ENC2_A, INPUT); pinMode(ENC2_B, INPUT);
  attachInterrupt(digitalPinToInterrupt(ENC1_A), isrEnc1, RISING);
  attachInterrupt(digitalPinToInterrupt(ENC2_A), isrEnc2, RISING);

  // ADC resolution for NTC Thermistor
  analogReadResolution(12);

  // Status LED
  statusLed.begin();
  statusLed.setBrightness(40);
  updateStatusLed();

  // Initialize INA219 (Address 0x40)
  ina219.begin(&Wire1);

  // Initialize External OLED (Address 0x3C)
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();
}

void loop() {
  pollSerialInputs();

  unsigned long now = millis();
  if (now - lastTelemetryTime >= TELEMETRY_MS) {
    float dtSeconds = (now - lastTelemetryTime) / 1000.0f;
    lastTelemetryTime = now;

    // 1. Read Electrical Power from INA219
    busVoltage = ina219.getBusVoltage_V();
    current_mA = ina219.getCurrent_mA();
    power_mW   = ina219.getPower_mW();

    // 2. Calculate Motor RPM from Encoder Ticks
    noInterrupts();
    long cur1 = enc1Ticks;
    long cur2 = enc2Ticks;
    interrupts();

    float ticksPerRev = ENCODER_PPR * GEAR_RATIO;
    rpm1 = ((cur1 - prevEnc1Ticks) / ticksPerRev) * (60.0f / dtSeconds);
    rpm2 = ((cur2 - prevEnc2Ticks) / ticksPerRev) * (60.0f / dtSeconds);
    prevEnc1Ticks = cur1;
    prevEnc2Ticks = cur2;

    // 3. Read Driver Temperature & Check Safety Thresholds
    driverTemp = readTemperatureC();
    if (driverTemp > MAX_TEMP_C || current_mA > MAX_CURRENT_MA) {
      faultActive = true;
      applyMotorSpeeds(0, 0);
    }

    // 4. Update Status LED & External OLED
    updateStatusLed();
    updateOled();

    // 5. Stream JSON Telemetry to both USB Serial & UART1 (J8)
    char jsonBuf[160];
    snprintf(jsonBuf, sizeof(jsonBuf),
             "{\"v\":%.2f,\"a\":%.3f,\"w\":%.2f,\"rpm1\":%.1f,\"rpm2\":%.1f,\"temp\":%.1f,\"fault\":%d}",
             busVoltage, current_mA / 1000.0f, power_mW / 1000.0f,
             rpm1, rpm2, driverTemp, faultActive ? 1 : 0);

    Serial.println(jsonBuf);
    Serial2.println(jsonBuf);
  }
}
