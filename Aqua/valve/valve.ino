int valve =14;    //D5 relay
int onled =12;    //D6 blue led
int offled =13;   //D7 red led


void setup() {
  pinMode(valve,OUTPUT);
    pinMode(onled,OUTPUT);
      pinMode(offled,OUTPUT);
}

void loop() {
  digitalWrite(valve,HIGH);
  digitalWrite(onled,HIGH);
  digitalWrite(offled,LOW);
  delay(300000);
  digitalWrite(valve,LOW);
  digitalWrite(onled,LOW);
  digitalWrite(offled,HIGH);
  delay(300000);
}



solenoid 5min on off board
(bc547 ckt,led ckt,relay ckt,limiting resistor/diode to nodemcu,casing,hexa screws,fitting)

2nd baby kit
(pluming, lighthing,extension board,smartlife switch test,install)

marigold 
(router setup and check smartlife device,change FAN switch to protium,crimp all marigold points,remove all AC and Fan switches)

sona kajanaa
(call KLS for lights, check amazon link for protium,check blue led on amazon,say patil sir to give 3 wire on all section)

hydroponics panel
(put buck converter regulator to avoid mostfet heating, (check current flow)and check buck converter current range, cross check multimeters (both),restart when json fail)


Room
(put exhaust fan,bathroom cleaning, room cleaning,bedsheet change,blanket return to HK and change,pillow covers)


ask tousif for internet at my office and lighting

water pump for AC fitting

Peltier AC
(sensor code, relay on off, water flush, radiator outdoor)

water chiller
