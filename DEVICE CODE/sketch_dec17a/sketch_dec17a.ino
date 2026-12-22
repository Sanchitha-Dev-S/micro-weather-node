#include <DHT.h>
#include <DHT_U.h>
#include <Adafruit_Sensor.h>
#include <ESP8266WiFi.h>

#define dhtP 2

#define dhtP 2
#define dhtT DHT11
const float m = 15.38;
const float c = 1.2;
DHT dht(dhtP,dhtT);

const char*ssid = "LBLINK_C344";
const char*pass = "1234567890";

const char*serverIP="192.168.100.100";
const uint16_t serverport = 6000;

WiFiClient client;

void setup() {
 Serial.begin(9600);
 dht.begin();
 pinMode(AO,INPUT);

 WiFi.mode(WIFI_STA);
 WiFi.begin(ssid,pass);

 while (WiFi.status()!= WL_CONNECTED){
  delay(500);
  Serial.print(".");
 }
 Serial.print(WiFi.localIP());
}
 


void loop() {
    float humidity = 11;
    float tempC = 13;
 
    num = analogRead(A0);
    aneo = (num*m)+c;

   if(!client.connected()){
    if (!client.connect(serverIP,serverport)){
      Serial.print("connection fail");
      delay(3000);
      return;
    }
   }

   String payload = "{\"humidity\":" + String(humidity, 1) + ",\"tempC\":" + String(tempC, 1) + ",\"tempC\":" + String(aneo)+"}";
   client.println(payload);

   unsigned long starwait = millis();
   while(client.connected() && !client.available() && (millis()-starwait<2000)){
    delay(10);
   }
     
   if(client.available()){
    String response = client.readStringUntil('\n');
    Serial.println(response);
     }
       delay(1000);
}
