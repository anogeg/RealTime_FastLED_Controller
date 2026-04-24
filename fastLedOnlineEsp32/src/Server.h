#pragma once
#include <ESPAsyncWebServer.h>
#include <SPIFFS.h>
#include <ArduinoJson.h>
#include <FastLED.h>
#include <vector>
#include "LEDEffect.h"
class LedServer
{
public:
    LedServer(CRGB *leds, uint16_t numPixels);
    ~LedServer();

    void setupServer();
    void changeEffect(LEDEffect *&currentEffectPtr, LEDEffect *newEffect);
    LEDEffect *getCurrentEffectPtr();
    
    private:
    AsyncWebServer *_Server;
    CRGB *_Leds;
    uint16_t _NumPixels;
    uint8_t _LedsBrightness;
    uint8_t _FPS;
    JsonDocument _TempDoc;
    LEDEffect *_currentEffectPtr;
    
    void setStyleFilesRoutes();
    void setScriptFilesRoutes();
    void setPagesRoutes();
    void setRealTimeRequestsRoutes();
    
    void setFileRoute(const char *route, const char *type);
    void setPageRoute(const char *route);
    void setRealTimeRequestRoute(const char *route);

    String genericProcessor(const String &var);
    void processEffect(const char *effect);
    void saveEffectConfig(const char *effect);
    void loadEffectConfig(const char *effect);

    CRGB hexToCRGB(String hexColor);
    String crgbToHex(CRGB color);
    std::vector<String> _RoutePaths;
};