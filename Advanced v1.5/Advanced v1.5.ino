/**
 * WiFiManager advanced demo, contains advanced configurartion options
 * Implements TRIGGEN_PIN button press, press for ondemand configportal, hold for 3 seconds for reset settings.
 Wifi Manager + OTA + DHT + U74HC595AN issue + Adafruit sending + Adafruit Receving? issue + HTML Login? + HTML Buttons? 

switch4 = A0; problem
switch3 = SD3 = 10 high on boot
switch2 = SD2 = 9 high on boot
switch1= D0 = 16; high on boot
SCL= D1= 5; 
SDL= D2= 4;
pot= D3 = 0
// Trigger pin = D3 = 1 need to change
DHT pin = D4 = 2  variable h and t
onboardrelay = D5 =14;
const int dataPin = D6 = 12 ;
const int clockPin = D7 = 13;
const int latchPin = D8 = 15;
shift1-relay1
shift2-relay2
shift3-relay3
shift4-relay4
shift5-
shift6-
shift7-
shift8-buzzer



 */


#include <WiFiManager.h> // https://github.com/tzapu/WiFiManager
#include <ArduinoOTA.h>
#include "DHT.h"
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 20, 4);

#include <EEPROM.h>
int address = 0;
byte value;

//#define TRIGGER_PIN 4
const int switch1 = 16;
const int switch2 = 3;
const int switch3 = 10;
const int switch4 = 14;
const int ledpot = 0;
#define DHTPIN 2     // Digital pin connected to the DHT sensor
const int dataPin = 12 ;
const int clockPin = 13;
const int latchPin = 15;


DHT dht(DHTPIN, DHT11);
byte shift1 = 0;
int ledpot_value=0;

int status_switch1,status_switch2,status_switch3,status_switch4;
int s1,s2,s3,s4=0;
/************************* Adafruit.io Setup *********************************/

#define AIO_SERVER      "io.adafruit.com"
#define AIO_SERVERPORT  1883

WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_USERNAME, AIO_KEY);
Adafruit_MQTT_Publish temp = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/temp");
Adafruit_MQTT_Publish humi = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/humi");
//Adafruit_MQTT_Publish doorsensor = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/doorsensor");
Adafruit_MQTT_Subscribe button1 = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/switches.switch1", MQTT_QOS_1);
Adafruit_MQTT_Subscribe button2 = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/switches.switch2", MQTT_QOS_1);
Adafruit_MQTT_Subscribe button3 = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/switches.switch3", MQTT_QOS_1);
Adafruit_MQTT_Subscribe button4 = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/switches.switch4", MQTT_QOS_1);
Adafruit_MQTT_Subscribe button5 = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/switches.switch5", MQTT_QOS_1);
Adafruit_MQTT_Subscribe button6 = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/switches.switch6", MQTT_QOS_1);
Adafruit_MQTT_Subscribe button7 = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/switches.switch7", MQTT_QOS_1);
Adafruit_MQTT_Subscribe button8 = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/switches.switch8", MQTT_QOS_1);

// wifimanager can run in a blocking mode or a non blocking mode
// Be sure to know how to process loops with no delay() if using non blocking
bool wm_nonblocking = false; // change to true to use non blocking

WiFiManager wm; // global wm instance
WiFiManagerParameter custom_field; // global param ( for non blocking w params )

void setup() {
  WiFi.mode(WIFI_STA); // explicitly set mode, esp defaults to STA+AP  
  Serial.begin(115200);
   EEPROM.begin(512);
  dht.begin();  
  Serial.setDebugOutput(true);  
  delay(3000);
 // pinMode(TRIGGER_PIN, INPUT);
  pinMode(switch1,INPUT);
  pinMode(switch2,INPUT);
  pinMode(switch3,INPUT);
  pinMode(switch4,INPUT);
  pinMode(ledpot,OUTPUT);
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);
  lcd.begin();
  lcd.home();
  lcd.print("Sparkbuzzer");
  delay(1000);

  // wm.resetSettings(); // wipe settings

  if(wm_nonblocking) wm.setConfigPortalBlocking(false);

  // add a custom input field
  int customFieldLength = 40;
  // new (&custom_field) WiFiManagerParameter("customfieldid", "Custom Field Label", "Custom Field Value", customFieldLength,"placeholder=\"Custom Field Placeholder\"");
  
  // test custom html input type(checkbox)
  // new (&custom_field) WiFiManagerParameter("customfieldid", "Custom Field Label", "Custom Field Value", customFieldLength,"placeholder=\"Custom Field Placeholder\" type=\"checkbox\""); // custom html type
  
  // test custom html(radio)
  const char* custom_radio_str = "<br/><label for='customfieldid'>Custom Field Label</label><input type='radio' name='customfieldid' value='1' checked> One<br><input type='radio' name='customfieldid' value='2'> Two<br><input type='radio' name='customfieldid' value='3'> Three";
  new (&custom_field) WiFiManagerParameter(custom_radio_str); // custom html input
  
  wm.addParameter(&custom_field);
  wm.setSaveParamsCallback(saveParamCallback);

  // custom menu via array or vector
  // 
  // menu tokens, "wifi","wifinoscan","info","param","close","sep","erase","restart","exit" (sep is seperator) (if param is in menu, params will not show up in wifi page!)
  // const char* menu[] = {"wifi","info","param","sep","restart","exit"}; 
  // wm.setMenu(menu,6);
  std::vector<const char *> menu = {"wifi","info","param","sep","restart","exit"};
  wm.setMenu(menu);

  // set dark theme
  wm.setClass("invert");


  //set static ip
  // wm.setSTAStaticIPConfig(IPAddress(10,0,1,99), IPAddress(10,0,1,1), IPAddress(255,255,255,0)); // set static ip,gw,sn
  // wm.setShowStaticFields(true); // force show static ip fields
  // wm.setShowDnsFields(true);    // force show dns field always

  // wm.setConnectTimeout(20); // how long to try to connect for before continuing
  wm.setConfigPortalTimeout(60); // auto close configportal after n seconds
  // wm.setCaptivePortalEnable(false); // disable captive portal redirection
  // wm.setAPClientCheck(true); // avoid timeout if client connected to softap

  // wifi scan settings
  // wm.setRemoveDuplicateAPs(false); // do not remove duplicate ap names (true)
  // wm.setMinimumSignalQuality(20);  // set min RSSI (percentage) to show in scans, null = 8%
  // wm.setShowInfoErase(false);      // do not show erase button on info page
   wm.setScanDispPerc(true);       // show RSSI as percentage not graph icons
  
  // wm.setBreakAfterConfig(true);   // always exit configportal even if wifi save fails

  bool res;
  // res = wm.autoConnect(); // auto generated AP name from chipid
  // res = wm.autoConnect("AutoConnectAP"); // anonymous ap
  res = wm.autoConnect("admin","admin123"); // password protected ap

  if(!res) {
    Serial.println("Failed to connect or hit timeout");
    // ESP.restart();
  } 
  else {
    //if you get here you have connected to the WiFi    
    Serial.println("connected...to wifi)");
  }
  ArduinoOTA.setHostname("admin");
  ArduinoOTA.setPassword("admin123");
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
    lcd.clear();
    lcd.print("OTA End");

  });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
    lcd.clear();
    lcd.print((progress / (total / 100)));
    delay(10);
  });
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Error[%u]: ", "error");
  });
  ArduinoOTA.begin();

  mqtt.subscribe(&button1);  // adafruit
  mqtt.subscribe(&button2);
  mqtt.subscribe(&button3);
  mqtt.subscribe(&button4);
  mqtt.subscribe(&button5);
  mqtt.subscribe(&button6);
  mqtt.subscribe(&button7);
  mqtt.subscribe(&button8);
}

void updateShift1()
{
   digitalWrite(latchPin, LOW);
   shiftOut(dataPin, clockPin, MSBFIRST, shift1);
   digitalWrite(latchPin, HIGH);
}





void checkSwitch(){

  if ( status_switch1 == HIGH ) {
    lcd.clear();
    lcd.print("Switch1");
    if(s1==0){
      s1=1;
      bitClear(shift1, 1); updateShift1();
    }else{
      s1=0;
      bitSet(shift1, 1); updateShift1();
    }
  return;
  }
  if ( status_switch2 == LOW ) {
    lcd.clear();
    lcd.print("Switch2");
    if(ledpot_value==0){
      ledpot_value=255;
      Serial.println(ledpot_value);
      bitSet(shift1, 2); updateShift1();
    }
    else if(ledpot_value==85){
      ledpot_value=170;
      bitSet(shift1, 2); updateShift1();
      Serial.println(ledpot_value);
    }
    else if(ledpot_value==170){
      ledpot_value=255;
      bitSet(shift1, 2); updateShift1();
      Serial.println(ledpot_value);
    }
    else if(ledpot_value==255){
      ledpot_value=0;
      bitClear(shift1, 2); updateShift1();  
      Serial.println(ledpot_value);
    }
      digitalWrite(ledpot,ledpot_value);
      Serial.println("ledpot_value updated");
      return;
  }


  
  if (status_switch3 == 1 ) {
    lcd.clear();
    if(s3==0){
      s3=0;
      lcd.print("Switch3 OFF");
      bitClear(shift1, 3); updateShift1();
    }else{
      s3=1;      
      lcd.print("Switch3 ON");      
      bitSet(shift1, 3); updateShift1();
    }
  }
  if (status_switch4 == HIGH ) {
    lcd.clear();
    lcd.print("Pressed Switch4");
    if(s4==1){
      s4=0;
      bitClear(shift1, 4); updateShift1();
    }else{
      s4=1;
      bitSet(shift1, 4); updateShift1();
    }
  }
}
/**
void checkButton(){
  // check for button press
  if ( digitalRead(TRIGGER_PIN) == LOW ) {
    // poor mans debounce/press-hold, code not ideal for production
    delay(50);
    if( digitalRead(TRIGGER_PIN) == LOW ){
      Serial.println("Button Pressed");
      // still holding button for 3000 ms, reset settings, code not ideaa for production
      delay(3000); // reset delay hold
      if( digitalRead(TRIGGER_PIN) == LOW ){
        Serial.println("Button Held");
        Serial.println("Erasing Config, restarting");
        wm.resetSettings();
        ESP.restart();
      }
      
      // start portal w delay
      Serial.println("Starting config portal");
      wm.setConfigPortalTimeout(120);
      
      if (!wm.startConfigPortal("OnDemandAP","password")) {
        Serial.println("failed to connect or hit timeout");
        delay(3000);
        // ESP.restart();
      } else {
        //if you get here you have connected to the WiFi
        Serial.println("connected...yeey :)");
      }
    }
  }
}**/


String getParam(String name){
  //read parameter from server, for customhmtl input
  String value;
  if(wm.server->hasArg(name)) {
    value = wm.server->arg(name);
  }
  return value;
}

void saveParamCallback(){
  Serial.println("[CALLBACK] saveParamCallback fired");
  Serial.println("PARAM customfieldid = " + getParam("customfieldid"));
}

void MQTT_connect() {
  int8_t ret;

  // Stop if already connected.
  if (mqtt.connected()) {
    return;
  }

  Serial.print("Connecting to MQTT... ");

  uint8_t retries = 3;
  while ((ret = mqtt.connect()) != 0) { // connect will return 0 for connected
       Serial.println(mqtt.connectErrorString(ret));
       Serial.println("Retrying MQTT connection in 10 seconds...");
       mqtt.disconnect();
       delay(10000);  // wait 10 seconds
       retries--;
       if (retries == 0) {
         // basically die and wait for WDT to reset me
         while (1);
       }
  }
  Serial.println("MQTT Connected!");
 }

void loop() {
  if(wm_nonblocking) wm.process(); // avoid delays() in loop when non-blocking and other long running code  
 // checkButton();
  ArduinoOTA.handle();
  MQTT_connect();  
  Adafruit_MQTT_Subscribe *subscription;
  // put your main code here, to run repeatedly:
  float h = dht.readHumidity();
  float t = dht.readTemperature();
//  Serial.print(F("Humidity: "));
//  Serial.print(h);
//  Serial.print(F("%  Temperature: "));
//  Serial.print(t);
//  Serial.println(F("°C "));

//  lcd.clear();
//  lcd.print("Temp: ");
//  lcd.print(t);
//  lcd.print(" \xC2\xB0");
//  lcd.setCursor(0,1);
//  lcd.print("Humi: ");
//  lcd.print(h);
//  lcd.print("%");  
  
 status_switch1 = digitalRead(switch1);
 status_switch2 = digitalRead(switch2);
 status_switch3 = digitalRead(switch3);
 status_switch4 = digitalRead(switch4);
 delay(500);
 checkSwitch();

//  value = EEPROM.read(address);
lcd.clear();
  lcd.print(address);
   lcd.setCursor(0,1);
//  lcd.print(value, DEC);

  lcd.print(value);
  // advance to the next address of the EEPROM
  address = address + 1;

  // there are only 512 bytes of EEPROM, from 0 to 511, so if we're
  // on address 512, wrap around to address 0
  if (address == 512) {
    address = 0;
  }
//   if (! humi.publish(h) & ! temp.publish(t)) {
//     Serial.println(F("Failed"));
//  } else {
//     Serial.println(F("OK!"));
//     delay(5000);
//   }    
 while ((subscription = mqtt.readSubscription(1000))) {


//   if (subscription == &button3) {
//    uint16_t speedvalue = atoi((char *)button3.lastread);  // convert to a number
//    // DynamicJsonBuffer jsonS;
//    // JsonObject& doc = jsonS.createObject();
//    Serial.println(speedvalue);
//    digitalWrite(ledpot,speedvalue);
//    // lcd.clear();
//    // lcd.print("Ph sets to:");
//    // lcd.print(sliderval);
//    delay(10);
//   }
   if (subscription == &button1) {
    String respond = (char *)button1.lastread;
    status_switch1 = 1;
    lcd.clear();
    lcd.print("MQTT1");
   }
   if (subscription == &button2) {
    String respond = (char *)button2.lastread;
    status_switch2 = LOW;
    lcd.clear();
    lcd.print("MQTT2");
   }
   if (subscription == &button3) {
    String respond = (char *)button3.lastread;
    status_switch3 = 1;
    lcd.clear();
    lcd.print("MQTT3");
   }   
   if (subscription == &button4) {
    String respond = (char *)button4.lastread;
    status_switch4 = 1;
    lcd.clear();
    lcd.print("MQTT4");
   }
   if (subscription == &button5) {
    String respond = (char *)button5.lastread;
    lcd.clear();
    lcd.print("MQTT5");
   }
   if (subscription == &button6) {
    String respond = (char *)button6.lastread;
    lcd.clear();
    lcd.print("MQTT6");
   }
   if (subscription == &button7) {
    String respond = (char *)button7.lastread;
    lcd.clear();
    lcd.print("MQTT7");
   }
   if (subscription == &button8) {
    String respond = (char *)button8.lastread;
    lcd.clear();
    lcd.print("MQTT8");
   }  
  // bitClear(shift1, 5); updateShift1();
  // bitClear(shift1, 6); updateShift1();  
  // bitClear(shift1, 7); updateShift1();
  // bitClear(shift1, 8); updateShift1();
  // delay(300);                       // wait for a second
  // bitSet(shift1, 5); updateShift1();
  // bitSet(shift1, 6); updateShift1();
  // bitSet(shift1, 7); updateShift1();
  // bitSet(shift1, 8); updateShift1();
  checkSwitch();
 

}}
