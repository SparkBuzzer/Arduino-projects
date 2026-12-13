#include <ArduinoJson.h>   //nidhi_singh2896  // json 5.3 library          
#include "DHT.h"
#include <OneWire.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>
//#include <BH1750FVI.h>
#include <DallasTemperature.h>
#include "CO2Sensor.h"
//char buffer[256];
//Rx = 0/
//Tx = 1/
int x;
int data1 = 2;
int latch1 = 3;
int clock1 = 4;
int data2 = 5;
int latch2 = 6;
int clock2 = 7;
int buzzer = 8;
#define DHTPIN 9      //Inner temp
#define outer_temp 11 // Outer temp 
#define inner_temp 10 // water temp 
//5v
int u1 = 12;
int u2 = 13;
//5v
int l1 = A0;
int l2 = A1;
//ph = A2
//co2 = A3
//SDA = A4
//SCL = A5
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
OneWire innertemp(inner_temp);
OneWire outertemp(outer_temp);
//BH1750FVI LightSensor(BH1750FVI::k_DevModeContLowRes);    // Create the Lightsensor instance
LiquidCrystal_I2C lcd(0x27, 20, 4);
DallasTemperature sensors1(&innertemp);
DallasTemperature sensors2(&outertemp);
float calibration_value = 23.96;
int phval = 0,ec = 0, address = 0; 
unsigned long int avgval; 
int buffer_arr[10],temp;
float frt = 0, rt = 0, rh = 0, wt=0, et=0;//Fahrenheit1=0, Fahrenheit2=0;
float rt_set=0, rh_set=0, wt_set=0, et_set=0, ph_set=0,  ec_set=0, co_set=0,ph_low,ph_high;// lux_set=0;
int lab_status = 1,lba_status = 1,uab_status = 1,uba_status = 1,ph_inc =1,ph_dec=1,ph_cal=1,l1_set,l2_set,rgb_set;
int etrt=1,rtet=1;

uint16_t lux = 0;
int td = 50;  //time delay
byte shift1 = 0, shift2 = 0;
String message = "";
bool messageReady = false;

CO2Sensor co2Sensor(A3, 0.99, 100);



void updateShift1()
{
   digitalWrite(latch1, LOW);
   shiftOut(data1, clock1, MSBFIRST, shift1);
   digitalWrite(latch1, HIGH);
}

void updateShift2()
{
   digitalWrite(latch2, LOW);
   shiftOut(data2, clock2, MSBFIRST, shift2);
   digitalWrite(latch2, HIGH);
}


void setup(void) {
  Serial.begin(9600);
 for(int i=2;i<9;i++){ 
  pinMode(i,OUTPUT);
 digitalWrite(i,LOW);
 }
  for(int j=0;j<8;j++){
  bitSet(shift1, j); updateShift1();
  bitSet(shift2, j); updateShift2();
  }
  sensors1.begin();  // water sensor
  sensors2.begin();  // outer sensor
//  LightSensor.begin();  

   digitalWrite(buzzer,HIGH);
  dht.begin();      // dht11
  lcd.init();
  lcd.backlight();

//***************************************************************************//pin define
 

 pinMode(l1,INPUT);
 pinMode(l2,INPUT);
 pinMode(u1,INPUT);
 pinMode(u2,INPUT);
 

  
 

//*************************************************************************//
  rt_set = EEPROM.read(5);
  rh_set = EEPROM.read(10);
  wt_set = EEPROM.read(15);
//  et_set = EEPROM.read(20);
  ph_set = EEPROM.read(25);
//  ec_set = EEPROM.read(30);
//  co_set = EEPROM.read(35);
//  lux_set = EEPROM.read(40);
rgb_set=EEPROM.read(30);
l1_set=EEPROM.read(35);
l2_set=EEPROM.read(40);


ph_low=ph_set-0.8;
ph_high=ph_set+0.8;


delay(500);
  co2Sensor.calibrate();
        


}


void loop(void) {


for(int i=0;i<10;i++) 
 { 
 buffer_arr[i]=analogRead(A2);
 delay(30);
 }
 for(int i=0;i<9;i++)
 {
 for(int j=i+1;j<10;j++)
 {
 if(buffer_arr[i]>buffer_arr[j])
 {
 temp=buffer_arr[i];
 buffer_arr[i]=buffer_arr[j];
 buffer_arr[j]=temp;
 }
 }
 }
 avgval=0;
 for(int i=2;i<8;i++)
 avgval+=buffer_arr[i];
 float volt=(float)avgval*4.9/1024/6;
 float ph = -5.70 * volt + calibration_value;
// int ph = ph_act;
  delay(500);
  
lcd.clear();
lcd.print("Reading sensors");

if(rgb_set==1){
  bitClear(shift1, 4); updateShift1();
}
if(l1_set==1){
  bitClear(shift1, 5); updateShift1();
}
if(l2_set==1){
  bitClear(shift1, 6); updateShift1();
}  
// lux = LightSensor.GetLightIntensity();
  sensors1.requestTemperatures(); 
  
  sensors2.requestTemperatures(); 
 
  wt=sensors1.getTempCByIndex(0);
 
  et=sensors2.getTempCByIndex(0);
 delay(200);
//  Fahrenheit1=sensors1.toFahrenheit(wt);
//  Fahrenheit2=sensors2.toFahrenheit(et);
  rh = dht.readHumidity();
  rt = dht.readTemperature();
  frt= rt-0.8;
  
 
 delay(50);
 int co = co2Sensor.read();
 delay(50);
 int la = digitalRead(l1);
 delay(50);
 int lb = digitalRead(l2);
 delay(50);
 int ua = digitalRead(u1);
 delay(50);
 int ub = digitalRead(u2);
 delay(50);

  if(ua==0 && ub == 0 && uab_status==1){
    lcd.clear();
    lcd.print("RO Filter On");
    bitClear(shift1, 1); updateShift1();
    delay(2000);
    uab_status=0;
    uba_status=1;
  }
  if(ua == 1 && uba_status==1){        //ua can be 0 or 1
    lcd.clear();
    lcd.print("RO Filter OFF");
    bitSet(shift1, 1); updateShift1();
    delay(2000);
    uba_status=0;
    uab_status=1;
  }

  if(la==1 && lb==1 && lab_status == 1){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Pump On");
    bitClear(shift1, 7); updateShift1();  
    delay(2000);
    lba_status = 1;
    lab_status = 0;
  }
  if(lb==0 && lba_status == 1){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Pump Off");
    bitSet(shift1, 7); updateShift1();
    delay(2000);
    lab_status = 1;
    lba_status = 0;
  }

if(rgb_set==1){
  bitClear(shift1, 4); updateShift1();
}
if(l1_set==1){
  bitClear(shift1, 5); updateShift1();
}
if(l2_set==1){
  bitClear(shift1, 6); updateShift1();
} 
  if(rt>et && rtet == 1){       // Turn On exhaust fan
//    lcd.clear();
//    lcd.print("Room Temp is Higher");
    bitClear(shift1, 2); updateShift1();
    bitClear(shift1, 3); updateShift1();
    delay(2000);
    rtet =0;
    etrt =1;
    }
  if(rt<=et && etrt ==1){      // Turn off exhaust fan
//    lcd.clear();
//    lcd.print("Outer Temp is Higher");
    bitSet(shift1, 2); updateShift1();
    bitSet(shift1, 3); updateShift1();
    delay(2000);
    rtet = 1;
    etrt = 0;
    }

 
  if(ph>ph_high && ph_inc ==1){
    lcd.clear();
    lcd.print("Calibrating pH > ph_set");
    delay(2000);
    bitClear(shift2, 7); updateShift2();
    ph_inc =0;
    ph_cal=1;
    }
  
  if(ph<ph_low && ph_dec ==1){
    lcd.clear();
    lcd.print("Calibrating pH < ph_set");
    delay(2000);
    bitClear(shift2, 6); updateShift2();  
    ph_dec=0;
    ph_cal=1;
    }

if(ph_low<=ph  && ph<=ph_high && ph_cal==1){
    lcd.clear();
    lcd.print("Calibration Done");
    delay(2000);
    bitSet(shift2, 7); updateShift2();
    bitSet(shift2, 6); updateShift2();  
    ph_dec=1;
    ph_inc=1;
    ph_cal=0;
}


// if(ec>(ec_set+0.5)){
//    bitSet(shift2, x); updateShift2();
//    }  
//  if(ec<(ec_set-0.5)){
//    bitClear(shift2, x); updateShift2();
//    }
  
//  if(wt>wt_set){    // Turn On water chiller
//    lcd.clear();
//    lcd.print("");    
//    bitClear(shift1, 0); updateShift1();
//    }
//  if(wt<=wt_set){    // Turn Off water chiller
//    lcd.clear();
//    lcd.print("");
//    bitSet(shift1, 0); updateShift1();
//    }    
 
// 
//  if(rh>rh_set){        we dont have humidifier
//  }
//  if(rh<rh_set){
//  }


if(Serial.available()){
  lcd.clear();
  lcd.print("Serial Requested");
  DynamicJsonBuffer jsonR;
  JsonObject& doc = jsonR.parseObject(Serial);
if (doc == JsonObject::invalid())
  {
    lcd.clear();
  lcd.print("Json Failed");
//    return;
  }
       
if(doc["type"] == "request") {
  DynamicJsonBuffer jsonS;
  JsonObject& soc = jsonS.createObject();

     soc["rt"] = frt;
     soc["rh"] = rh;
     soc["wt"] = wt;
     soc["et"] = et;
     soc["ph"] = ph;
     soc["ec"] = ec;
     soc["co"] = co;
//     soc["lux"] = lux;
     soc.printTo(Serial);
     
   digitalWrite(buzzer,LOW);
   delay(300);
   digitalWrite(buzzer,HIGH);     
//   lcd.clear();
//  lcd.print("Serial Accepted");

   }

 if(doc["rt_set"]){
      String data = doc["rt_set"];
      rt_set = data.toFloat();
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("rt_set= ");
      lcd.print(rt_set);
      EEPROM.update(5, rt_set);    
    }
    
 if(doc["rh_set"]){
      String data = doc["rh_set"];
      rh_set = data.toFloat();
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("rh_set= ");
      lcd.print(rh_set);
      EEPROM.update(10, rh_set);    
    }

  if(doc["wt_set"]){
      String data = doc["wt_set"];
      wt_set = data.toFloat();
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("wt_set= ");
      lcd.print(wt_set);
      EEPROM.update(15, wt_set);    
    }

 if(doc["ph_set"]){
      String data = doc["ph_set"];
      ph_set = data.toFloat();
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("ph_set= ");
      lcd.print(ph_set);
      EEPROM.update(25, ph_set);
      ph_low=ph_set-0.8;
      ph_high=ph_set+0.8;
    }
// if(doc["ec_set"]){
//      String data = doc["ec_set"];
//      ec_set = data.toFloat();
//      lcd.clear();
//      lcd.setCursor(0,0);
//      lcd.print("ec_set= ");
//      lcd.print(ec_set);
//      EEPROM.update(30, ec_set);    
//    }
// if(doc["co_set"]){
//      String data = doc["co_set"];
//      co_set = data.toFloat();
//      lcd.clear();
//      lcd.setCursor(0,0);
//      lcd.print("co_set= ");
//      lcd.print(co_set);
//      EEPROM.update(35, co_set);    
//    }
// if(doc["lux_set"]){
//       String data = doc["lux_set"];
//      lux_set = data.toInt();
//      lcd.clear();
//      lcd.setCursor(0,0);
//      lcd.print("lux_set= ");
//      lcd.print(lux_set);
//      EEPROM.update(40, lux_set);    
//    }
  
    if(doc["r1"] == "0") {
      bitSet(shift1, 1); updateShift1();
    }
    if(doc["r1"] == "1") {
      bitClear(shift1, 1); updateShift1();  // RO Filter
    }
    if(doc["r2"] == "0") {
      bitSet(shift1, 2); updateShift1();
    }
    if(doc["r2"] == "1") {
      bitClear(shift1, 2); updateShift1();  // Exhaust
    }
    if(doc["r3"] == "0") {
      bitSet(shift1, 3); updateShift1();
    }
    if(doc["r3"] == "1") {
      bitClear(shift1, 3); updateShift1();  // Bathroom Fan
    }
    if(doc["r4"] == "0") {
      bitSet(shift1, 4); updateShift1();
    EEPROM.update(30, 0);
    rgb_set=0;
    }
    if(doc["r4"] == "1") {
      bitClear(shift1, 4); updateShift1();  // RGB
    EEPROM.update(30, 1);
    rgb_set=1;
    }
    if(doc["r5"] == "0") {
      bitSet(shift1, 5); updateShift1();
    EEPROM.update(35, 0);
    l1_set=0;
    }
    if(doc["r5"] == "1") {
      bitClear(shift1, 5); updateShift1();  // Lights 1
    EEPROM.update(35, 1);
    l1_set=1;
    }
    if(doc["r6"] == "0") {
      bitSet(shift1, 6); updateShift1();
    EEPROM.update(40, 0);
    l2_set=0;
    }
    if(doc["r6"] == "1") {
      bitClear(shift1, 6); updateShift1();  // Lights 2
    EEPROM.update(40, 1);
    l2_set=1;
    }
//    if(doc["r7"] == "0") {
//      bitSet(shift1, 7); updateShift1();
//    }
//    if(doc["r7"] == "1") {
//      bitClear(shift1, 7); updateShift1();  // Pump
//    }
    if(doc["r8"] == "0") {
      bitSet(shift1, 0); updateShift1();
    }
    if(doc["r8"] == "1") {
      bitClear(shift1, 0); updateShift1();  //
    }
    if(doc["r9"] == "0") {
      bitSet(shift2, 1); updateShift2();
    }
    if(doc["r9"] == "1") {
      bitClear(shift2, 1); updateShift2();  // 
    }
    if(doc["r10"] == "0") {
      bitSet(shift2, 2); updateShift2();
    }
    if(doc["r10"] == "1") {
      bitClear(shift2, 2); updateShift2();  // 
    }   
    if(doc["r11"] == "0") {
      bitSet(shift2, 3); updateShift2();
    }
    if(doc["r11"] == "1") {
      bitClear(shift2, 3); updateShift2();  // 
    }
    if(doc["r12"] == "0") {
      bitSet(shift2, 4); updateShift2();
    }
    if(doc["r12"] == "1") {
      bitClear(shift2, 4); updateShift2();  // 
    } 
    if(doc["r13"] == "0") {
      bitSet(shift2, 5); updateShift2();
    }
    if(doc["r13"] == "1") {
      bitClear(shift2, 5); updateShift2();  // pump3 for EC
    }
    if(doc["r14"] == "0") {
      bitSet(shift2, 6); updateShift2();
    }
    if(doc["r14"] == "1") {
      bitClear(shift2, 6); updateShift2();  // pump2 for pH
    }
    if(doc["r15"] == "0") {
      bitSet(shift2, 7); updateShift2();
    }
    if(doc["r15"] == "1") {
      bitClear(shift2, 7); updateShift2();  //  pump1 for pH
    }
//    if(doc["r16"] == "0") {
//      bitSet(shift2, 0); updateShift2();
//    }
//    if(doc["r16"] == "1") {
//      bitClear(shift2, 0); updateShift2();  // door lock
//    }

  delay(500);
  }

   delay(1000);
 }
