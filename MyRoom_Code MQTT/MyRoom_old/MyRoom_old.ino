#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>
#include <ESP8266HTTPClient.h> 
#include <PubSubClient.h>
#include <LiquidCrystal_I2C.h>
#include <ArduinoJson.h>
#include  <Wire.h>
#include "DHT.h"        // including the library of DHT11 temperature and humidity sensor
#define DHTTYPE DHT11


DHT dht(2, DHTTYPE);

int relay3 =3; //D4



int relay2 =10; //SD3 

int relay1=16;  //D0

int fanrelay=14;  //D5
int fan = 12;   //D6
int buzzer= 13 ; //D7
int lock =15;   //D8
const int analogInPin = A0;   //A0
int addr = 0;

int sensorValue = 0;        // value read from the pot
int outputValue = 0;        // value output to the PWM (analog out)
int previousvalue = 0;
int a= LOW;
int b=LOW;
int c= LOW;
int d= LOW;
String response;
String subject;
String wifistatus ="disconnected";
const char* ssid = "spark buzzer";
const char* password = "dusadusa";
const char* mqttServer = "172.217.28.254";
const int mqttPort = 1883;
const char* mqttUser = "navin";
const char* mqttPassword = "dusa4111";
const char* clientId = "myroom";
String led = "HIGH";
WiFiClient espClient;
PubSubClient client(espClient);


 
long mqtttimer = 0;
long wifitimer = 0;
long spark=0;
long lockcounter=0;
LiquidCrystal_I2C lcd(0x27,16,2); 
uint8_t heart[8] = {0x0,0xa,0x1f,0x1f,0xe,0x4,0x0};
#if defined(ARDUINO) && ARDUINO >= 100
#define printByte(args)  write(args);
#else
#define printByte(args)  print(args,BYTE);
#endif

void setup() {
  Serial.begin(115200);

  dht.begin();
    delay(500);
  pinMode(relay1,OUTPUT);
  pinMode(relay2,OUTPUT);
  pinMode(relay3,OUTPUT);
  pinMode(fanrelay,OUTPUT);
  pinMode(lock,OUTPUT);
  pinMode(buzzer,OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.createChar(3, heart);
  lcd.setCursor(0,0);
  lcd.print("  Hello Navin!  ");
    lcd.setCursor(0,1);
    lcd.print("SparkBuzzer.com");
  delay(2000);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Connecting WiFi");
//  Serial.println("Booting");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  lcd.setCursor(0,1);
// wifitimer = millis();
 while (WiFi.status() != WL_CONNECTED && wifitimer <= 30) {
    delay(500);
    wifitimer++;
     lcd.print(".");
    Serial.println(wifitimer);
 }
 
    
  // Port defaults to 8266
   ArduinoOTA.setPort(8266);

  // Hostname defaults to esp8266-[ChipID]
   ArduinoOTA.setHostname("myroom");

  // No authentication by default
   ArduinoOTA.setPassword("sparkbuzzer");

 

  ArduinoOTA.onStart([]() {
    String type;
    if (ArduinoOTA.getCommand() == U_FLASH) {
      type = "sketch";
    } else { // U_FS
      type = "filesystem";
    }

    // NOTE: if updating FS this would be the place to unmount FS using FS.end()
    Serial.println("Start updating " + type);
    lcd.clear();
    lcd.print("OTA Updating");
  });
  ArduinoOTA.onEnd([]() {
    lcd.clear();
    lcd.print("OTA End");
  });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    lcd.clear();
    lcd.print("OTA Progress: " );
    lcd.print((progress / (total / 100)));
  });
  ArduinoOTA.onError([](ota_error_t error) {
    lcd.clear();
    lcd.print("OTA Error");
    ESP.restart();
   });
  ArduinoOTA.begin();

  
if(WiFi.status() == WL_CONNECTED){
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("WiFi Connected");
  lcd.setCursor(0,1);
  lcd.print(WiFi.localIP());
  wifistatus="connected";
  delay(2000);


   client.setServer(mqttServer, mqttPort);
  client.setCallback(callback);  

        for (int i = 1; i <= 2; i++) {
          Serial.println("Connecting MQTT ");
          lcd.clear();
          lcd.print("Connecting MQTT");
    
      Serial.print("Connecting mqtt:  ");
      Serial.println(i);
      client.setServer(mqttServer, mqttPort);
       delay(500);
      }
         if (client.connect("Myroom", mqttUser, mqttPassword )) {
         
      Serial.println("MQTT connected");
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("MQTT connected");
      lcd.setCursor(0,1);
      lcd.print(mqttServer);      
      
  delay(1000);
 
    }else{
      WiFi.disconnect();
      Serial.println("Mqtt Error, WiFi disconnected");
      delay(1000);
      wifistatus ="disconnected";
      WiFi.softAP("room","navin4111");
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Mqtt Error");
      lcd.setCursor(0,1);
      lcd.print(WiFi.softAPIP());
      delay(2000);
 
  }
 }else{
  Serial.println("WIFI ERROR");
      WiFi.softAP("room","navin4111");
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("WiFi Error");

      lcd.setCursor(0,1);
      lcd.print(WiFi.softAPIP());
      delay(2000);
      }
    client.subscribe("myroom");
    client.subscribe("myroom_fan");
  }


void callback(char* topic, byte* payload, unsigned int length) {
 
  Serial.print("Message arrived in topic: ");
  Serial.println(topic);
 subject=topic;
  Serial.print("Message:");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
//byte* a =(char)payload[i]);
response.concat((char)payload[i]);

  }
  Serial.println();
  Serial.print("response :");
  Serial.println(response);
  Serial.println("-----------------------");
lcd.clear();
lcd.print(response);

 
}

void loop() {
  ArduinoOTA.handle();
    client.loop();
 float h = dht.readHumidity();
    float t = dht.readTemperature();   
sensorValue = analogRead(analogInPin);

outputValue = map(sensorValue, 0, 1000, 0, 1000);

if(spark==10){
lcd.clear(); 
lcd.setCursor(0, 1);
lcd.print("I ");
lcd.printByte(3);
lcd.print(" Sparkbuzzer!");
}

if((outputValue-previousvalue)>50 ){

  // map it to the range of the analog out:
  lcd.clear();
previousvalue=outputValue;
analogWrite(fan,outputValue);
lcd.print("Fan Speed: ");
lcd.print(outputValue/10);
lcd.print(" %");
Serial.println(">50");
lockcounter=0;
delay(5);
if(outputValue>50){
  digitalWrite(fanrelay,HIGH);
}

}

if((previousvalue-outputValue)>50 ){

  // map it to the range of the analog out:
    lcd.clear();
previousvalue=outputValue;
analogWrite(fan,outputValue);
lcd.print("Fan Speed: ");
lcd.print(outputValue/10);
lcd.print(" %");
Serial.println("<50");
lockcounter++;
delay(5);

if(outputValue<50){
  digitalWrite(fanrelay,LOW);
}
}
if(lockcounter>10){
 lcd.clear();
 lcd.print("Door Unlocked");
digitalWrite(lock,HIGH);
delay(3000);
digitalWrite(lock,LOW);
  lockcounter=0;
}

if(subject =="myroom_fan"){

  int fanspeed= response.toInt();
  if(fanspeed<50){
  digitalWrite(fanrelay,LOW);
}else{
  digitalWrite(fanrelay,HIGH);
}
  analogWrite(fan,fanspeed);
  lcd.clear();
lcd.print("Fan Speed: ");
lcd.print(fanspeed/10);
lcd.print(" %");
   Serial.println(fanspeed);
      subject = ""; 
      response= "";
      
}

 
    
   if(response == "relay1" && subject=="myroom" && a == LOW){
     digitalWrite(relay1,HIGH);
             Serial.println("led on");
      
       response = ""; 
   a= HIGH;
   }
       if(response == "relay1" && subject=="myroom" && a == HIGH){
  digitalWrite(relay1,LOW);
       Serial.println("led off");
       
       response = ""; 
       a= LOW;
   }


   
   if(response == "relay2" && subject=="myroom" && b == LOW){
 digitalWrite(relay2,HIGH);
             Serial.println("led on");
      
       response = ""; 
   b= HIGH;
   }
       if(response == "relay2" && subject=="myroom" && b == HIGH){
     digitalWrite(relay2,LOW);
       Serial.println("led off");
       
       response = ""; 
       b= LOW;
   }
    
   
   if(response == "relay3" && subject=="myroom" && c == LOW){
     digitalWrite(relay3,HIGH);
             Serial.println("led on");
      
       response = ""; 
   c= HIGH;
   }
       if(response == "relay3" && subject=="myroom" && c == HIGH){
     digitalWrite(relay3,LOW);
       Serial.println("led off");
       
       response = ""; 
       c= LOW;
   }
  if(response == "fanrelay" && subject=="myroom" && d == LOW){
     digitalWrite(fanrelay,HIGH);
             Serial.println("led on");
      response = ""; 
   d= HIGH;
   }
       if(response == "fanrelay" && subject=="myroom" && d == HIGH){
      digitalWrite(fanrelay,LOW);
       Serial.println("led off");
      response = ""; 
       d= LOW;
   }

    if(subject=="myroom" && response == "unlock"){
        lcd.clear();
        lcd.print("Door is unlocked");
        Serial.println("ok");
        digitalWrite(lock,HIGH);
        digitalWrite(buzzer,HIGH);    
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(100);
        digitalWrite(buzzer,HIGH);
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(2700);
        digitalWrite(lock,LOW);
        
        response = "";
        }
if(response == "key" && subject=="myroom"){
         lcd.clear();
        lcd.print("Door is unlocked");
        digitalWrite(lock,HIGH);
        delay(10);
        digitalWrite(lock,LOW);
        delay(5);
        digitalWrite(buzzer,HIGH);    
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(100);
        digitalWrite(buzzer,HIGH);
        delay(100);
        digitalWrite(buzzer,LOW);
        response = "";
        }
        
    if(response == "buzzer" && subject=="myroom"){ //used as buzzer
   lcd.clear();
   lcd.print("lock/buzzer");
        digitalWrite(lock,LOW);
        digitalWrite(buzzer,HIGH);
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(100);
        digitalWrite(buzzer,HIGH);    
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(100);
        digitalWrite(buzzer,HIGH);
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(100);
        digitalWrite(buzzer,HIGH);    
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(100);
        digitalWrite(buzzer,HIGH);
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(100);
        digitalWrite(buzzer,HIGH);
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(100);
        digitalWrite(buzzer,HIGH);    
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(100);
        digitalWrite(buzzer,HIGH);
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(100);
        digitalWrite(buzzer,HIGH);    
        delay(100);
        digitalWrite(buzzer,LOW);
        delay(100);
        digitalWrite(buzzer,HIGH);
        delay(100);
        digitalWrite(buzzer,LOW);
        response = "";
        }
     if(response == "alloff"){
      digitalWrite(buzzer,HIGH);    
        delay(50);
        digitalWrite(buzzer,LOW);
        analogWrite(fan,0);
        digitalWrite(relay1,LOW);
        digitalWrite(relay2,LOW);
        digitalWrite(relay3,LOW);
        digitalWrite(fanrelay,LOW);
        digitalWrite(lock,LOW);
        a= LOW;
        b= LOW;
        c= LOW;
        d= LOW;
        response = "";
        }
        
        if(response == "allon"){
      digitalWrite(buzzer,HIGH);    
        delay(50);
        digitalWrite(buzzer,LOW);
        analogWrite(fan,1024);
        digitalWrite(relay1,HIGH);
        digitalWrite(relay2,HIGH);
        digitalWrite(relay3,HIGH);
        digitalWrite(fanrelay,HIGH);
        digitalWrite(lock,LOW);
         
        a= HIGH;
        b= HIGH;
        c= HIGH;
        d= HIGH;
        response = "";
        }
         if(response == "navinoutside"){
      digitalWrite(buzzer,HIGH);    
        delay(50);
        digitalWrite(buzzer,LOW);
        digitalWrite(lock,HIGH);
        analogWrite(fan,0);
        digitalWrite(relay1,LOW);
        digitalWrite(relay2,LOW);
       digitalWrite(fanrelay,LOW);
       delay(2000);
        digitalWrite(lock,LOW);
        delay(3000);
        digitalWrite(relay3,LOW);
        a= LOW;
        b= LOW;
        c= LOW;
        d= LOW;
        response = "";
        }
         if(response == "navininside"){
      digitalWrite(buzzer,HIGH);    
        delay(50);
        digitalWrite(buzzer,LOW);
        digitalWrite(lock,HIGH);
        analogWrite(fan,1024);
        digitalWrite(relay1,HIGH);
        digitalWrite(relay2,HIGH);
        digitalWrite(relay3,HIGH);
        digitalWrite(fanrelay,HIGH);
        delay(1000);
        digitalWrite(lock,LOW);
        
         
        a= HIGH;
        b= HIGH;
        c= HIGH;
        d= HIGH;
        response = "";
        }
 if(response == "device_ip"){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(WiFi.localIP());
  lcd.setCursor(0,1);
  lcd.print(WiFi.softAPIP());
  delay(1000);
  response="";
}
 if(response == "shravs"){
lcd.clear();
lcd.setCursor(1, 1);
lcd.print("I ");
lcd.printByte(3);
lcd.print(" Shravs");
  delay(1000);
  response="";
}
 if(response == "navinshravs"){
lcd.clear();
lcd.setCursor(1, 1);
lcd.print("Navin ");
lcd.printByte(3);
lcd.print(" Shravs");
  delay(1000);
  response="";
}   
if(response == "led" && led == "HIGH"){
lcd.backlight();
led = "LOW";
  response="";
}
if(response == "led" && led == "LOW"){
lcd.noBacklight();
led = "HIGH";
  response="";
}
     if(response == "reset" && subject=="myroom"){
        client.publish("server","Device Resetting Via Mqtt"); //Topic name  
        digitalWrite(buzzer,HIGH);    
        delay(2000);
        digitalWrite(buzzer,LOW);
        delay(1000);
        ESP.reset();
        response = "";
        }
     if(response == "restart" && subject=="myroom"){
        client.publish("server","Device Rebooting Via Mqtt"); //Topic name  
        digitalWrite(buzzer,HIGH);    
        delay(2000);
        digitalWrite(buzzer,LOW);
        delay(1000);
        ESP.restart();
        response = "";
        }
        
        
      if(response != ""){
        client.publish("server","Cleared"); //Topic name 
         response = "";
         Serial.println("Cleared");
     }

   if (!client.connected()&& wifistatus== "connected") {
                   mqtttimer = millis();
         Serial.println("trying to connect again");
         lcd.clear();
         lcd.print("Mqtt Retry");
         client.setServer(mqttServer, mqttPort);
          delay(1000);
          if(mqtttimer >= 60000){
            Serial.print(mqtttimer);
           ESP.restart();
          } 
        }
 
if(spark==20){
  lcd.clear();
//  lcd.setCursor(0,0);           // Displays all current data
//  lcd.print(current);
//  lcd.print("A");
//  lcd.setCursor(7,0);
//  lcd.print(watt);
//  lcd.print("W");
//  lcd.setCursor(12,0);
//  lcd.print(unit);
    lcd.setCursor(15,0);
//  lcd.print("kW"); 

  lcd.setCursor(0,1);           // Displays all current data
  lcd.print("T:");
  lcd.print(t); 
  lcd.print("C ");
  lcd.print("H:");
  lcd.print(h);
 lcd.print("%");
 spark= 0;
}
 if(spark>22){
  spark= 0;
 }
 spark++;
delay(800);

}
