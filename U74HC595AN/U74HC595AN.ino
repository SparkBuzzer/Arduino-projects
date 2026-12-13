
const int latchPin = 15;
// SH_CP pin 11
const int clockPin = 13;
// DS pin 14
const int dataPin = 12 ;


int relay=14;

byte shift1 = 0;
void updateShift1()
{
   digitalWrite(latchPin, LOW);
   shiftOut(dataPin, clockPin, MSBFIRST, shift1);
   digitalWrite(latchPin, HIGH);
}
void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(relayPin, OUTPUT);
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);

}

// the loop function runs over and over again forever
void loop() {
 
   bitClear(shift1, 1); updateShift1();
   bitClear(shift1, 2); updateShift1();  
   bitClear(shift1, 3); updateShift1();
   bitClear(shift1, 4); updateShift1();
   bitClear(shift1, 5); updateShift1();
   bitClear(shift1, 6); updateShift1();  
   bitClear(shift1, 7); updateShift1();
   digitalWrite(relay, LOW);    // turn the LED off by mak
   bitClear(shift1, 8); updateShift1();
 delay(300);                       // wait for a second
   bitSet(shift1, 1); updateShift1();
   bitSet(shift1, 2); updateShift1();
   bitSet(shift1, 3); updateShift1();
   bitSet(shift1, 4); updateShift1();
   bitSet(shift1, 5); updateShift1();
   bitSet(shift1, 6); updateShift1();
   bitSet(shift1, 7); updateShift1();
   bitSet(shift1, 8); updateShift1();
 digitalWrite(relay, HIGH);   // turn the LED on (HIGH is the voltage level)
 delay(300);                       // wait for a second
 
}
