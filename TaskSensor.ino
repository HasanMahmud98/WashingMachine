


void SensorTask(void *parameter)
{
  for (;;)
  {

    // Button pressed (LOW because INPUT_PULLUP)
  if (digitalRead(ENC_SW) == LOW)
  {
    if (!buttonPressed)
    {
      buttonPressed = true;
      buttonPressTime = millis();
    }

    // Held for more than 2 seconds
    if (millis() - buttonPressTime >= 2000)
    {
      Serial.println("Button held > 2 seconds");
      Serial.println("Resetting ESP32...");
      buzzerBeep(1, 200, 200);
      delay(100);
      allRelaysOff();
      ESP.restart();
    }
  }
  else
  {
    // Button released
    buttonPressed = false;
  }
    // ================================================
    // TEMPERATURE
    // ================================================
    readTemperature();
    if ((state == FORWARD_LOW || state == BACKWARD_LOW)&&(selectedMode == NORMAL || selectedMode == HARD))
    {
      ///
      if (currentTemperature < FEEDBACK_TEMP)
      {
        digitalWrite(HEATER, RELAY_ON);
      }
      else if(TARGET_TEMP < currentTemperature)
      {
        digitalWrite(HEATER, RELAY_OFF);
      }
    }
    else if (state == DRAINING)
    {
      digitalWrite(HEATER, RELAY_OFF);
    }
    

    // ================================================
    // PZEM CURRENT
    // ================================================
    readCurrent();

    // Run sensor reading every 200 ms
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}




// =====================================================
// FINISHED WASH DISPLAY
// =====================================================
void  finishedWashDisplay()
{
  lcd.clearBuffer();

  // ---------------------------------------------------
  // TITLE
  // ---------------------------------------------------
  lcd.setFont(u8g2_font_helvB10_tf);

  const char *title = "WASH COMPLETE";
  int titleWidth = lcd.getStrWidth(title);

  lcd.drawStr((128 - titleWidth) / 2, 11, title);


  // ---------------------------------------------------
  // FINISHED
  // ---------------------------------------------------
  lcd.setFont(u8g2_font_6x10_tf);

  lcd.drawStr(5, 24, "STATUS:");

  lcd.setFont(u8g2_font_helvB10_tf);
  lcd.drawStr(55, 24, "FINISHED");


  // ---------------------------------------------------
  // CONSUME POWER
  // ---------------------------------------------------
  lcd.setFont(u8g2_font_6x10_tf);

  lcd.drawStr(5, 37, "CONSUME POWER");


  // ---------------------------------------------------
  // ENERGY VALUE
  // ---------------------------------------------------
  lcd.setFont(u8g2_font_helvB12_tf);

  lcd.setCursor(25, 52);
  lcd.print(Consumpower, 2);
  lcd.print(" kWh");


  // ---------------------------------------------------
  // THANK YOU
  // ---------------------------------------------------
  lcd.setFont(u8g2_font_6x10_tf);

  const char *msg = "Thank You!";
  int msgWidth = lcd.getStrWidth(msg);

  lcd.drawStr((128 - msgWidth) / 2, 63, msg);

  lcd.sendBuffer();
}



void playNote(int frequency, int duration, int gap) {

  if (frequency > 0) {
    tone(BUZZER, frequency, duration);
  }

  delay(duration);

  noTone(BUZZER);

  delay(gap);
}


void washingFinishedSound() {

  int count = sizeof(melody) / sizeof(melody[0]);

  for (int i = 0; i < count; i++) {

    playNote(
      melody[i].freq,
      melody[i].duration,
      melody[i].gap
    );
  }

  noTone(BUZZER);
}


