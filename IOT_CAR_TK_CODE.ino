// =====================================================================
// Multifunction Semi-Autonomous Vehicle - IoT drive mode (NodeMCU + Blynk)
// ---------------------------------------------------------------------
// Board:    NodeMCU ESP8266
// Drive:    4-channel relay module, active-LOW (LOW = on, HIGH = off;
//           all relays start OFF)
// Serial:   9600 baud
//
// Relay pins (as defined below):
//   relay1  GPIO14 / D5      relay3  GPIO13 / D7
//   relay2  GPIO12 / D6      relay4  GPIO15 / D8
//
// Blynk virtual pins (hold-to-move buttons):
//   V0  forward   -> relay1 + relay3
//   V1  backward  -> relay2 + relay4
//   V2  right     -> relay1 + relay4
//   V3  left      -> relay2 + relay3
//   Releasing a button switches its two relays off again.
//
// The line-following / obstacle mode is in LINE_FOLLOWING_WITH_OBSTACLE.ino.
//
// Before uploading: set your own BLYNK_TEMPLATE_ID / NAME,
// YOUR_AUTH_TOKEN, YOUR_WIFI_SSID and YOUR_WIFI_PASSWORD below.
//
// Author: Technolokar (Ajay Arjun Mannolkar)
// =====================================================================

//This code is written to control the four wheel drive system using the relay module Check-out the wiring before using this code.

#define BLYNK_TEMPLATE_ID "TMPLlKf684b_"
#define BLYNK_TEMPLATE_NAME "car iot based"
#include <Blynk.h>
#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char auth[] = "YOUR_AUTH_TOKEN";
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

int relay1 = 14; 
int relay2 = 12;
int relay3 = 13; 
int relay4 = 15;

void setup() 
{
 pinMode(relay1, OUTPUT);
 pinMode(relay2, OUTPUT);
 pinMode(relay3, OUTPUT);
 pinMode(relay4, OUTPUT);

 digitalWrite(relay1, HIGH);
 digitalWrite(relay2, HIGH);
 digitalWrite(relay3, HIGH);
 digitalWrite(relay4, HIGH); 

 Serial.begin(9600);
 Blynk.begin(auth, ssid, pass);

}

void loop() 
{
 Blynk.run();
}

BLYNK_WRITE(V0)
{
  int forward = param.asInt();
  if (forward == 1)
    {
      Serial.println("Moving FORWARD");
      digitalWrite(relay1,LOW);
      digitalWrite(relay3,LOW);
    }
  else
    {
      Serial.println("Stop");
      digitalWrite(relay1,HIGH);
      digitalWrite(relay3,HIGH);
    }
}

BLYNK_WRITE(V1)
{
  int back = param.asInt();
  if (back == 1)
    {
      Serial.println("Moving BACK");
      digitalWrite(relay2,LOW);
      digitalWrite(relay4,LOW);
    }
  else
    {
      Serial.println("Stop");
      digitalWrite(relay2,HIGH);
      digitalWrite(relay4,HIGH);
    }
}

BLYNK_WRITE(V2)
{
  int right = param.asInt();
  if (right == 1)
    {
      Serial.println("Moving RIGHT");
      digitalWrite(relay1,LOW);
      digitalWrite(relay4,LOW);
    }
  else
    {
      Serial.println("Stop");
      digitalWrite(relay1,HIGH);
      digitalWrite(relay4,HIGH);
    }
}

BLYNK_WRITE(V3)
{
  int left = param.asInt();
  if (left == 1)
    {
      Serial.println("Moving LEFT");
      digitalWrite(relay2,LOW);
      digitalWrite(relay3,LOW);
    }
  else
    {
      Serial.println("Stop");
      digitalWrite(relay2,HIGH);
      digitalWrite(relay3,HIGH);
    }
}

