void ForwardBackwardFunction()
{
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

      changeState(STOP_AFTER_FORWARD);

      return;
    }
  }

  // ===================================================
  // STOP AFTER FORWARD
  // ===================================================
  if (state == STOP_AFTER_FORWARD)
  {
   allRelaysOffexceptwater();

    if (millis() - stateStartTime >= MOTOR_STOP_TIME)
    {
      changeState(BACKWARD_LOW);

      return;
    }
  }

  // ===================================================
  // BACKWARD LOW
  // ===================================================
  if (state == BACKWARD_LOW)
  {
    digitalWrite(MOTOR_FORWARD_L, RELAY_OFF);
    digitalWrite(MOTOR_BACKWARD_L, RELAY_ON);

    if (millis() - stateStartTime >= MOTOR_LOW_TIME)
    {
      digitalWrite(MOTOR_BACKWARD_L, RELAY_OFF);

      changeState(STOP_AFTER_BACKWARD);

      return;
    }
  }

  // ===================================================
  // STOP AFTER BACKWARD
  // ===================================================
  if (state == STOP_AFTER_BACKWARD)
  {
   allRelaysOffexceptwater();

    if (millis() - stateStartTime >= MOTOR_STOP_TIME)
    {
      // One complete cycle finished
      motorLoopCount++;

      // =================================================
      // IF 5 CYCLES COMPLETED
      // =================================================
      if (motorLoopCount >= 2)
      {
        motorLoopCount = 0;

        changeState(DRAINING);
      }
      else
      {
        // =================================================
        // LESS THAN 5 → START NEXT CYCLE
        // =================================================
        changeState(FORWARD_LOW);
      }

      return;
    }
  }
}

void allRelaysOffexceptwater()
{
  digitalWrite(WATER_INTAKE, RELAY_OFF);
  //digitalWrite(HEATER, RELAY_OFF);

  digitalWrite(MOTOR_FORWARD_L, RELAY_OFF);
  digitalWrite(MOTOR_BACKWARD_L, RELAY_OFF);

  digitalWrite(WATER_DRAIN, RELAY_OFF);

  digitalWrite(Air_Heater, RELAY_OFF);
  digitalWrite(CAP_SHIFT_B, RELAY_OFF);

  digitalWrite(MOTOR_FORWARD_H, RELAY_OFF);
}