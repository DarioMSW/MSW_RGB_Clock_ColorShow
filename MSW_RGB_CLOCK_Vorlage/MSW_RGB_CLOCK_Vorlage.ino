/******************************************************************************/
/*Pinbelegung Arduino**********************************************************/
/******************************************************************************/
//RGB-Rot
#define PIN_LED_ROT   3 // Nicht verändern!!
//RGB-Grün
#define PIN_LED_GRUEN 5 // Nicht verändern!!
//RGB-Blau
#define PIN_LED_BLAU  6 // Nicht verändern!!



/******************************************************************************/
/*SETUP************************************************************************/
/******************************************************************************/
void setupClock(void){
  //Füge hier Code ein, der zu Beginn 1x ausgeführt werden soll.
  //Die Pins werden schon richtig gesetzt, diese musst du hier nicht
  //erneut setzen. Es ist gut möglich, dass du hier nichts einfügen musst.
  //ACHTUNG: verwende die Funktionen:
  // - delayClock(int ms) um in setupClock zu warten
  // - analogWriteClock(uint8_t pin, int val) um in setupClock etwas auszugeben

  analogWriteClock(PIN_LED_GRUEN, 255);   //Beispiel
  delayClock(3000);                       //Beispiel
}

/******************************************************************************/
/*ALARM************************************************************************/
/******************************************************************************/
void loopAlarm(void) {
  //Füge hier Code ein, der wiederholt wird, solange Alarm ein ist.
  //ACHTUNG: verwende die Funktionen:
  // - delayClock(int ms) um in loopAlarm zu warten
  // - analogWriteClock(uint8_t pin, int val) um in loopAlarm etwas auszugeben

  analogWriteClock(PIN_LED_ROT, 255);   //Beispiel
  delayClock(3000);                     //Beispiel
}

/******************************************************************************/
/*SHOW*************************************************************************/
/******************************************************************************/
void loopShow(void) {
  //Füge hier Code ein der wiederholt wird, solange Show ein ist.
  //ACHTUNG: verwende die Funktionen:
  // - delayClock(int ms) um in loopShow zu warten
  // - analogWriteClock(uint8_t pin, int val) um in loopShow etwas auszugeben

  analogWriteClock(PIN_LED_BLAU, 255);  //Beispiel
  delayClock(3000);                     //Beispiel
}















































/******************************************************************************/
/*STOPP - Code unterhalb nicht verändern!! Anschauen ist erlaubt ;-) **********/
/******************************************************************************/

/******************************************************************************/
/*Eingänge: Clock --> Arduino**************************************************/
/******************************************************************************/
//Dieser Pin wird 1, wenn die LED-Show angezeigt werden soll.
#define PIN_SHOW      7 // Nicht verändern!!
//Dieser Pin wird 1, wenn der LED-Alarm angezeigt werden soll.
//Falls der Alarm-Pin und der Show-Pin gleichzeitig 1 sind,
//setzt sich der Alarm durch.
#define PIN_ALARM     2 // Nicht verändern!!

uint8_t flagAlarm = 0;
uint8_t flagShow = 0;

void delayClock(int ms){
  if(flagShow){
    delayShow(ms);
  }else if(flagAlarm){
    delayAlarm(ms);
  }else{
    delay(ms);
  }
}

void delayAlarm(int ms){
  wait(ms,-1,1);
}
void delayShow(int ms){
  wait(ms,1,0);
}

void analogWriteClock(uint8_t pin, int val){
  if(flagShow){
    analogWriteShow(pin, val);
  }else if(flagAlarm){
    analogWriteAlarm(pin, val);
  }else{
    analogWrite(pin, val);
  }
}

void analogWriteAlarm(uint8_t pin, int val){
  if(digitalRead(PIN_ALARM)){
    analogWrite(pin,val);
  }
}

void analogWriteShow(uint8_t pin, int val){
  if(!digitalRead(PIN_ALARM) && digitalRead(PIN_SHOW)){
    analogWrite(pin,val);
  }
}

void setup() {
  pinMode(PIN_SHOW, INPUT_PULLUP);
  pinMode(PIN_ALARM, INPUT_PULLUP);
  pinMode(PIN_LED_ROT, OUTPUT);
  pinMode(PIN_LED_GRUEN, OUTPUT);
  pinMode(PIN_LED_BLAU, OUTPUT);
  setupClock();
  ledOff();
}


void loop() {
  flagAlarm=1;
  while(digitalRead(PIN_ALARM)){
    //Alarm
    loopAlarm();
  }
  flagAlarm=0;
  ledOff();
  
  flagShow=1;
  while(!digitalRead(PIN_ALARM) && digitalRead(PIN_SHOW)){
    //Show
    loopShow();
  }
  flagShow=0;
  ledOff();
}
/*
ms:   time to wait
show:  0 wait only while show pin is 0
       1 wait only while show pin is 1
      -1 ignore show pin while waiting
alarm: 0 wait only while alarm pin is 0
       1 wait only while alarm pin is 1
      -1 ignore alarm pin while waiting
return: 0 = aborted, 1 = waited for ms
*/
int wait(int ms, int show, int alarm) {
  int startTime = (int)millis();
  while (1) {
    if ((alarm >= 0) && (alarm != digitalRead(PIN_ALARM))) {
      return 0;
    }
    if ((show >= 0) && (show != digitalRead(PIN_SHOW))) {
      return 0;
    }
    if ((int)millis() - startTime >= ms) {
      return 1;
    }
  }
}

void ledOff(void){
  analogWrite(PIN_LED_ROT, 0);
  analogWrite(PIN_LED_GRUEN, 0);
  analogWrite(PIN_LED_BLAU, 0);
}

