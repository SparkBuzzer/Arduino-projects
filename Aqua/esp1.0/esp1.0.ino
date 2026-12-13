#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>
#include <ArduinoJson.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 20, 4);
int arduinoresetpin= 14;
int doorlock = 12;
char* ssid = "Hydroponics";
char* password = "admin123";
double rt = 0, rh = 0, wt = 0, et = 0, ph,ec,co,lux = 0;      
int counter =0;

#define AIO_SERVER      "io.adafruit.com"
#define AIO_SERVERPORT  1883                   // use 8883 for SSL

WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_USERNAME, AIO_KEY);

Adafruit_MQTT_Publish airtemp = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/rt");
Adafruit_MQTT_Publish humidity = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/rh");
Adafruit_MQTT_Publish watertemp = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/wt");
Adafruit_MQTT_Publish outer = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/et");
Adafruit_MQTT_Publish phlevel = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/ph");
Adafruit_MQTT_Publish eclevel = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/ec");
Adafruit_MQTT_Publish colevel = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/co");
Adafruit_MQTT_Publish luxlevel = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/lux");

Adafruit_MQTT_Subscribe onoffbutton = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/onoff");
Adafruit_MQTT_Subscribe phset = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/phset");

void MQTT_connect();

void setup()
{
  Serial.begin(9600);
  pinMode(BUILTIN_LED, OUTPUT);
  pinMode(arduinoresetpin, OUTPUT);
  pinMode(doorlock, OUTPUT);
  digitalWrite(arduinoresetpin,HIGH);
  
  digitalWrite(doorlock,HIGH);
  lcd.begin();
  lcd.home();
  lcd.print("Hello, Hydroponics");
  delay(1000);
  lcd.clear();
//  lcd.print("Connecting to ");
//  lcd.print(ssid);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  delay(500);
  lcd.clear();
  lcd.print("Connecting");
  lcd.setCursor(0,1);
  while (WiFi.status() != WL_CONNECTED) {
   digitalWrite(LED_BUILTIN, LOW);
   delay(250);
   digitalWrite(LED_BUILTIN, HIGH);
   delay(250);
//   Serial.print(".");  
   lcd.print(".");
  }

   ArduinoOTA.setHostname("Hydroponics");

  // No authentication by default
//   ArduinoOTA.setPassword("admin");
   ArduinoOTA.onStart([]() {
    String type;
    if (ArduinoOTA.getCommand() == U_FLASH) {
      type = "sketch";
    } else { // U_FS
      type = "filesystem";
    }

    // NOTE: if updating FS this would be the place to unmount FS using FS.end()
//    Serial.println("Start updating " + type);
    lcd.clear();
    lcd.print("Start Updating");
  });
  ArduinoOTA.onEnd([]() {
    lcd.clear();
    lcd.print("OTA Done");
  });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    lcd.setCursor(0,0);
    lcd.print("OTA Progress: ");
    lcd.print(progress / (total / 100));
    lcd.print(" %");
  });
  ArduinoOTA.onError([](ota_error_t error) {
//    Serial.printf("Error[%u]: ", error);
    lcd.clear();
    lcd.print("OTA Failed");
  });
  ArduinoOTA.begin();
  
  randomSeed(micros());
  digitalWrite(LED_BUILTIN, HIGH);
//  Serial.println("");
//  Serial.println("WiFi Connected");
//  Serial.println("IP address: ");
//  Serial.println(WiFi.localIP());
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("WiFi connected");
  lcd.setCursor(0,1);
  lcd.print( WiFi.localIP().toString());
  delay(2000);
  lcd.clear();

  mqtt.subscribe(&onoffbutton);  // adafruit
  mqtt.subscribe(&phset);


}


void loop(void)
{
  
  ArduinoOTA.handle();
  MQTT_connect();
  Adafruit_MQTT_Subscribe *subscription;


  while ((subscription = mqtt.readSubscription(5000))) {

  if (subscription == &onoffbutton) {
      String respond = (char *)onoffbutton.lastread;
      DynamicJsonBuffer jsonbuf;
  JsonObject& doc = jsonbuf.parseObject(respond);
  if (doc == JsonObject::invalid())
  {
    return;
  }
  lcd.clear();
  lcd.print(respond);
  doc.printTo(Serial);
 delay(1000);

  if( doc["esp"]=="restart"){
   lcd.clear();
   lcd.print("System Restarting");

   delay(2000);
   ESP.restart(); 
   }

if( doc["arduino"]=="restart"){
 
   lcd.clear();
   lcd.print("Restarting arduino");
   digitalWrite(arduinoresetpin,LOW);
   delay(200);
   digitalWrite(arduinoresetpin,HIGH);
   delay(200);
}
   
   
  if( doc["door"]=="unlock"){
   lcd.clear();
   lcd.print("Door Unlocking");
   digitalWrite(doorlock,LOW);
   delay(5000);
   digitalWrite(doorlock,HIGH);
    }
    respond = "";
    }

  if (subscription == &phset) {
    uint16_t sliderval = atoi((char *)phset.lastread);  // convert to a number
 DynamicJsonBuffer jsonS;
 JsonObject& doc = jsonS.createObject();
  doc["ph_set"] = sliderval;
 doc.printTo(Serial);
 lcd.clear();
  lcd.print("Ph sets to:");
  lcd.print(sliderval);
    delay(1000);
    
    }
  }

delay(1000);
  

 if(Serial.available()>0){
   DynamicJsonBuffer jsonR;
  JsonObject& roc = jsonR.parseObject(Serial);
  if (roc == JsonObject::invalid())
  {
    lcd.print("error");
    lcd.print("error");
    return;

  }
     rt = roc["rt"];
     rh = roc["rh"];
     wt =  roc["wt"];
     et=  roc["et"];
     ph = roc["ph"];
     ec = roc["ec"];
     co = roc["co"];
//     lux = roc["lux"];
  
  
    lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Water pH   :");
  lcd.setCursor(13,0);
  lcd.print(ph);
  phlevel.publish(ph);
  delay(1000);
  
  lcd.setCursor(0,1);
  lcd.print("Water EC   :");
  lcd.setCursor(13,1);
  lcd.print("null");
  eclevel.publish(ec);
  delay(1000);

  lcd.setCursor(0,2);
  lcd.print("co2 level  :");
  lcd.setCursor(13,2);
  lcd.print(co);
  colevel.publish(co);
  delay(1000);
//  lcd.setCursor(0,3);
//  lcd.print("Lux Level  :");
//  lcd.setCursor(13,3);
//  lcd.print(lux);
//  luxlevel.publish(lux);
//  delay(1000); 
 



  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Room Temp :");
  lcd.setCursor(13,0);
  lcd.print(rt);
  airtemp.publish(rt);
  delay(1000);

  lcd.setCursor(0,1);
  lcd.print("Humidity   :");
  lcd.setCursor(13,1);
  lcd.print(rh);
  lcd.print("%");
  humidity.publish(rh);
  delay(1000);

  lcd.setCursor(0,2);
  lcd.print("Water Temp :");
  lcd.setCursor(13,2);
  lcd.print(wt);
  watertemp.publish(wt);
  delay(1000);
  
  lcd.setCursor(0,3);
  lcd.print("Outer Temp :");
  lcd.setCursor(13,3);
  lcd.print(et);
  outer.publish(et);

         
   counter=0;


}else{

  DynamicJsonBuffer jsonS;
 JsonObject& soc = jsonS.createObject();
 soc["type"] = "request";
 soc.printTo(Serial);
     delay(1000);
  
}
if(counter==10){
   lcd.clear();
   lcd.print("Restarting Controller");
   digitalWrite(arduinoresetpin,LOW);
   delay(200);
   digitalWrite(arduinoresetpin,HIGH);
   delay(200);
counter=0;
}
 counter=counter+1;
delay(500);
}

  
 



//*****************************Mqtt Connection****************************************//
void MQTT_connect() {
  int8_t ret; 

  // Stop if already connected.
  if (mqtt.connected()) {
    return;
  }
  lcd.clear();
  lcd.print("Connecting MQTT... ");

  uint8_t retries = 3;
  while ((ret = mqtt.connect()) != 0) { // connect will return 0 for connected
//       Serial.println(mqtt.connectErrorString(ret));
//       Serial.println("Retrying MQTT connection in 10 seconds...");
       lcd.clear();
      lcd.print("Reconnecting MQTT...");
       mqtt.disconnect();
       delay(10000);  // wait 10 seconds
       retries--;
       if (retries == 0) {
         // basically die and wait for WDT to reset me
         while (1);
       }
  }
//  Serial.println("Adafruit MQTT Connected!");
  lcd.clear();
  lcd.print("Adafruit Connected!");
  delay(500);
   lcd.clear();
  lcd.print("Loading Data...!");

}
