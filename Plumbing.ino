/*
 * This code controls ball valves to divert the flow of a solution between multiple exit points before diverting back to the resevour
 *  system operates on a 5 minute cycle, with valves transitioning simultaniously
 *  between each valve to maintain pressure between transitions. the last valve will then divert flow back to the tank for the
 *  remainder of the cycle before repeating.
 * 
 * All display lines are for testing purposes. 
 */

  // Ball valve array  variables
  int valveOpen[] = {4,6,8}; // even elements represent open
  int valveClose[] = {9,5,7}; // odd elements represent close
  int valveActionOn[] = {100,250,550};//251 
  int valveActionOff[] = {1050,10300,1101};//11301
  
  // Pump varriable
  int nutPump = 10;

  //Array Modifiers
  int arrayMod =0;
  
//counter variables **reset all counter variables to 0 for upload to production controller
int timer = 0;
int clockSecond = 0;
int clockMinute = 0;

  String cycleLight;
  int cycleInt;

//variable variables
int valveSwitchOn =0;
int valveSwitchOff  =0;

void setup() {

  //initialize ball valve array as outputs
  for(int i; i<3; i++)
    {
      pinMode(valveOpen[i], OUTPUT);
      pinMode(valveClose[i], OUTPUT);
    }

  //Initialize pump
  pinMode (nutPump, OUTPUT);
  digitalWrite(valveOpen[3], HIGH);
//  delay 600;
  digitalWrite(nutPump, HIGH);  
  digitalWrite(valveOpen[3], LOW);

  //begin serial transmition
   Serial.begin(9600);
  Serial.println("--Start Serial Monitor SEND_RCVE --:");


}

void loop() {
  // 
//Timer code to count clock time  
  timer++;
  if (timer == 20) {   //timer must be changed and tested for accuracy if additional code is added
    clockSecond++;
    timer = 0;
  }
  if (clockSecond == 60) {
    clockMinute++;
    clockSecond = 0;
  }
  if (clockMinute == 5) {
    clockMinute = 0;
  }

/*
 * convert to the integer values to a string, merge the string and convert to integer. these time cycle values are used to then
 * determin whether or not to call the action functions Transision() and PowerOff(). 
 */
  cycleLight = (String(timer)+String(clockSecond)+String(clockMinute)); 
      Serial.print("CycleLight conversions "), Serial.print(cycleLight), Serial.println("");
  cycleInt = cycleLight.toInt();
  
      Serial.print("clockSecond = " ), Serial.print(clockSecond), Serial.println("");
      Serial.print("ClockMinute = " ), Serial.print(clockMinute), Serial.println("");
      Serial.print("Timer = " ), Serial.print(timer), Serial.println("");
      Serial.print("Cycle number = "), Serial.print(cycleInt), Serial.println("");


  if (cycleInt == valveActionOn[arrayMod]) {
    Transition();
  }
  if (cycleInt == valveActionOff[arrayMod]) {
    PowerOff();
  }
}

void Transition(){ 
  //transition function to open and close ball valves
  digitalWrite(valveOpen[arrayMod], HIGH);
  digitalWrite(valveClose[arrayMod], HIGH);

  Serial.print("--------open valve "), Serial.print(valveOpen[arrayMod]), Serial.print(" is on ---------"), Serial.println("");
  Serial.print("--------close valve "), Serial.print(valveClose[arrayMod]), Serial.print(" is on--------"), Serial.println("");
}

void PowerOff(){
  //cut power to the mosfets and auto increment the arrayMod variable
  digitalWrite(valveOpen[arrayMod], LOW);
  digitalWrite(valveClose[arrayMod], LOW);
   Serial.print("--------valve "), Serial.print(valveOpen[arrayMod]), Serial.print(" is off--------"), Serial.println("");
   Serial.print("--------valve "), Serial.print(valveClose[arrayMod]), Serial.print(" is off--------"), Serial.println("");
  arrayMod++;

if (arrayMod == 3){ //must change when new elements are added
  arrayMod = 0;  
  }
}
