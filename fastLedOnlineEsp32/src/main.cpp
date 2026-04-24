#include <Arduino.h>
#include "Server.h"
#include <WiFi.h>

#define STRIP_PIN 4

#define NUM_LEDS 300
CRGB Leds[NUM_LEDS];

const char *SSID = "A moi";
const char *PASSWORD = "ma4gAmoi";

LedServer ledServer(Leds, NUM_LEDS);

void changeEffect(LEDEffect *&currentEffectPtr, LEDEffect *newEffect);
void bootAnimation();

void setup()
{
  delay(100);
  //--------------------------------------------Serial Monitor
  Serial.begin(115200);

  //--------------------------------------------GPIO
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);
  FastLED.addLeds<WS2812B, STRIP_PIN, GRB>(Leds, NUM_LEDS);
  fill_solid(Leds, NUM_LEDS, CRGB::Black);
  FastLED.show();

  //--------------------------------------------SPIFFS
  if (!SPIFFS.begin())
  {
    Serial.println("Erreur SPIFFS");
    return;
  }

  File root = SPIFFS.open("/");
  File file = root.openNextFile();
  while (file)
  {
    Serial.print("File : ");
    Serial.println(file.name());
    file.close();
    file = root.openNextFile();
  }

  //--------------------------------------------WiFi
  WiFi.begin(SSID, PASSWORD);
  // Serial.print("Tentative de connexion...");

  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(100);
  }

  Serial.println("\n");
  Serial.println("Connexion etablie!");
  Serial.print("Adresse IP: ");
  Serial.println(WiFi.localIP());


  ledServer.setupServer();
  Serial.println("Serveur actif!");

  bootAnimation();
  digitalWrite(LED_BUILTIN, LOW);
}

void loop()
{
  EVERY_N_MILLISECONDS_I(renderTimer, 0)
  {
    renderTimer.setPeriod(ledServer.getCurrentEffectPtr()->getInterval());
    ledServer.getCurrentEffectPtr()->render();
  }

  EVERY_N_MILLISECONDS_I(glintTimer, 0)
  {
    glintTimer.setPeriod(ledServer.getCurrentEffectPtr()->getGlintInterval());
    ledServer.getCurrentEffectPtr()->renderGlint();
  }
}

// void changeEffect(LEDEffect *&currentEffectPtr, LEDEffect *newEffect)
// {
//   if (currentEffectPtr != nullptr)
//   {
//     delete currentEffectPtr;
//     currentEffectPtr = nullptr;
//   }
//   currentEffectPtr = newEffect;
// }
void bootAnimation()
{
  byte i, j, k;
  while (i != 126 || j != 126)
  {
    i = beatsin8(6, 64, 192);
    j = beatsin8(12, 64, 192);
    k = beatsin8(20, 64, 192);

    Leds[i + 22] = CRGB::Red;
    Leds[j + 22] = CRGB::Gray;
    Leds[k + 22] = CRGB::Blue;

    fadeToBlackBy(Leds, NUM_LEDS, 16);
    FastLED.show();
  }
  Leds[148] |= Leds[k + 22];
  while (Leds[148] > 0)
  {
    fadeToBlackBy(Leds, NUM_LEDS, 16);
    FastLED.show();
    FastLED.delay(10);
  }
}