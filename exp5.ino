#include<WiFi.h>
#include"ThingSpeak.h"
#include"DHT.h"

#define DHTPIN 19
#define DHTTYPE DHT11

DHT dht(DHTPIN,DHTTYPE);

const char*ssid="ACENAARTECHNOLOGY";
const char*password="123456789";
WiFiClient client;

unsigned long myChannelNumber=1746705;
const char*myWriteAPIKey="NOXKWYKGYZ75KC2S";

unsigned long lastTime=0;
unsigned long timerDelay=3000;

float temperature;
float humidity;

void readDHT(){
  humidity=dht.readHumidity();
  temperature=dht.readTemperature();
if(isnan(humidity)||isnan(temperature)){
  Serial.println(F("Failed to read from DHT senso!"));
  return;
}
Serial.print("Temperature(°C:");
Serial.println(temperature);
Serial.print("Humidity(%):");
Serial.println(humidity);
}

void setup(){
  Serial.begin(115200);
  dht.begin();

  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);

  Serial.print("Connecting to WiFi...");
  while(WiFi.status()!=WL_CONNECTED){
    WiFi.begin(ssid,password);
    delay(5000);
  }
  Serial.println("\nConnected to WiFi");
}
void loop(){
  if((millis()-lastTime)>timerDelay){
    readDHT();

    ThingSpeak.setField(1,temperature);
    ThingSpeak.setField(2,humidity);

    int x=ThingSpeak.writeFields(myChannelNumber,myWriteAPIKey);
    if(x==200){
      Serial.println("Channel update successful.");
    }else{
      Serial.println("Problem updating channel. HTTP error code"+String(x));
    }
    lastTime=millis();
  }
}

