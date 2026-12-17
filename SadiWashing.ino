#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <PZEM004Tv30.h>
#include <U8g2lib.h>
 
TaskHandle_t SensorTaskHandle = NULL;
 bool tunetime=true;

float startPower ;
float endPower;
float Consumpower;
// =====================================================
// LCD 128x64 ST7920
// =====================================================
U8G2_ST7920_128X64_F_SW_SPI lcd(
  U8G2_R0,
  12,   // CLK / E
  13,   // DATA
  14,   // CS / RS
  U8X8_PIN_NONE
);

#define ENC_SW   15
#define ENC_DT   2
#define ENC_CLK  4

int encoderValue = 0;

// Previous encoder state
uint8_t lastState;

// Quadrature transition table
const int8_t encoderTable[16] = {
   0, -1,  1,  0,
   1,  0,  0, -1,
  -1,  0,  0,  1,
   0,  1, -1,  0
};


unsigned long buttonPressTime = 0;
bool buttonPressed = false;  // esp32 reset


int encoderCount = 0;
int motorLoopCount = 0;
// =====================================================
// INPUTS
// =====================================================
#define PRESSURE_PIN 35
#define DS18B20_PIN  23

// =====================================================
// PZEM-004T
// RX = GPIO16
// TX = GPIO17
// =====================================================
#define PZEM_RX 16
#define PZEM_TX 17

HardwareSerial PZEMSerial(2);
PZEM004Tv30 pzem(PZEMSerial, PZEM_RX, PZEM_TX);

// =====================================================
// RELAYS
// ACTIVE LOW
// =====================================================
#define WATER_INTAKE      26
#define HEATER            25
#define MOTOR_FORWARD_L   33
#define MOTOR_BACKWARD_L  32
#define WATER_DRAIN       27
#define Air_Heater       19 // Air Heater
#define CAP_SHIFT_B       21 // Extra
#define MOTOR_FORWARD_H   18
#define BUZZER 5

#define RELAY_ON  LOW
#define RELAY_OFF HIGH


#define BUZZER 5

// Frequencies
#define C5  523
#define D5  587
#define E5  659
#define F5  698
#define G5  784
#define A5  880
#define B5  988

#define C6  1047
#define D6  1175
#define E6  1319
#define F6  1397
#define G6  1568
#define A6  1760

struct Note {
  int freq;
  int duration;
  int gap;
};

// ~8 second completion melody
const Note melody[] = {

  // -------------------------
  // Phrase 1 - soft opening
  // -------------------------
  {E5, 260, 70},
  {G5, 260, 70},
  {B5, 360, 180},

  // Pause
  {0, 350, 0},

  // -------------------------
  // Phrase 2 - rising
  // -------------------------
  {G5, 180, 50},
  {A5, 180, 50},
  {B5, 220, 60},
  {D6, 350, 180},

  // Pause
  {0, 350, 0},

  // -------------------------
  // Phrase 3 - bright ending
  // -------------------------
  {A5, 160, 45},
  {B5, 160, 45},
  {C6, 180, 45},
  {E6, 320, 120},

  // -------------------------
  // Final confirmation
  // -------------------------
  {C6, 180, 50},
  {E6, 180, 50},
  {G6, 500, 150},

  // Final high confirmation
  {E6, 180, 50},
  {G6, 700, 500}
};


// =====================================================
// DS18B20
// =====================================================
OneWire oneWire(DS18B20_PIN);
DallasTemperature sensors(&oneWire);

#define TARGET_TEMP 30.0   // Water Temperature Set Value 
#define FEEDBACK_TEMP 28.0 //Turn ON Heater if less Temp.

// =====================================================
// SAFETY
// =====================================================
#define MAX_CURRENT 10.0 // Set Trip Current

#define MAX_FILL_TIME  (3UL * 60UL * 1000UL)
#define MAX_HEAT_TIME  (10UL * 60UL * 1000UL)

// =====================================================
// MOTOR TIMING
// =====================================================
#define MOTOR_LOW_TIME   3000  //fw/bw time
#define MOTOR_STOP_TIME  3000
#define DRAIN_TIME       60000
#define CAP_SHIFT_TIME   500
#define MOTOR_HIGH_TIME  3000
#define AIR_HEAT_TIME    5000

// =====================================================
// WASH MODES
// =====================================================
enum WashMode
{
  EASY,
  NORMAL,
  HARD,
  DRAIN,
  DRY
};

WashMode selectedMode = EASY;

int totalCycles = 2;
int currentCycle = 0; 

// =====================================================
// MACHINE STATES
// =====================================================
enum MachineState
{
  MENU,

  WATER_FILL,

  HEATING,

  FORWARD_LOW,

  STOP_AFTER_FORWARD,

  BACKWARD_LOW,

  STOP_AFTER_BACKWARD,

  DRAINING,

  CAPACITOR_SHIFT,

  FORWARD_HIGH,

  CYCLE_COMPLETE,

  FINISHED,

  EMERGENCY_STOP,

  AIR_HEATER,
   
  OVERLOAD
};

MachineState state = MENU;

// =====================================================
// VARIABLES
// =====================================================
unsigned long stateStartTime = 0;

float currentAmps = 0.0;
float currentTemperature = 0.0;

bool emergency = false;

// =====================================================
// ALL RELAYS OFF
// =====================================================
void allRelaysOff()
{
  digitalWrite(WATER_INTAKE, RELAY_OFF);
  digitalWrite(HEATER, RELAY_OFF);

  digitalWrite(MOTOR_FORWARD_L, RELAY_OFF);
  digitalWrite(MOTOR_BACKWARD_L, RELAY_OFF);

  digitalWrite(WATER_DRAIN, RELAY_OFF);

  digitalWrite(Air_Heater, RELAY_OFF);
  digitalWrite(CAP_SHIFT_B, RELAY_OFF);

  digitalWrite(MOTOR_FORWARD_H, RELAY_OFF);
}

// =====================================================
// CHANGE STATE
// =====================================================
void changeState(MachineState newState)
{
  state = newState;
  stateStartTime = millis();

  Serial.print("STATE -> ");

  switch (newState)
  {
    case MENU:
      Serial.println("MENU");
      break;

    case WATER_FILL:
      Serial.println("WATER FILLING");
      break;

    case HEATING:
      Serial.println("HEATING");
      break;

    case FORWARD_LOW:
      Serial.println("FORWARD LOW");
      break;

    case STOP_AFTER_FORWARD:
      Serial.println("STOP AFTER FORWARD");
      break;

    case BACKWARD_LOW:
      Serial.println("BACKWARD LOW");
      break;

    case STOP_AFTER_BACKWARD:
      Serial.println("STOP AFTER BACKWARD");
      break;

    case DRAINING:
      Serial.println("DRAINING");
      break;

    case CAPACITOR_SHIFT:
      Serial.println("CAPACITOR SHIFT");
      break;

    case FORWARD_HIGH:
      Serial.println("FORWARD HIGH");
      break;

    case CYCLE_COMPLETE:
      Serial.println("CYCLE COMPLETE");
      break;

    case FINISHED:
      Serial.println("FINISHED");
      break;

    case EMERGENCY_STOP:
      Serial.println("EMERGENCY STOP");
      break;
    case AIR_HEATER:
      Serial.println("AIR HEATER");
      break;
    case OVERLOAD:
      Serial.println("OVERLOAD");
      break;
  }
}

// =====================================================
// PRESSURE SENSOR
// HIGH = WATER NOT REACHED
// LOW  = WATER LEVEL REACHED
// =====================================================
bool pressureReached()
{
  return digitalRead(PRESSURE_PIN) == HIGH;
}

// =====================================================
// READ TEMPERATURE
// =====================================================
void readTemperature()
{
  sensors.requestTemperatures();

  float temp = sensors.getTempCByIndex(0);

  if (temp != DEVICE_DISCONNECTED_C)
  {
    currentTemperature = temp;
  }
}

// =====================================================
// READ PZEM CURRENT
// =====================================================
void readCurrent()
{
  float amps = pzem.current();
  endPower = pzem.energy();
  Serial.print("Power: ");
  Serial.print(endPower, 2);
  Consumpower =  (endPower - startPower);


  if (!isnan(amps))
  {
    currentAmps = amps;
  }

  // Serial monitor - TWO DECIMAL PLACES
  Serial.print("Current: ");
  Serial.print(currentAmps, 2);
  Serial.println(" A");

  // ===================================================
  // OVER CURRENT PROTECTION
  // ===================================================
  if (currentAmps >= MAX_CURRENT)
  {
    Serial.println("!!! OVER CURRENT !!!");

    emergency = true;

    allRelaysOff();

    changeState(OVERLOAD);
  }
}

// =====================================================
// LCD DISPLAY
// =====================================================
void updateLCD()
{
  lcd.clearBuffer();

  lcd.setFont(u8g2_font_6x10_tf);

  // ---------------------------------------------------
  // MODE
  // ---------------------------------------------------
  lcd.setCursor(0, 10);

  lcd.print("MODE: ");

  if (selectedMode == EASY)
  {
    lcd.print("Quick Wash");
  }
  else if (selectedMode == NORMAL)
  {
    lcd.print("Standard Wash");
  }
  else if (selectedMode == HARD)
  {
    lcd.print("Heavy Wash");
  }
  else if (selectedMode == DRAIN)
  {
    lcd.print("DRAIN");
  }
  else
  {
    lcd.print("DRY");
  }

  // ---------------------------------------------------
  // CYCLE
  // ---------------------------------------------------
  lcd.setCursor(0, 20);

  lcd.print("CYCLE: ");
  lcd.print(currentCycle);
  lcd.print("/");
  lcd.print(totalCycles);

  // ---------------------------------------------------
  // STATE
  // ---------------------------------------------------
  lcd.setCursor(0, 30);

  lcd.print("STATE: ");

  switch (state)
  {
    case MENU:
      lcd.print("MENU");
      break;

    case WATER_FILL:
      lcd.print("WATER FILLING");
      break;

    case HEATING:
      lcd.print("BOILING WATER");
      break;

    case FORWARD_LOW:
      lcd.print("FWD LOW");
      break;

    case STOP_AFTER_FORWARD:
      lcd.print("STOP");
      break;

    case BACKWARD_LOW:
      lcd.print("REV LOW");
      break;

    case STOP_AFTER_BACKWARD:
      lcd.print("STOP");
      break;

    case DRAINING:
      lcd.print("DRAIN");
      break;

    case CAPACITOR_SHIFT:
      lcd.print("CAP SHIFT");
      break;

    case FORWARD_HIGH:
      lcd.print("FWD HIGH");
      break;

    case CYCLE_COMPLETE:
      lcd.print("CYCLE COMPLETE");
      break;

    case FINISHED:
      lcd.print("FINISHED");
      break;

    case EMERGENCY_STOP:
      lcd.print("Timeout");
      break;
    case AIR_HEATER:
      lcd.print("AIR HEATER");
      break;
    case OVERLOAD:
      lcd.print("OVERLOAD");
      break;
  }

  // ---------------------------------------------------
  // TEMPERATURE
  // ---------------------------------------------------
  lcd.setCursor(0, 42);

  lcd.print("TEMP: ");
  lcd.print(currentTemperature, 1);
  lcd.print(" C");

  // ---------------------------------------------------
  // CURRENT
  // TWO DECIMAL PLACES
  // ---------------------------------------------------
  lcd.setCursor(0, 54);

  lcd.print("CURRENT: ");
  lcd.print(currentAmps, 2);
  lcd.print("A");

  lcd.sendBuffer();
}





// =====================================================
// SETUP
// =====================================================
void setup()
{
  Serial.begin(115200);
  lcd.begin();
  welcomeAnimation();
  delay(500);
  // ===================================================
  // RELAYS
  // ===================================================
  pinMode(WATER_INTAKE, OUTPUT);
  pinMode(HEATER, OUTPUT);

  pinMode(MOTOR_FORWARD_L, OUTPUT);
  pinMode(MOTOR_BACKWARD_L, OUTPUT);

  pinMode(WATER_DRAIN, OUTPUT);

  pinMode(Air_Heater, OUTPUT);
  pinMode(CAP_SHIFT_B, OUTPUT);

  pinMode(MOTOR_FORWARD_H, OUTPUT);
  pinMode(BUZZER, OUTPUT);  // BUZZER Tune
  digitalWrite(BUZZER, LOW);

  allRelaysOff();

  // ===================================================
  // PRESSURE SENSOR
  // External 4.7K pull-up to 3.3V
  // ===================================================
  pinMode(PRESSURE_PIN, INPUT);

  pinMode(ENC_SW, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_CLK, INPUT_PULLUP);

  // Initial encoder state
  lastState = (digitalRead(ENC_CLK) << 1) |
               digitalRead(ENC_DT);

  Serial.println("Encoder Ready");
   buzzerBeep(2, 200, 80);

  // Start in EASY mode
  selectedMode = EASY;

  // ===================================================
  // DS18B20
  // ===================================================
  sensors.begin();

  // ===================================================
  // PZEM
  // ===================================================
  PZEMSerial.begin(
    9600,
    SERIAL_8N1,
    PZEM_RX,
    PZEM_TX
  );
// SENSOR TASK - CORE 0
  // Temperature + PZEM Current
  // ===================================================
  xTaskCreatePinnedToCore(
    SensorTask,          // Task function
    "SensorTask",        // Task name
    4096,                // Stack size
    NULL,                // Parameter
    1,                   // Priority
    &SensorTaskHandle,   // Task handle
    0                    // Core 0
  );
  // ===================================================
  // LCD
  // ===================================================

  Serial.println();
  Serial.println("==============================");
  Serial.println("ESP32 WASHING MACHINE CONTROL");
  Serial.println("==============================");

  Serial.println("System Ready");

  changeState(MENU);
}

// =====================================================
// MAIN LOOP
// =====================================================
void loop()
{
  // ===================================================
  // ENCODER
  // ===================================================
  //readEncoder();

  // ===================================================
  // TEMPERATURE
  // ===================================================
 // readTemperature();

  // ===================================================
  // PZEM CURRENT
  // ===================================================
  //readCurrent();

    // ===================================================
  // LCD UPDATE EVERY 500ms
  // ===================================================
  static unsigned long lastLCD = 0;

  if (millis() - lastLCD >= 500)
  {
    lastLCD = millis();
    if (state == FINISHED)
    {
      finishedWashDisplay();

      if(tunetime==true){buzzerBeep(5, 70, 50);buzzerBeep(2, 00, 100);buzzerBeep(5, 70, 50);buzzerBeep(2, 00, 100);buzzerBeep(5, 70, 50);buzzerBeep(2, 00, 100);buzzerBeep(5, 70, 50);tunetime=false;}
      
    }
    else{updateLCD();}
    
  }
  // ===================================================
  // MENU
  // ===================================================
  if (state == MENU)
  {
    readEncoder();
    allRelaysOff();

    if (encoderPressed())
    { 
      buzzerBeep(1, 200, 200);
      startProgram();
    }

    return;
  }
    // ===================================================
  // EMERGENCY STOP
  // ===================================================
  if (state == EMERGENCY_STOP)
  {
    allRelaysOff();

    delay(100);

    return;
  }

  if(selectedMode == EASY)
  {
    RunEasyMode();
  }
  else if(selectedMode == NORMAL)
  {
    RunNormalMode();
  }
  else if(selectedMode == HARD)
  {
    RunHardMode();
  }
  else if(selectedMode == DRAIN)
  {
    Drainmode();
  }
  else
  { 
    Drymode();
  }
}




// =====================================================
// WELCOME ANIMATION
// ST7920 128x64
// =====================================================
void welcomeAnimation()
{

  // ---------------------------------------------------
  // STEP 3: WASHING MACHINE
  // ---------------------------------------------------
  lcd.clearBuffer();

  lcd.setFont(u8g2_font_helvB12_tf);

  const char *text5 = "WASHING";
  int width5 = lcd.getStrWidth(text5);

  lcd.drawStr((128 - width5) / 2, 25, text5);

  const char *text6 = "MACHINE";
  int width6 = lcd.getStrWidth(text6);

  lcd.drawStr((128 - width6) / 2, 43, text6);

  lcd.setFont(u8g2_font_6x10_tf);

  const char *text7 = "Initializing...";
  int width7 = lcd.getStrWidth(text7);

  lcd.drawStr((128 - width7) / 2, 58, text7);

  lcd.sendBuffer();

  delay(1200);


  // ---------------------------------------------------
  // STEP 4: READY
  // ---------------------------------------------------
  lcd.clearBuffer();

  lcd.setFont(u8g2_font_helvB14_tf);

  const char *text8 = "READY";

  int width8 = lcd.getStrWidth(text8);

  lcd.drawStr((128 - width8) / 2, 30, text8);

  lcd.setFont(u8g2_font_6x10_tf);

  const char *text9 = "Select Wash Mode";
  int width9 = lcd.getStrWidth(text9);

  lcd.drawStr((128 - width9) / 2, 48, text9);

  lcd.sendBuffer();

  delay(1000);

  // Clear before entering MENU
  lcd.clearBuffer();
  lcd.sendBuffer();
}

