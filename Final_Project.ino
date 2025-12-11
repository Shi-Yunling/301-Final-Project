//12/11/2025
//Glenn Webb-Lopez and Yuling Shi


#include <Servo.h>
#include <LiquidCrystal.h>
#include <RTClib.h>

// servos set up
Servo servo1,servo2,servo3,servo4,servo5;

//LCD setup
LiquidCrystal lcd(12,11,10,9,8,7);

// Real-time-clock (rtc) from an alternate library to help the servos reaction time
// so I don't use delay
RTC_DS3231 rtc;

//Keypad pins on digital side of arduino
//rows ->PC7, PC5,PC3,PC1(digital 30,32,34,36)
//cols -> PC6,PC4,PC2,PC0(digital 31,33,35,37)
const uint8_t rowBits[4] = {7, 5, 3, 1}; //PORTC bit numbers for rows
const uint8_t colBits[4] = {6, 4, 2, 0}; //PORTC bit numbers for cols

//keypad layouty
char keys[4][4] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
// used to define actions from inputs in the keypad
void (*actions[256])() = { NULL };



//timer counters for FSR and scanning the last key pressed
unsigned long lastFsr=0;
unsigned long lastKeyScan =0;
unsigned int fsrValue = 0;

// ADC setup for FSR 
void initADC() { //initialize ADC
  ADMUX = (1 << REFS0)|(1<<MUX0); //AVCC, at A1 on Arduino
  ADCSRA =(1<<ADEN) |(1<<ADPS2)|(1<<ADPS1)|(1<<ADPS0); //enable prescaler at 128
}

unsigned int readADC(){
  ADCSRA |= (1<< ADSC); //start conversion
  while (ADCSRA & (1<<ADSC)); //wait for completion
  return ADC;
}
// this helps run values to the killswitch analog to determine on/off
unsigned int readADCchannel(uint8_t ch){
  uint8_t oldADMUX=ADMUX;// save setiings
  ADMUX = (1<<REFS0)|ch;//set AVCC ref+channel

  ADCSRA |= (1<<ADSC);// starts conversion
  while (ADCSRA & (1<<ADSC));// waits for it
  unsigned int val=ADC;

  ADMUX = oldADMUX;//restores the ADC setup
  return val;
}

//USART0 registers for direct outputs------------*study more
volatile unsigned char* myUCSR0A = (unsigned char*)0x00C0;
volatile unsigned char* myUCSR0B = (unsigned char*)0x00C1;
volatile unsigned char* myUBRR0H = (unsigned char*)0x00C5;
volatile unsigned char* myUBRR0L = (unsigned char*)0x00C4;
volatile unsigned char* myUDR0 = (unsigned char*)0x00C6;

//USART0 initialization---------------------*study more
void initUSART0(unsigned long baud){
  unsigned int ubrr = (F_CPU/16/baud-1);
  *myUBRR0H = (unsigned char)(ubrr>>8);
  *myUBRR0L=(unsigned char)ubrr;
  *myUCSR0B=(1<<3)|(1<<4);//RXEN0|TXEN0
  *myUCSR0A=0;
}

//instead of using serial.writeln, i'm using character/string sending
void putChar(char c){
  while (!(*myUCSR0A & (1<<5))); //waits for UDRE0
  *myUDR0 = (unsigned char)c;
}
//string sender
void putString(const char* s){
  for (size_t i=0;s[i] != '\0'; i++) putChar(s[i]);
 
  putChar('\n');
}
void putPrintf(const char* fmt, char val) {
  char buf[32];
  snprintf(buf, sizeof(buf), fmt, val);
  putString(buf);
}

//LCD messanger
void message(const char* msg){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(msg);
}

//individual finger movement and GESTURESSSS!! 
//We used millis() in order to help with the timing smoothness of the servos.

//originally the Thumb, but I used 2 different servo models, and I only had the one
//S51servo, whereas the rest are MG90S servos, that operate at 360, and so needed more work, 
//but I physically ordered  more of these without realising S51 was better.... swhat I bought.
//plus I was told I could use the full Servo.h library, so I had at it after I learned how to work it.

//movement is intended to roll down fingers, then pointed up again, starting from pointing up.
void S51servo() {
  servo1.attach(2);
  message("Moving Servo1!");
  putString("Moving Servo1!");

  servo1.write(0);
  for (unsigned long t =millis();millis()-t<800;);
  servo1.write(180);
  for (unsigned long t=millis();millis()-t<800;);
  servo1.detach();
}
//Pointer finger
void pointF(){
  message("Servo2 moving");
  putString("Moving Servo2");

  servo2.attach(3);
  servo2.write(70);
  for (unsigned long t = millis(); millis()-t<1000;);
  servo2.write(90);
  for(unsigned long t = millis(); millis()-t<300;);
  servo2.write(110);
  for (unsigned long t= millis();millis()-t<1000;);
  servo2.write(90);
  for(unsigned long t=millis(); millis()-t<300;);

  servo2.detach();
}

//Traffic finger
void indexF(){
  message("Moving Servo3");
  putString("Moving servo3");

  servo3.attach(4);
  servo3.write(70);
  for(unsigned long t = millis(); millis() - t <1000;);
  servo3.write(90);
  for (unsigned long t = millis(); millis()-t<300;);
  servo3.write(110);
  for (unsigned long t = millis(); millis()-t<1000;);
  servo3.write(90);
  for (unsigned long t=millis();millis()-t<300;);
  servo3.detach();
}

//Ring finger
void ringF(){
  message("Moving Servo4");
  putString("Moving servo4");

  servo4.attach(5);
  servo4.write(70);
  for(unsigned long t = millis(); millis() - t <1000;);
  servo4.write(90);
  for (unsigned long t = millis(); millis()-t<300;);
  servo4.write(110);
  for (unsigned long t = millis(); millis()-t<1000;);
  servo4.write(90);
  for (unsigned long t=millis();millis()-t<300;);
  servo4.detach();
}
//Pinky finger
void pinkyF(){
  message("Moving Servo5");
  putString("Moving Servo5");

  servo5.attach(6);
   servo5.write(70);
  for(unsigned long t = millis(); millis() - t <1000;);
  servo5.write(90);
  for (unsigned long t = millis(); millis()-t<300;);
  servo5.write(110);
  for (unsigned long t = millis(); millis()-t<1000;);
  servo5.write(90);
  for (unsigned long t=millis();millis()-t<300;);
  servo5.detach();
}

//GESTURE! Praise the sun!****
//peace sign
void peaceS(){
  message("PEACE SIGN :)");
  putString("Making a peace sign");

  servo1.attach(2);
  servo4.attach(5);
  servo5.attach(6);

  servo1.write(0);
  servo4.write(70);
  servo5.write(70);
  for (unsigned long t = millis(); millis()-t<800;);

  servo1.write(180);
  servo4.write(90);
  servo5.write(90);
  for (unsigned long t=millis();millis()-t<300;);

  servo4.write(110);
  servo5.write(110);
  for(unsigned long t= millis(); millis()-t<800;);

  servo4.write(90);
  servo5.write(90);
  for(unsigned long t =millis();millis()-t<300;);

  servo1.detach();
  servo4.detach();
  servo5.detach();
}
void rockOn(){
  message("YOU ROCK! ,l,,l");
  putString("rocking out!!");

  servo3.attach(4);
  servo4.attach(5);

  servo3.write(70);
  servo4.write(70);
  for (unsigned long t = millis(); millis()-t<800;);

  servo3.write(90);
  servo4.write(90);
  for(unsigned long t=millis();millis()-t<300;);

  servo3.write(110);
  servo4.write(110);
  for (unsigned long t = millis(); millis()-t<800;);

  servo3.write(90);
  servo4.write(90);
  for(unsigned long t=millis();millis()-t<300;);

  servo3.detach();
  servo4.detach();
  
}
//FSR Sensorrrrr, for pressure
void FSR(){
  fsrValue = readADC();
  lcd.setCursor(0,1);
  lcd.print("FSR: ");
  lcd.print(fsrValue);
  lcd.print("    ");// four spaces to clear the value.
  if (fsrValue >= 800) {
    putString("FSR HIGH: stopping servos");
    // detach all servos immediately
    servo1.detach(); servo2.detach(); servo3.detach(); servo4.detach(); servo5.detach();
    message("HIGH PRESSURE");
  }
}

//keypad
char scanKeypad(){
  for(uint8_t r =0; r<4;r++){
    uint8_t portc = PORTC;
    for(uint8_t i =0; i<4;i++) portc |= (1<<rowBits[i]);
    portc &= ~(1<<rowBits[r]);
    PORTC = portc;
    for (volatile uint8_t k=0;k <5;++k) asm volatile("nop");
    
    for (uint8_t c=0;c<4;c++){
      if (!(PINC & (1<<colBits[c]))){
        for (uint8_t i = 0; i < 4; ++i) PORTC |= (1 << rowBits[i]);
        return keys[r][c];
      }
    }
  }
  for (uint8_t i = 0; i < 4; ++i) PORTC |= (1 << rowBits[i]);
  return 0;
}

//checks if power is on or kill switch off
void isPowerOn(){
int power = readADCchannel(0); //A0 on Arduino
bool isOn =(power>400); //threshold is around 0.5V

static bool wasOn = false;

  if (!isOn){ // if its not on
   putString("Servo(s) power supply OFF");
  message("SERVOS OFF");
  for (unsigned long t = millis(); millis()-t<5000;);// delay 5 seconds to avoid spam
  }
  else{
    if(!wasOn){// if it was on it should print only once.
    putString("Servo(s) are ON");
    message("SERVOS ON");
    }
  }
  wasOn = isOn;
  for (unsigned long t = millis(); millis()-t<500;);
}

//SETUP---------------------
void setup(){
  lcd.begin(16,2);
  lcd.clear();
  lcd.print("System Ready");

  rtc.begin();
  initADC();
  initUSART0(9600); // initializes the USART0 at 9600 baud
  uint8_t ddrc = DDRC;
  uint8_t portc = PORTC;
  //set row DDR bits to outputs
  for (uint8_t i = 0; i < 4; ++i) ddrc |= (1 << rowBits[i]);
  //set col DDR bits to inputs(clear)
  for (uint8_t i = 0; i < 4; ++i) ddrc &= ~(1 << colBits[i]);
  //set pull-ups for columns(PORTC bit=1)
  for (uint8_t i = 0; i < 4; ++i) portc |= (1 << colBits[i]);
  //set rows HIGH initially
  for (uint8_t i = 0; i < 4; ++i) portc |= (1 << rowBits[i]);

  DDRC = ddrc;
  PORTC = portc;


//actions table
actions['1'] = S51servo;
actions['2'] = pointF;
actions['3'] = indexF;
actions['4'] = ringF;
actions['5'] = pinkyF;
actions['A'] = peaceS;
actions['B'] = rockOn;
}

//MAIN LOOP------------------------------
void loop(){

  isPowerOn();
  unsigned long now = millis();
  char key = scanKeypad();

if (actions[key]) actions[key]();


  if (now - lastFsr>= 200){
    FSR();
    lastFsr=now;
  }
}

