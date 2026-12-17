void Drymode(){
     // ===================================================
  // DRAINING
  // ===================================================
  if (state == AIR_HEATER)
  { //Serial.println("Dry Start");
    digitalWrite(Air_Heater, RELAY_ON);
    digitalWrite(MOTOR_BACKWARD_L, RELAY_OFF);
    digitalWrite(MOTOR_FORWARD_L, RELAY_ON);

    if (millis() - stateStartTime >= AIR_HEAT_TIME)
    {
      digitalWrite(Air_Heater, RELAY_OFF);
      digitalWrite(MOTOR_FORWARD_L, RELAY_OFF);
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