// =====================================================
// START WASH PROGRAM
// =====================================================
void startProgram()
{
  if (selectedMode == EASY)
  {
    totalCycles = 2;
  }
  else if (selectedMode == NORMAL)
  {
    totalCycles = 3;
  }
  else if (selectedMode == HARD)
  {
    totalCycles = 3;
  }
  else if (selectedMode == DRAIN)
  {
    totalCycles = 1;
  }
    else if (selectedMode == DRY)
  {
    totalCycles = 1;
  }


  currentCycle = 1;

  emergency = false;

  Serial.println();
  Serial.println("==============================");
  Serial.println("WASH PROGRAM STARTED");
  Serial.print("MODE: ");
  startPower = pzem.energy() ;


  if (selectedMode == EASY)
  {
    Serial.println("EASY");
    changeState(WATER_FILL);
  }
  else if (selectedMode == NORMAL)
  {
    Serial.println("NORMAL");
    changeState(WATER_FILL);
  }
  else if (selectedMode == HARD)
  {
    Serial.println("HARD");
    changeState(WATER_FILL);
  }
    else if (selectedMode == DRAIN)
  {
    Serial.println("DRAIN");
    changeState(DRAINING);
  }
    else if (selectedMode == DRY)
  {
    Serial.println("DRY");
    changeState(AIR_HEATER);//AIR_HEATER
  }

  Serial.print("TOTAL CYCLES: ");
  Serial.println(totalCycles);

  Serial.println("==============================");

  allRelaysOff();

  
}