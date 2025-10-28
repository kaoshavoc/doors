/*************************************************************
  Download latest Blynk library here:
    https://github.com/blynkkk/blynk-library/releases/latest

  Blynk is a platform with iOS and Android apps to control
  Arduino, Raspberry Pi and the likes over the Internet.
  You can easily build graphic interfaces for all your
  projects by simply dragging and dropping widgets.

    Downloads, docs, tutorials: http://www.blynk.cc
    Sketch generator:           http://examples.blynk.cc
    Blynk community:            http://community.blynk.cc
    Follow us:                  http://www.fb.com/blynkapp
                                http://twitter.com/blynk_app

  Blynk library is licensed under MIT license
  This example code is in public domain.

 *************************************************************
  This example runs directly on NodeMCU.

  Note: This requires ESP8266 support package:
    https://github.com/esp8266/Arduino

  Please be sure to select the right NodeMCU module
  in the Tools -> Board menu!

  For advanced settings please follow ESP examples :
   - ESP8266_Standalone_Manual_IP.ino
   - ESP8266_Standalone_SmartConfig.ino
   - ESP8266_Standalone_SSL.ino

  Change WiFi ssid, pass, and Blynk auth token to run :)
  Feel free to apply it to any other example. It's simple!
 *************************************************************/

/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL2tB5nHtdV"
#define BLYNK_TEMPLATE_NAME "light test"
#define BLYNK_AUTH_TOKEN "WttshU-SwGsyuHH88IQAvo3nrF_gQ5AF"


#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <ArduinoOTA.h>               // Do not use the library named exactly this

// You should get Auth Token in the Blynk App.
// Go to the Project Settings (nut icon).
BlynkTimer timer; 

char auth[] = BLYNK_AUTH_TOKEN;// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "CenturyLink5349";
char pass[] = "6un3yb5hn6ym7c";

int value = 0;

void myTimer(){
  value = digitalRead(16);
  Serial.println(value);
  if(value == 0)
  {
    Blynk.virtualWrite(V0,0);
    digitalWrite(LED_BUILTIN,HIGH);
  }
  else
  {
    Blynk.virtualWrite(V0,1);
    digitalWrite(LED_BUILTIN,LOW);
  }
}
void setup()
{
  // Debug console
  Serial.begin(9600);
  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);
  ArduinoOTA.begin();

  //Blynk.begin(auth, ssid, pass);

  timer.setInterval(100L, myTimer);
  
  pinMode(A0,INPUT);
  pinMode(LED_BUILTIN,OUTPUT);
  
  // You can also specify server:
  //Blynk.begin(auth, ssid, pass, IPAddress(192,168,1,100), 8080);
}

void loop()
{
  ArduinoOTA.handle();
  Blynk.run();
  timer.run();
}
