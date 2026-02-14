#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

int R=D4;
int G=D5;
int B=D6;

char auth[] = "8216a01bc14341498fd5ab8b2106541e";

char ssid[] = "joybox.com";
char pass[] = "S@mer1972Jbx";

BLYNK_WRITE(V0)
{
  int r = param[0].asInt();
  int g = param[1].asInt();
  int b = param[2].asInt();
  analogWrite(R, 1023-r);
  analogWrite(G, 1023-g);
  analogWrite(B, 1023-b);
}

void setup()
{
  Serial.begin(115200);
}

void loop()
{
}
