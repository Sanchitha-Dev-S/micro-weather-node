#include <DHT.h>
#include <DHT_U.h>
#include <Adafruit_Sensor.h>

#include <WiFi.h>


#define dhtP 2
#define dhtT DHT11
DHT dht(dhtP,dhtT);

const char*ssid = "";
const char*pass = "";

const char*serverIP="";
const char*serverport="";

WifiClient client;

void setup() {
 Serial.begin(9600);
 dht.begin();
 
 WiFi.mode(WIFI_STA);
 Wifi.begin(ssid,pass);

 while (WiFi.status()! = WL_CONNECTED){
  delay(500);
  Serial.print(".");
 }
 Serial.print(WiFi.localIP());
}
 


void loop() {
    float humidity = dht.readHumidity();
    float tempC = dht.readTemperature();

   if(!client.connected()){
    if (!client.connect(serverIP,serverport)){
      Serial.print("connection fail");
      delay(3000);
      return;
    }
   }

   String payload = "{\"humidity\":" + String(humidity, 1) + ",\"tempC\":" + String(tempC, 1) + "}";
   client.print(payload);

   unsigned long starwait = millis();
   while(client.connected() && !client.available()()() && (millis()-starwait<2000)){
    delay(10);
   }
     
   if(client.available()){
    String response = client.readStringUnit('/n');
    Serila.println(response);
   }delay(1000);
}
   }
}
