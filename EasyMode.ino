void RunEasyMode()
{


  


  // ===================================================
  // WATER FILL
  // ===================================================
  if (state == WATER_FILL)
  {
    digitalWrite(WATER_INTAKE, RELAY_ON);

    if (millis() - stateStartTime > MAX_FILL_TIME)
    {
      Serial.println("ERROR: WATER FILL TIMEOUT");

      allRelaysOff();

      changeState(EMERGENCY_STOP);

      return;
    }

    if (pressureReached())
    {
      Serial.println("Water level reached");

      digitalWrite(WATER_INTAKE, RELAY_OFF);

      delay(200);

       changeState(FORWARD_LOW);

      return;
    }
  }


  ForwardBackwardFunction();

  // ===================================================
  // DRAINING
  // ===================================================
  if (state == DRAINING)
  {
    digitalWrite(WATER_DRAIN, RELAY_ON);
    digitalWrite(MOTOR_BACKWARD_L, RELAY_OFF);
    digitalWrite(MOTOR_FORWARD_L, RELAY_ON);

    if (millis() - stateStartTime >= DRAIN_TIME)
    {
      digitalWrite(WATER_DRAIN, RELAY_OFF);
      digitalWrite(MOTOR_FORWARD_L, RELAY_OFF);
      //changeState(FORWARD_HIGH);
      changeState(CYCLE_COMPLETE);

      return;
    }
  }

  //===============================================
  // FORWARD HIGH
  /*/ ===================================================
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

      changeState(CYCLE_COMPLETE);

      return;
    }
  }*/

  // ===================================================
  // CYCLE COMPLETE
  // ===================================================
  if (state == CYCLE_COMPLETE)
  {
    allRelaysOff();

    Serial.print("Cycle ");
    Serial.print(currentCycle);
    Serial.println(" completed");

    delay(500);

    if (currentCycle < totalCycles)
    {
      currentCycle++;

      Serial.print("Starting cycle ");
      Serial.println(currentCycle);

      changeState(WATER_FILL);
    }
    else
    {
      changeState(FINISHED);
      
    }

    return;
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