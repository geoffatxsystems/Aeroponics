int lightPruning = 6;
int switchBlueLight = 10;
 
// variables to hold the new and old switch states
boolean oldSwitchStateSLT = LOW;
boolean newSwitchStateSLT = LOW;
 
boolean LEDStatusSLT = LOW;
 
void setup() 
{
    Serial.begin(9600);
    Serial.print("Sketch:   ");   Serial.println(__FILE__);
    Serial.print("Uploaded: ");   Serial.println(__DATE__);
    Serial.println(" ");
 
    pinMode(lightPruning, OUTPUT);  
    digitalWrite(lightPruning,LOW); 
 
    pinMode(switchBlueLight, INPUT); 
}
 
void loop()
{
    newSwitchStateSLT = digitalRead(switchBlueLight);
 
    if ( newSwitchStateSLT != oldSwitchStateSLT ) 
    {
       // has the button switch been closed?
       if ( newSwitchStateSLT == HIGH )
       {
           if ( LEDStatusSLT == LOW ) { digitalWrite(lightPruning, HIGH);  LEDStatusSLT = HIGH; }
           else                    { digitalWrite(lightPruning, LOW);   LEDStatusSLT = LOW;  }
       }
       oldSwitchStateSLT = newSwitchStateSLT;
    }   
}
