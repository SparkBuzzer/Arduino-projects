
//broker_ip
//broker_led
//broker_restart


#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>
#include <ESP8266HTTPClient.h> 
#include "uMQTTBroker.h"
#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <ArduinoJson.h>
#include "DHT.h"
#define DHTTYPE DHT11  
DHT dht(2, DHTTYPE);
int relay1=16;  //D0
int relay2 =3; //D4
int fanrelay=14;  //D5
int fan = 12;   //D6
int buzzer= 13 ; //D7
int lock =15;   //D8
const int analogInPin = A0;   //A0
int sensorValue = 0;        // value read from the pot
int outputValue = 0;        // value output to the PWM (analog out)
int previousvalue = 0;

char ssid[] = "spark buzzer";     
char pass[] = "41114111"; 
String response;
String subject;
String wifistatus;
long aptimer=0;
long mqtttimer = 0;
long wifitimer = 0;
long spark =0;
long lockcounter=0;

//float current;
//int watt;
//float unit;
LiquidCrystal_I2C lcd(0x27,16,2);

IPAddress ip(192, 168, 4, 1);
IPAddress gip(192, 168, 4, 1 );
IPAddress subnet(255,255,255,0);

  uint8_t heart[8] = {0x0,0xa,0x1f,0x1f,0xe,0x4,0x0};
#if defined(ARDUINO) && ARDUINO >= 100
#define printByte(args)  write(args);
#else
#define printByte(args)  print(args,BYTE);
#endif

/*
 * Custom broker class with overwritten callback functions
 */
class myMQTTBroker: public uMQTTBroker
{
    
public:
    virtual bool onConnect(IPAddress addr, uint16_t client_count) {
      lcd.clear();
      lcd.print(addr.toString()+" connected");
      return true;
    }
    
    virtual bool onAuth(String username, String password) {
      lcd.clear();
       lcd.setCursor(0,0);
      lcd.print("User:"+username);
       lcd.setCursor(0,1);
             lcd.print("Pass:"+password);
                return true;
 }
    
 virtual void onData(String topic, const char *data, uint32_t length) {
      char data_str[length+1];
      os_memcpy(data_str, data, length);
      data_str[length] = '\0';
       Serial.println("received topic '"+topic+"' with data '"+(String)data_str+"'");
      response=(String)data_str;
     subject =topic;
     lcd.clear();
     lcd.print(response);
    }
};

myMQTTBroker myBroker;


//172.217.28.100
void setup() {
   Serial.begin(115200);  
   dht.begin();
   delay(100);
  pinMode(relay1,OUTPUT);
  pinMode(relay2,OUTPUT);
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
  // Start WiFi
   lcd.clear();
     lcd.setCursor(0,0);
  lcd.print("Connecting WiFi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);
  IPAddress ip(172,217,28,100);
  IPAddress gateway(172,217,28,254);
  IPAddress subnet(255,255,255,0);
  WiFi.config(ip, gateway, subnet);
lcd.setCursor(0,1);
 while (WiFi.status() != WL_CONNECTED && wifitimer <= 30) {
     delay(500);
     wifitimer++;
     lcd.print(".");
     Serial.println(wifitimer);
  }
 /* else{
    ESP.restart();
  }*/ ArduinoOTA.setPort(8266);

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
 


  if(WiFi.status() == WL_CONNECTED){
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("WiFi Connected");
  lcd.setCursor(0,1);
  lcd.print(WiFi.localIP().toString());
  wifistatus="connected";
  delay(2000);
   ArduinoOTA.begin();
  }else{
      WiFi.disconnect();
      delay(500);
      wifistatus ="disconnected";
      WiFi.softAPConfig(ip, gip, subnet);
      WiFi.softAP("myroom","sparkbuzzer");
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("AP Mode");
      lcd.setCursor(0,1);
      lcd.print(WiFi.softAPIP());
      delay(3000);
        ArduinoOTA.begin();
  }



/*
 * Subscribe to anything
 */
  lcd.clear();
  lcd.print("Starting MQTT");
  delay(500);
  myBroker.init();  
 myBroker.subscribe("#");
 lcd.clear();
  lcd.print("MQTT Connected");
}



void loop(){
  ArduinoOTA.handle();
  
sensorValue = analogRead(analogInPin);
outputValue = map(sensorValue, 0, 1000, 0, 1000);
if(spark==10){
lcd.clear(); 
lcd.setCursor(0, 1);
lcd.print("I ");
lcd.printByte(3);
lcd.print(" Sparkbuzzer!");
} 
if(spark==20){
  int h = dht.readHumidity();
  float t = dht.readTemperature();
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
 lcd.setCursor(15,1);
 lcd.print(" %");
 spark= 0;
}

if((outputValue-previousvalue)>50 ){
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
if(lockcounter>5){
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
    
   if(response == "relay1_on" && subject=="myroom"){
     digitalWrite(relay1,HIGH);
             Serial.println("led on");
      
       response = ""; 
//   a= HIGH;
   }
       if(response == "relay1_off" && subject=="myroom"){
  digitalWrite(relay1,LOW);
       Serial.println("led off");
       
       response = ""; 
//       a= LOW;
   }
    
   
   if(response == "relay2_on" && subject=="myroom"){
     digitalWrite(relay2,HIGH);
             Serial.println("led on");
      
       response = ""; 
//   c= HIGH;
   }
       if(response == "relay2_off" && subject=="myroom"){
     digitalWrite(relay2,LOW);
       Serial.println("led off");
       
       response = ""; 
//       c= LOW;
   }
  if(response == "fanrelay_on" && subject=="myroom" ){
     digitalWrite(fanrelay,HIGH);
     analogWrite(fan,1024);
             Serial.println("led on");
      response = ""; 
//   d= HIGH;
   }
       if(response == "fanrelay_off" && subject=="myroom"){
      digitalWrite(fanrelay,LOW);
      analogWrite(fan,0);
       Serial.println("led off");
      response = ""; 
//       d= LOW;
   }
if(subject=="myroom" && response == "unlock"){
        lcd.clear();
        lcd.print("Door is unlocked");
        digitalWrite(lock,HIGH);
        delay(3000);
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
        response = "";
        }

          if(response == "buzzer" && subject=="myroom"){ //used as buzzer
        lcd.clear();
        lcd.print("buzzer");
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
        response = "";
        }
     if(response == "alloff" && subject=="myroom"){
        digitalWrite(buzzer,HIGH);    
        delay(50);
        digitalWrite(buzzer,LOW);
        analogWrite(fan,0);
        digitalWrite(relay1,LOW);
        digitalWrite(relay2,LOW);
        digitalWrite(fanrelay,LOW);
        digitalWrite(lock,LOW);
        response = "";
        }
        
        if(response == "allon" && subject=="myroom"){
        digitalWrite(buzzer,HIGH);    
        delay(50);
        digitalWrite(buzzer,LOW);
        analogWrite(fan,1024);
        digitalWrite(relay1,HIGH);
        digitalWrite(relay2,HIGH);
        digitalWrite(fanrelay,HIGH);
        digitalWrite(lock,LOW);
        response = "";
        }
         if(response == "navinoutside" && subject=="myroom"){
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
         response = "";
        }
         if(response == "navininside" && subject=="myroom"){
        digitalWrite(buzzer,HIGH);    
        delay(50);
        digitalWrite(buzzer,LOW);
        digitalWrite(lock,HIGH);
        analogWrite(fan,1024);
        digitalWrite(relay1,HIGH);
        digitalWrite(relay2,HIGH);
        digitalWrite(fanrelay,HIGH);
        delay(2000);
        digitalWrite(lock,LOW);
        response = "";
        }
if(response == "backlight" && subject=="myroom"){
lcd.backlight();
  response="";
}
if(response == "nobacklight" && subject=="myroom"){
lcd.noBacklight();
  response="";
}  
if(response == "device_ip" && subject=="myroom"){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(WiFi.localIP());
  lcd.setCursor(0,1);
  lcd.print(WiFi.softAPIP());
  delay(1000);
  response="";
}
 if(response == "navinshravs" && subject=="myroom"){
lcd.clear();
lcd.setCursor(1, 1);
lcd.print("Navin ");
lcd.printByte(3);
lcd.print(" Shravs");
  delay(1000);
  response="";
} 
 if(response == "shravs" && subject=="myroom"){
lcd.clear();
lcd.setCursor(1, 1);
lcd.print("I ");
lcd.printByte(3);
lcd.print(" Shravs");
  delay(1000);
  response="";
}
if(response == "reset" && subject=="myroom"){
         myBroker.publish("server","Device Resetting Via Mqtt"); //Topic name  
        digitalWrite(buzzer,HIGH);    
        delay(2000);
        digitalWrite(buzzer,LOW);
        delay(1000);
        ESP.reset();
        response = "";
        }
     if(response == "restart" && subject=="myroom"){
         myBroker.publish("server","Device Rebooting Via Mqtt"); //Topic name  
        digitalWrite(buzzer,HIGH);    
        delay(2000);
        digitalWrite(buzzer,LOW);
        delay(1000);
        ESP.restart();
        response = "";
        }




/*
 
if (topics=="myroom_current"){

  current = response.toFloat();
  Serial.println("ok");
  Serial.println(current);
  delay(5);
   topics="";  
    response="";
}

if(topics=="myroom_unit"){
  unit = response.toFloat();
delay(5);
  topics="";  
   response="";
  
   
}
*/






     
if(WiFi.status() != WL_CONNECTED && wifistatus== "connected"){
         mqtttimer = millis();   
//      delay(10);
    if(mqtttimer >= 60000){
       lcd.clear();
       lcd.print("Connecting Again");
       lcd.setCursor(0,1);
       lcd.print(mqtttimer);
       ESP.restart();
       }     
   }

   
        if(response != ""){
         myBroker.publish("server","Cleared"); //Topic name 
         response = "";
         Serial.println("Cleared");
     }

  if(spark>22){
  spark= 0;
 }
 spark++;
delay(800);
}
