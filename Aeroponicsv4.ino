/*
  This module runs all physical electronic outputs.
  -Pump cylces on every 2 minutes for 30 seconds before shutdown
  connected to Digital Pin 0
  -LED lights will remain on for a period full 24 hours for
  the vegitative phase connected to Digital Pin 3 and 4
  -LED lights will need to transition to a X hour day/night
  cycle and enable additional blue LED strips connected to
  Digital Pin 5

*/
//counter variables 
int timer = 0;
int clockSecond = 0;
int clockMinute = 0;
int clockHour = 0;
int clockDay = 0;
int clockWeek = 0;
String cycleSelect;
int cycleWeek = 0;
String lightSelect;
int bluelight =0;
int counterCycle = 1; //pump cycle optimizing variable

//Digital pin assignments and initialization
int lightGrowPrimaryRed =2; //use digital pin 2 for primary red light
int lightGrowBlue = 3;  //use digitial pin 3 for pumping switch
int lightGrowRed = 4;   //use digital pin 4 for grow light swtich. these strings of red lights are only on during the vegitative phase
int lightFlowerBlue = 5;   //use digital pin 5 for blue light switch
int lightPruning = 6; // use digital pin 7 for blue light pruning function

int waterPump = 7;  //use ditital pin 6 for water pump switch

int fanIngress = 8; // use digital pin 8 for ingress fan control
int fanEgress = 9; // use digital pin 9 for egress fan control

int switchBlueLight = 10; //use digital pin 10 to control changing lighting phases from vegitative to flowering and back
int switchGrowLightPhase = 11; // use digital pin 11 to enable/disable Blue Light Pruning aparatis. initial configuration is off
int switchFanControl = 12; // use digital pin 12 to enable disable fan control. initial configuration is off



//SLT lighting variables
boolean newSwitchStateSLT = LOW;
boolean oldSwitchStateSLT= LOW;
boolean LEDstatusSLT = LOW;

//fan control variables
boolean newSwitchSateFan = LOW;
boolean oldSwitchStateFan = LOW;
boolean fanStatus = LOW;

void setup() {

  Serial.begin(9600);
  Serial.println("--Start Serial Monitor SEND_RCVE --:");
// pinmode setup for 
  pinMode(lightGrowBlue, OUTPUT);
  pinMode (lightGrowRed, OUTPUT);
  pinMode (lightFlowerBlue, OUTPUT);
  
  pinMode (waterPump, OUTPUT);
 
  pinMode (fanIngress, OUTPUT);
  pinMode (fanEgress, OUTPUT);
  
  pinMode (switchGrowLightPhase, INPUT);
  pinMode (switchBlueLight, INPUT);
  pinMode (switchFanControl, INPUT);


    pinMode(lightPruning, OUTPUT);  
    digitalWrite(lightPruning,LOW); //turn SLT array off by default
 
    pinMode(switchBlueLight, INPUT); 

  //self test of all components upon startup
  digitalWrite(lightGrowBlue, HIGH);
  digitalWrite(lightGrowRed, HIGH);
  digitalWrite(lightFlowerBlue, HIGH);

  delay(2000); //wait 2 seconds before shutting entering routine

  digitalWrite(lightGrowBlue, LOW);
  digitalWrite(lightGrowRed, LOW);
  digitalWrite(lightFlowerBlue, LOW);

/*Fans enabled from initiation of code. Version 3 code allows for disabling/enabling the fans. However, 
 * they are not independently controled due to wiring constraints in the hardware
*/
  digitalWrite(fanIngress, HIGH);
  digitalWrite(fanEgress, HIGH);

  Serial.print("--End of initialization--");
}

void loop() {
  /*
     Aeroponics lighting and pump timer code
     clock timer works off miliseconds and converts to second, minutes, hours, days, weeks.
     this information is then used by the functions vegCycle and flowerCycle to count down to
     4 weeks and transition to the flowering cycle, turning the lights off for 6 hours as well
     as enabling additional blue spectrum lighting during the day cycle. The pumpCycle function
     controls switching the pump on every 2 minutes and then delaying for a period of time before
     switching the pump off again and resuming the application.
  */
  newSwitchStateSLT = digitalRead(switchBlueLight);
  if (newSwitchStateSLT == HIGH){
    blueLightPruning();
  }

  newSwitchStateFan = digitalRead(switchFanControl);
    if (newSwtichStateFan == HIGH){
      fanControl();
    }

  timer++;
  if (timer == 7) {   //timer must be changed and tested for accuracy if additional code is added
    clockSecond++;
    timer = 0;
  }
  if (clockSecond == 60) {
    clockMinute++;
    clockSecond = 0;
  }
  if (clockMinute == 60) {
    clockHour++;
    clockMinute = 0;
  }
  if (clockHour == 24) {
    clockDay++;
    clockHour = 0;
  }
  if (clockDay == 7) {
    clockWeek++;
    clockDay = 0;
  }
 
      Serial.print(clockMinute % 2), Serial.println("");
      Serial.print("clockSecond = " ), Serial.print(clockSecond), Serial.println("");
      Serial.print("ClockMinute = " ), Serial.print(clockMinute), Serial.println("");
       Serial.print("Timer = " ), Serial.print(timer), Serial.println("");
      //Select day/night cycle pattern
      cycleWeek = clockWeek;
      bool cycleSelect = (cycleWeek <= 3);

  switch (cycleSelect) {
  case true:
    vegCycle();
      break;
    case false:
      flowerCycle();
      break;
  }

  //Call pump function
  pumpCycle();


}

/*all function calls below this point*/

void blueLightPruning(){
  // Blue light pruning function enables and disables the Selective Light Training aparatis
   
      if ( newSwitchStateSLT != oldSwitchStateSLT ) 
    {
       // has the button switch been closed?
       if ( newSwitchStateSLT == HIGH )
       {
           if ( LEDstatusSLT == LOW ) { digitalWrite(lightPruning, HIGH);  LEDstatusSLT = HIGH; }
           else                    { digitalWrite(lightPruning, LOW);   LEDstatusSLT = LOW;  }
       }
       oldSwitchStateSLT = newSwitchStateSLT;
    }  

}

void fanControl(){
  // Blue light pruning function enables and disables the Selective Light Training aparatis
   
      if ( newSwitchStateFan != oldSwitchStateFan ) 
    {
       // has the button switch been closed?
       if ( newSwitchStateFan == HIGH )
       {
           if ( fanStatus == LOW ) { digitalWrite(fanIngress, HIGH); digitalWrite(fanEgress, HIGH); LEDstatusSLT = HIGH; }
           else                    { digitalWrite(fanIngress, LOW);  digitalWrite(fanEgress, LOW); LEDstatusSLT = LOW;  }
       }
       oldSwitchStateSLT = newSwitchStateSLT;
    }  

}
void pumpCycle() {
  // Nutrient Pump Cycle Function
  int pumpTime = 0;

  pumpTime = clockMinute % 2 ;
  Serial.print("pumptime variable ="), Serial.print(pumpTime), Serial.println("");

  
 switch (counterCycle){
    case 1:     //evaluate if the pump should be turned on and passed to the next case or leave disabled
      if (pumpTime == 0 && clockSecond == 0) {
        digitalWrite(waterPump, HIGH), Serial.print("Nutrient pump is active"), Serial.println("");
        counterCycle++;
      }  
        break;
      
    case 2:     //determine if pump has been enabled for 30 seconds
      if (pumpTime == 0 && clockSecond ==30) {
        counterCycle++;
      }
        break;
      
    case 3:     //determine if pump has been enabled for 30 seconds and disables the pump. resets counterCycle if the time has elapsed
       if (pumpTime == 0 && clockSecond == 31) {
        digitalWrite(waterPump, LOW), Serial.print("Nutrient pump is inactive"), Serial.println("");
        counterCycle =1;
        }
       break;
       
 }
 
 /* if (pumpTime == 0 && clockSecond <= 30) {
    digitalWrite(waterPump, HIGH), Serial.print("Nutrient pump is active"), Serial.println("");
   }
  else {
    digitalWrite(waterPump, LOW), Serial.print("Nutrient pump is inactive"), Serial.println("");
  }
  pumpTime = 0;
*/
}
void vegCycle() {
  // This function defines the always on Day lighting schedule for the vegitating period
  digitalWrite(lightGrowBlue, HIGH);
  digitalWrite(lightGrowRed, HIGH);
  Serial.print("Grow Lights are on"), Serial.println("");
}
void flowerCycle() {
  //This function controls the lighting for the day/night cycle for the flowering period
  //evaluate clockHour with a boolean expression and use in switch

  int cycleLight = 0;

  cycleLight = clockHour;
  bool lightSwitch = (cycleLight <= 17);

  switch (lightSwitch) {
    case true:
      digitalWrite(lightGrowBlue, HIGH);
      digitalWrite(lightGrowRed, HIGH);
      Serial.print("Grow Lights are on. Flowering Cycle"), Serial.println("");
      break;
    case false:
      digitalWrite(lightGrowBlue, LOW);
      digitalWrite(lightGrowRed, LOW);
      Serial.print("Grow lights are off. Flowering Cycle"), Serial.println("");
      break;
  }
} 


