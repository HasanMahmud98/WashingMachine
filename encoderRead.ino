
// =====================================================
// HW-040 ENCODER
// ONE PHYSICAL CLICK = ONE MODE CHANGE
// Uses CLK falling edge, matching the supplied working
// encoder test code.
// =====================================================
/*void readEncoder()
{
  int currentCLKState = digitalRead(ENC_CLK);

  // Detect one complete encoder movement on CLK falling edge
  if (currentCLKState != lastCLKState)
  {
    if (currentCLKState == LOW)
    {
      if (digitalRead(ENC_DT) != currentCLKState)
      {
        // CLOCKWISE
        encoderValue--;
        if (encoderValue < 0)
          encoderValue= 5;
      }
      else
      {
        // COUNTER-CLOCKWISE
        encoderValue++;
        if (encoderValue > 5)
          encoderValue = 0;
      }

      // Convert encoder position directly to wash mode
      if (encoderValue == 0)
        selectedMode = EASY;
      else if (encoderValue == 1)
        selectedMode = NORMAL;
      else if (encoderValue == 2)
        selectedMode = HARD;
      else if (encoderValue == 3)
        selectedMode = DRAIN;
      else
        selectedMode = DRY;

      Serial.print("Encoder value: ");
      Serial.print(encoderValue);
      Serial.print(" -> Mode: ");

      if (selectedMode == EASY)
        Serial.println("EASY");
      else if (selectedMode == NORMAL)
        Serial.println("NORMAL");
      else if (selectedMode == HARD)
        Serial.println("HARD");
      else if (selectedMode == DRAIN)
        Serial.println("DRAIN");
      else
        Serial.println("DRY");
    }

    lastCLKState = currentCLKState;
  }
}*/
// =====================================================
// ENCODER BUTTON
// =====================================================
bool encoderPressed()
{
  static bool lastButtonState = HIGH;
  static unsigned long lastPressTime = 0;

  bool buttonState = digitalRead(ENC_SW);

  bool pressed = false;

  if (lastButtonState == HIGH &&
      buttonState == LOW)
  {
    if (millis() - lastPressTime > 250)
    {
      pressed = true;

      lastPressTime = millis();
    }
  }

  lastButtonState = buttonState;

  return pressed;
}




void readEncoder() {

  // Read CLK and DT
  uint8_t currentState =
      (digitalRead(ENC_CLK) << 1) |
       digitalRead(ENC_DT);

  // Create transition index
  uint8_t transition =
      (lastState << 2) | currentState;

  // Get movement
  encoderCount += encoderTable[transition];

  lastState = currentState;


  // Most mechanical encoders generate
  // 4 transitions for one detent.
  if (encoderCount >= 4) {

    encoderValue++;
    encoderCount = 0;

    if (encoderValue > 5) {
      encoderValue = 0;
    }

    Serial.print("Encoder: ");
    Serial.println(encoderValue);
     buzzerBeep(1, 200, 200);
          if (encoderValue == 0){
        selectedMode = EASY;
        totalCycles = 2;}
      else if (encoderValue == 1){
        selectedMode = NORMAL;
        totalCycles = 3;}
      else if (encoderValue == 2){
        selectedMode = HARD;
        totalCycles = 3;}
      else if (encoderValue == 3){
        selectedMode = DRAIN;
        totalCycles = 1;}
        else {
        selectedMode = DRY;
        totalCycles = 1;}
  }

  else if (encoderCount <= -4) {

    encoderValue--;
    encoderCount = 0;

    if (encoderValue < 0) {
      encoderValue = 5;
    }
    

    Serial.print("Encoder: ");
    Serial.println(encoderValue);
     buzzerBeep(1, 200, 200);
          if (encoderValue == 0){
        selectedMode = EASY;
        totalCycles = 2;}
      else if (encoderValue == 1){
        selectedMode = NORMAL;
        totalCycles = 3;}
      else if (encoderValue == 2){
        selectedMode = HARD;
        totalCycles = 3;}
      else if (encoderValue == 3){
        selectedMode = DRAIN;
        totalCycles = 1;}
        else {
        selectedMode = DRY;
        totalCycles = 1;}
  }

  

}


void buzzerBeep(int times, int onTime, int offTime)
{
  for (int i = 0; i < times; i++)
  {
    digitalWrite(BUZZER, HIGH);
    delay(onTime);

    digitalWrite(BUZZER, LOW);
    delay(offTime);
  }
}