int a1=9;
int a2=10;
int a3=2;
int a4=0;
void setup() {
  Serial.begin(115200);
 pinMode(a1,INPUT);
  pinMode(a2,INPUT);
   pinMode(a3,INPUT);
    pinMode(a4,INPUT);
}

void loop() {
  Serial.println(digitalRead(a1));
  Serial.println(digitalRead(a2));
  Serial.println(digitalRead(a3));
  Serial.println(digitalRead(a4));
  delay(1000);
  Serial.println("sdfghjklkjhgfghjkllkjhjk,l");
}
