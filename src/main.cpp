#include "AiEsp32RotaryEncoder.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- Display setup ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- Rotary setup ---
#define ROTARY_ENCODER_A_PIN 20
#define ROTARY_ENCODER_B_PIN 10
#define ROTARY_ENCODER_BUTTON_PIN 21
#define ROTARY_ENCODER_VCC_PIN -1
#define ROTARY_ENCODER_STEPS 4
AiEsp32RotaryEncoder rotaryEncoder(ROTARY_ENCODER_A_PIN, ROTARY_ENCODER_B_PIN, ROTARY_ENCODER_BUTTON_PIN, ROTARY_ENCODER_VCC_PIN, ROTARY_ENCODER_STEPS);

// --- PWM LED pins ---
#define MAIN_LED_PIN 5
#define SIDE_LED_PIN 6
#define BACK_LED_PIN 7

// PWM channels
#define MAIN_CH 0
#define SIDE_CH 1
#define BACK_CH 2

// PWM settings
const int PWM_FREQ = 5000;
const int PWM_RES = 12; // 12-bit (0–4095)

// --- States ---
enum State
{
  MAIN_LIGHT,
  SIDE_LIGHT,
  BACK_LIGHT
};
State currentState = MAIN_LIGHT;

// --- Variables ---
int mainLightValue = 0;
int sideLightValue = 0;
int backLightValue = 0;

bool buttonHeld = false;
unsigned long buttonPressStart = 0;
unsigned long lastInteractionTime = 0;
bool syncMode = false;

const unsigned long HOLD_TIME_MS = 2000;
const unsigned long SYNC_HOLD_MS = 1000;

// --- Function declarations ---
void updateDisplay();
void updateLeds();
void resetAllValues();
void setAllToMax();
void fadeToValue(int targetValue);

// --- Encoder ISR ---
void IRAM_ATTR readEncoderISR()
{
  rotaryEncoder.readEncoder_ISR();
}

// --- Debounce helper ---
bool debounce()
{
  static unsigned long lastTimePressed = 0;
  if (millis() - lastTimePressed < 200)
    return false;
  lastTimePressed = millis();
  return true;
}

// --- Smooth fade effect ---
void fadeToValue(int targetValue)
{
  const int steps = 150;
  const int delayPerStep = 10; // 150 * 10 = ~1.5s fade
  int startMain = mainLightValue;
  int startSide = sideLightValue;
  int startBack = backLightValue;

  for (int i = 0; i <= steps; i++)
  {
    float t = (float)i / steps;
    mainLightValue = startMain + (targetValue - startMain) * t;
    sideLightValue = startSide + (targetValue - startSide) * t;
    backLightValue = startBack + (targetValue - startBack) * t;
    updateLeds();
    delay(delayPerStep);
  }

  mainLightValue = sideLightValue = backLightValue = targetValue;
  rotaryEncoder.setEncoderValue(targetValue);
  updateLeds();
  updateDisplay();
}

// --- Update LEDs based on current values ---
void updateLeds()
{
  int mainPWM = map(mainLightValue, 0, 100, 0, 4095);
  int sidePWM = map(sideLightValue, 0, 100, 0, 4095);
  int backPWM = map(backLightValue, 0, 100, 0, 4095);

  const float gamma = 2.2;
  mainPWM = pow(mainPWM / 4095.0, gamma) * 4095.0;
  sidePWM = pow(sidePWM / 4095.0, gamma) * 4095.0;
  backPWM = pow(backPWM / 4095.0, gamma) * 4095.0;

  ledcWrite(MAIN_CH, mainPWM);
  ledcWrite(SIDE_CH, sidePWM);
  ledcWrite(BACK_CH, backPWM);
}

// --- Update OLED display ---
void updateDisplay()
{
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  // Top row: current state and sync indicator
  display.setTextSize(1);
  display.setCursor(0, 0);

  switch (currentState)
  {
  case MAIN_LIGHT:
    display.print("Main Light");
    break;
  case SIDE_LIGHT:
    display.print("Side Light");
    break;
  case BACK_LIGHT:
    display.print("Back Light");
    break;
  }

  if (syncMode)
  {
    display.setCursor(90, 0);
    display.print("SYNC");
  }

  // Middle: current value
  display.setTextSize(2);
  display.setCursor(0, 25);
  int currentVal = 0;
  switch (currentState)
  {
  case MAIN_LIGHT:
    currentVal = mainLightValue;
    break;
  case SIDE_LIGHT:
    currentVal = sideLightValue;
    break;
  case BACK_LIGHT:
    currentVal = backLightValue;
    break;
  }
  display.print(currentVal);

  display.display();
}

// --- Reset and Max helpers ---
void resetAllValues()
{
  fadeToValue(0);
  Serial.println("All values reset to 0 (fade)");
}

void setAllToMax()
{
  fadeToValue(100);
  Serial.println("All values set to MAX (fade)");
}

// --- Setup ---
void setup()
{
  Wire.begin(1, 0);
  Serial.begin(115200);

  // Rotary
  rotaryEncoder.begin();
  rotaryEncoder.setup(readEncoderISR);
  rotaryEncoder.setBoundaries(0, 100, false);
  rotaryEncoder.setAcceleration(1000);

  // Display
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;
  }
  display.clearDisplay();

  // PWM setup
  ledcSetup(MAIN_CH, PWM_FREQ, PWM_RES);
  ledcSetup(SIDE_CH, PWM_FREQ, PWM_RES);
  ledcSetup(BACK_CH, PWM_FREQ, PWM_RES);
  ledcAttachPin(MAIN_LED_PIN, MAIN_CH);
  ledcAttachPin(SIDE_LED_PIN, SIDE_CH);
  ledcAttachPin(BACK_LED_PIN, BACK_CH);

  // Initial display
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.setTextColor(SSD1306_WHITE);
  display.println("Starting up...");
  display.display();
  delay(1000);

  updateDisplay();
  updateLeds();
}

// --- Main loop ---
void loop()
{
  bool currButtonDown = rotaryEncoder.isEncoderButtonDown();

  // --- Handle rotation ---
  if (rotaryEncoder.encoderChanged())
  {
    lastInteractionTime = millis();

    int val = rotaryEncoder.readEncoder();
    if (syncMode)
    {
      mainLightValue = sideLightValue = backLightValue = val;
    }
    else
    {
      switch (currentState)
      {
      case MAIN_LIGHT:
        mainLightValue = val;
        break;
      case SIDE_LIGHT:
        sideLightValue = val;
        break;
      case BACK_LIGHT:
        backLightValue = val;
        break;
      }
    }

    updateDisplay();
    updateLeds();
  }

  // --- Button pressed ---
  if (currButtonDown)
  {
    lastInteractionTime = millis(); // wake screen on press

    if (buttonPressStart == 0)
      buttonPressStart = millis();
    unsigned long heldFor = millis() - buttonPressStart;

    // updateDisplay();
    // updateLeds();

    if (heldFor >= SYNC_HOLD_MS && heldFor < HOLD_TIME_MS && !buttonHeld)
    {
      syncMode = true;
      updateDisplay();
    }

    if (heldFor >= HOLD_TIME_MS && !buttonHeld)
    {
      buttonHeld = true;
      if (mainLightValue == 0 && sideLightValue == 0 && backLightValue == 0)
      {
        setAllToMax();
      }
      else
      {
        resetAllValues();
      }
      syncMode = false;
      lastInteractionTime = millis();
    }
  }

  // --- Button released ---
  else
  {
    if (buttonPressStart > 0)
    {
      unsigned long heldFor = millis() - buttonPressStart;
      if (heldFor < SYNC_HOLD_MS && !buttonHeld && debounce())
      {
        // Short press → switch light
        switch (currentState)
        {
        case MAIN_LIGHT:
          currentState = SIDE_LIGHT;
          rotaryEncoder.setEncoderValue(sideLightValue);
          break;
        case SIDE_LIGHT:
          currentState = BACK_LIGHT;
          rotaryEncoder.setEncoderValue(backLightValue);
          break;
        case BACK_LIGHT:
          currentState = MAIN_LIGHT;
          rotaryEncoder.setEncoderValue(mainLightValue);
          break;
        }
        syncMode = false;
        updateDisplay();
        Serial.println("State changed");
      }
      buttonPressStart = 0;
      buttonHeld = false;
    }
  }

  // --- Screen timeout ---
  if (millis() - lastInteractionTime > 10000)
  {
    display.clearDisplay();
    display.display();
  }
}
