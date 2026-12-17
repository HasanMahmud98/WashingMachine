void Drainmode()
{
     // ===================================================
  // DRAINING
  // ===================================================
  if (state == DRAINING)
  {
    digitalWrite(WATER_DRAIN, RELAY_ON);
    //digitalWrite(MOTOR_BACKWARD_L, RELAY_OFF);
    //digitalWrite(MOTOR_FORWARD_L, RELAY_ON);

    if (millis() - stateStartTime >= DRAIN_TIME)
    {
      //digitalWrite(WATER_DRAIN, RELAY_OFF);
      //digitalWrite(MOTOR_FORWARD_L, RELAY_OFF);
      changeState(FORWARD_LOW);
      

      return;
    }
  }



    // ===================================================
  // FORWARD LOW
  // ===================================================
  if (state == FORWARD_LOW)
  {
    digitalWrite(MOTOR_BACKWARD_L, RELAY_OFF);
    digitalWrite(MOTOR_FORWARD_L, RELAY_ON);

    if (millis() - stateStartTime >= MOTOR_LOW_TIME)
    {
      digitalWrite(MOTOR_FORWARD_L, RELAY_OFF);

      changeState(FORWARD_HIGH);

      return;
    }
  }


    // ===================================================
  // FORWARD HIGH
  // ===================================================
  if (state == FORWARD_HIGH)
  {
    digitalWrite(MOTOR_FORWARD_L, RELAY_OFF);
    digitalWrite(MOTOR_BACKWARD_L, RELAY_OFF);

    digitalWrite(MOTOR_FORWARD_H, RELAY_ON);

    if (millis() - stateStartTime >= MOTOR_HIGH_TIME)
    {
      digitalWrite(MOTOR_FORWARD_H, RELAY_OFF);

      digitalWrite(Air_Heater, RELAY_OFF);
      digitalWrite(CAP_SHIFT_B, RELAY_OFF); 

      changeState(FINISHED);

      return;
    }
  }

  // ===================================================
  // FINISHED
  // ===================================================
  if (state == FINISHED)
  {
    allRelaysOff();
    
    Serial.println("================================");
    Serial.println("WASH PROGRAM FINISHED");
    Serial.println("================================");

    delay(100);

    return;
  } 
}
  
