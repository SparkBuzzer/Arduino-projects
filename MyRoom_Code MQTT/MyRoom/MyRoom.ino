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
DHT dht(12, DHTTYPE);

int relay1=16;  //D0
int relay2=5;   //D1
int relay3=4;   //D2
int relay4 = 0;   //D3
int buzzer =2;  //D4 
int fan = 14;   //D5
const int analogInPin = A0;   //A0/
int lock =12;   //D6
int insidepir =13; //D7
int outsidepir =15; //D8
int insideValue= 0;  
int outsideValue= 0;
int sensorValue = 0;        // value read from the pot
int outputValue = 0;        // value output to the PWM (analog out)
int previousvalue = 0;
int a= LOW;
int b=LOW;
int c= LOW;
int d= LOW;
String response;
String subject;
const char* ssid = "spark buzzer";
const char* password = "dusadusa";
const char* mqttServer = "172.217.28.254";
const int mqttPort = 1883;
const char* mqttUser = "navin";
const char* mqttPassword = "dusa4111";
const char* clientId = "myroom";

WiFiClient espClient;
PubSubClient client(espClient);


 
long mqtttimer = 0;
long wifitimer = 0;
LiquidCrystal_I2C lcd(0x27,20,4); 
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
  pinMode(lock,OUTPUT);
  pinMode(buzzer,OUTPUT);  
  lcd.init();
  lcd.backlight();
  lcd.createChar(3, heart);
  lcd.setCursor(0,0);
  lcd.print("  Hello Navin!  ");
    lcd.setCursor(0,1);
    lcd.print("SparkBuzzer.com");
  delay(1000);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Connecting WiFi");
  Serial.println("Booting");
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
   ArduinoOTA.setHostname("navin");

  // No authentication by default
//   ArduinoOTA.setPassword("admin");/

 

  ArduinoOTA.onStart([]() {
    String type;
    if (ArduinoOTA.getCommand() == U_FLASH) {
      type = "sketch";
    } else { // U_FS
      type = "filesystem";
    }

    // NOTE: if updating FS this would be the place to unmount FS using FS.end()
    Serial.println("Start updating " + type);
  });
  ArduinoOTA.onEnd([]() {
    Serial.println("\nEnd");
  });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
  });
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Error[%u]: ", error);
    if (error == OTA_AUTH_ERROR) {
      Serial.println("Auth Failed");
    } else if (error == OTA_BEGIN_ERROR) {
      Serial.println("Begin Failed");
    } else if (error == OTA_CONNECT_ERROR) {
      Serial.println("Connect Failed");
    } else if (error == OTA_RECEIVE_ERROR) {
      Serial.println("Receive Failed");
    } else if (error == OTA_END_ERROR) {
      Serial.println("End Failed");
    }
  });
  ArduinoOTA.begin();
  if(WiFi.status() == WL_CONNECTED){
  Serial.println("Ready");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  }

//  WiFi.mode(WIFI_AP);
 WiFi.softAP("room","navin4111");
 client.setServer(mqttServer, mqttPort);
  client.setCallback(callback);  

        for (int i = 1; i <= 2; i++) {
          Serial.println("Connecting MQTT ");
    
      Serial.print("Connecting mqtt:  ");
//      Serial.println(i);/
      client.setServer(mqttServer, mqttPort);
       delay(1000);
//      }
         if (client.connect("Myroom", mqttUser, mqttPassword )) {
         
      Serial.println("MQTT connected");
      
  delay(1000);
 
    } else {
//      ESP.restart();
      Serial.print("  MQTT Failed :  ");
  Serial.println(client.state());     

    }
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


 
}

void loop() {
  ArduinoOTA.handle();
    client.loop();
//    int b = LOW;
// char myKey = myKeypad.getKey();
// response = myKey;


 float h = dht.readHumidity();
    float t = dht.readTemperature();   
     Serial.print("Current humidity = ");
    Serial.print(h);
    Serial.print("%  ");
    Serial.print("temperature = ");
    Serial.print(t); 
    Serial.println(" C  ");
  delay(800);
sensorValue = analogRead(analogInPin);
outsideValue = digitalRead(outsidepir);
insideValue = digitalRead(insidepir);
outputValue = map(sensorValue, 0, 1023, 0, 1023);
// Serial.print("\t output = ");/
//  Serial.println(outputValue);/

if(outsideValue== HIGH){
  client.publish("server","camera_ip");
digitalWrite(buzzer,HIGH);
delay(150);  
digitalWrite(buzzer,LOW);
delay(150);
digitalWrite(buzzer,HIGH);
delay(150);
digitalWrite(buzzer,LOW);
delay(150);
digitalWrite(buzzer,HIGH);
delay(150);
digitalWrite(buzzer,LOW);
delay(150);
}


if((outputValue-previousvalue)>50 ){

  // map it to the range of the analog out:
  
previousvalue=outputValue;
analogWrite(fan,outputValue);
Serial.println("<50");
 
delay(5);
}

if((previousvalue-outputValue)>50 ){

  // map it to the range of the analog out:
  
previousvalue=outputValue;
analogWrite(fan,outputValue);
Serial.println(">50");
delay(5);
}

if(subject =="myroom_fan"){

  int fanspeed= response.toInt();
  analogWrite(fan,fanspeed);
  Serial.println(fan);
   Serial.println(fanspeed);
      subject = ""; 
      response= "";
}

 
    
   if(response == "relay1" && a == LOW){
      
      digitalWrite(relay1,HIGH);
             Serial.println("led on");
      
       response = ""; 
   a= HIGH;
   }
       if(response == "relay1" && a == HIGH){
      
       digitalWrite(relay1,LOW);
       Serial.println("led off");
       
       response = ""; 
       a= LOW;
   }


   
   if(response == "relay2" && b == LOW){
      
      digitalWrite(relay2,HIGH);
             Serial.println("led on");
      
       response = ""; 
   b= HIGH;
   }
       if(response == "relay2" && b == HIGH){
      
       digitalWrite(relay2,LOW);
       Serial.println("led off");
       
       response = ""; 
       b= LOW;
   }
    
   
   if(response == "relay3" && c == LOW){
      
      digitalWrite(relay3,HIGH);
             Serial.println("led on");
      
       response = ""; 
   c= HIGH;
   }
       if(response == "relay3" && c == HIGH){
      
       digitalWrite(relay3,LOW);
       Serial.println("led off");
       
       response = ""; 
       c= LOW;
   }
  if(response == "relay4" && subject=="myroom" && d == LOW){
      
      digitalWrite(relay4,HIGH);
             Serial.println("led on");
      
       response = ""; 
   d= HIGH;
   }
       if(response == "relay4" && subject=="myroom" && d == HIGH){
      
       digitalWrite(relay4,LOW);
       Serial.println("led off");
       
       response = ""; 
       d= LOW;
   }

    if(subject=="myroom" && response == "unlock"){
        
        Serial.println("ok");
        digitalWrite(lock,HIGH);
        delay(2000);
        digitalWrite(lock,LOW);
        digitalWrite(buzzer,HIGH);    
        delay(200);
        digitalWrite(buzzer,LOW);
        delay(200);
        digitalWrite(buzzer,HIGH);
        delay(250);
        digitalWrite(buzzer,LOW);
        response = "";
        }
if(response == "key" && subject=="myroom"){
        digitalWrite(lock,HIGH);
        delay(10);
        digitalWrite(lock,LOW);
        delay(5);
        digitalWrite(buzzer,HIGH);    
        delay(200);
        digitalWrite(buzzer,LOW);
        delay(200);
        digitalWrite(buzzer,HIGH);
        delay(250);
        digitalWrite(buzzer,LOW);
        response = "";
        }
        
    if(response == "lock" && subject=="myroom"){
   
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
      
        response = "";
        }
     if(response == "alloff"){
        digitalWrite(buzzer,HIGH);    
        delay(200);
        digitalWrite(buzzer,LOW);
        analogWrite(fan,0);
        digitalWrite(relay1,LOW);
        digitalWrite(relay2,LOW);
        digitalWrite(relay3,LOW);
        digitalWrite(relay4,LOW);
        digitalWrite(lock,LOW);
        a= LOW;
        b= LOW;
        c= LOW;
        d= LOW;
        response = "";
        }
        if(response == "allon"){
        digitalWrite(buzzer,HIGH);    
        delay(200);
        digitalWrite(buzzer,LOW);
        analogWrite(fan,1024);
        digitalWrite(relay1,HIGH);
        digitalWrite(relay2,HIGH);
        digitalWrite(relay3,HIGH);
       
        digitalWrite(lock,LOW);
         digitalWrite(relay4,HIGH);
        a= HIGH;
        b= HIGH;
        c= HIGH;
        d= HIGH;
        response = "";
        }
        
     if(response == "reset" && subject=="myroom"){
        client.publish("Mybroker","Device Resetting Via Mqtt"); //Topic name  
        digitalWrite(buzzer,HIGH);    
        delay(2000);
        digitalWrite(buzzer,LOW);
        delay(1000);
        ESP.reset();
        response = "";
        }
     if(response == "restart" && subject=="myroom"){
        client.publish("Mybroker","Device Resetting Via Mqtt"); //Topic name  
        digitalWrite(buzzer,HIGH);    
        delay(2000);
        digitalWrite(buzzer,LOW);
        delay(1000);
        ESP.restart();
        response = "";
        }
        
        
     /* if(response != ""){
        client.publish("Camera_IP","Cleared"); //Topic name 
         response = "";
         Serial.println("Cleared");
     }*/

   if (!client.connected()) {
                   mqtttimer = millis();
         Serial.println("trying to connect again");
         client.setServer(mqttServer, mqttPort);
          delay(1000);
          if(mqtttimer >= 60000){
            Serial.print(mqtttimer);
           ESP.restart();
          }

          
        }
        delay(500);
}
