#include "Server.h"

LedServer::LedServer(CRGB *leds, uint16_t numPixels)
{
  _Server = new AsyncWebServer(80);
  _Leds = leds;
  _NumPixels = numPixels;
  _currentEffectPtr = nullptr;
  _LedsBrightness = 127;
  _FPS = 30;
}
LedServer::~LedServer()
{
  delete _Server;
}

//-------------------------------Public
void LedServer::setupServer()
{
  setStyleFilesRoutes();
  setScriptFilesRoutes();
  setPagesRoutes();
  setRealTimeRequestsRoutes();

  changeEffect(_currentEffectPtr, new FillSolidEffect(_Leds, _NumPixels));

  _Server->begin();
}
LEDEffect *LedServer::getCurrentEffectPtr()
{
  return _currentEffectPtr;
}
void LedServer::changeEffect(LEDEffect *&currentEffectPtr, LEDEffect *newEffect)
{
  if (currentEffectPtr != nullptr)
  {
    delete currentEffectPtr;
    currentEffectPtr = nullptr;
  }
  currentEffectPtr = newEffect;
}

//-------------------------------Private
void LedServer::setStyleFilesRoutes()
{
  setFileRoute("/style/global.css", "text/css");
  setFileRoute("/style/style_main.css", "text/css");
  setFileRoute("/style/style_fillSolid.css", "text/css");
  setFileRoute("/style/style_fillGradient.css", "text/css");
  setFileRoute("/style/style_fillPalette.css", "text/css");
  setFileRoute("/style/style_fade.css", "text/css");
  setFileRoute("/style/style_colorWipe.css", "text/css");
  setFileRoute("/style/style_randomStick.css", "text/css");
}

void LedServer::setScriptFilesRoutes()
{
  setFileRoute("/javascript/utilities.js", "text/javascript");
  setFileRoute("/javascript/main.js", "text/javascript");
  setFileRoute("/javascript/fillSolid.js", "text/javascript");
  setFileRoute("/javascript/fillGradient.js", "text/javascript");
  setFileRoute("/javascript/fillPalette.js", "text/javascript");
  setFileRoute("/javascript/fade.js", "text/javascript");
  setFileRoute("/javascript/colorWipe.js", "text/javascript");
  setFileRoute("/javascript/randomStick.js", "text/javascript");
}

void LedServer::setPagesRoutes()
{
  _Server->on("/", HTTP_GET, [](AsyncWebServerRequest *request)
              { request->redirect("/main"); });
  setPageRoute("main");
  setPageRoute("fillSolid");
  setPageRoute("fillGradient");
  setPageRoute("fillPalette");
  setPageRoute("fade");
  setPageRoute("colorWipe");
  setPageRoute("randomStick");
}

void LedServer::setRealTimeRequestsRoutes()
{
  _Server->on("/power", HTTP_POST, [this](AsyncWebServerRequest *request)
              { 
      JsonDocument doc;
      doc["watts"] = ((calculate_unscaled_power_mW(_Leds, _NumPixels) - 1500) * (_LedsBrightness / 255.0) + 1500) / 1000.0;
      request->send(200, "application/json", doc.as<String>());
      doc.clear(); });

  setRealTimeRequestRoute("main");
  setRealTimeRequestRoute("fillSolid");
  setRealTimeRequestRoute("fillGradient");
  setRealTimeRequestRoute("fillPalette");
  setRealTimeRequestRoute("fade");
  setRealTimeRequestRoute("colorWipe");
  setRealTimeRequestRoute("randomStick");
}

String LedServer::genericProcessor(const String &var)
{
  if (_TempDoc.isNull())
    return String();

  // On convertit en minuscule pour éviter les erreurs de frappe
  String key = var;
  key.toLowerCase();

  JsonVariant v;

  // Gestion des clés imbriquées (ex: palette_color1 ou sin_0)
  if (key.indexOf('_') != -1)
  {
    int underscorePos = key.indexOf('_');
    String rootKey = key.substring(0, underscorePos);
    String subKey = key.substring(underscorePos + 1);

    // Si c'est un index de tableau (ex: sin_0)
    if (isDigit(subKey[0]))
    {
      int index = subKey.toInt();
      v = _TempDoc[rootKey][index];
    }
    // Si c'est un objet imbriqué (ex: palette_color1)
    else
    {
      v = _TempDoc[rootKey][subKey];
    }
  }
  else
  {
    v = _TempDoc[key];
  }

  Serial.println(var + " : " + v.as<String>());

  if (v.isNull())
    return String();

  // AUTO-DETECTION COULEUR : Si c'est un tableau de 3 éléments [R, G, B]
  // if (v.is<JsonArray>() && v.size() == 3)
  // {
  //   CRGB c(v[0], v[1], v[2]);
  //   return crgbToHex(c);
  // }

  return v.as<String>();
}

void LedServer::setFileRoute(const char *route, const char *type)
{
  _Server->on(route, HTTP_GET, [route, type](AsyncWebServerRequest *request)
              { request->send(SPIFFS, route, type); });
}

void LedServer::setPageRoute(const char *route)
{
  _RoutePaths.push_back("/" + String(route));
  _Server->on(_RoutePaths.back().c_str(), HTTP_GET, [this, route](AsyncWebServerRequest *request)
              {
    String path = route;
    Serial.println(path);
    loadEffectConfig(route);

    serializeJson(_TempDoc, Serial);

    processEffect(path.c_str());

    request->send(SPIFFS, "/" + path + ".html", "text/html", false, [this](const String &var){
      return this->genericProcessor(var);
    }); });
}

void LedServer::setRealTimeRequestRoute(const char *route)
{
  _Server->on("/" + String(route) + "/update", HTTP_POST, [this, route](AsyncWebServerRequest *request)
              { request->send(200); }, NULL, [this, route](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
              {
      deserializeJson(_TempDoc, (const char*)data);
      processEffect(route); });
}

void LedServer::processEffect(const char *effect)
{
  if (strcmp(effect, "main") == 0)
  {
    _LedsBrightness = _TempDoc["brightness"];
    _FPS = _TempDoc["fps"];
    _currentEffectPtr->setBrightness(_LedsBrightness);
    _currentEffectPtr->setInterval(1000 / _FPS);
    uint8_t active = _TempDoc["glint"]["active"];
    if (active > 0)
      _currentEffectPtr->addGlint(_TempDoc["glint"]["chance"], _TempDoc["glint"]["time"]);
    else
      _currentEffectPtr->removeGlint();
  }

  else if (strcmp(effect, "fillSolid") == 0)
  {
    CRGB color = hexToCRGB(_TempDoc["color"]);
    uint8_t density = _TempDoc["density"];
    uint8_t rgb = _TempDoc["rgb"][0];
    uint8_t saturation = _TempDoc["rgb"][1];
    uint16_t rgbInterval = _TempDoc["rgb"][2];
    // changeEffect(_currentEffectPtr, new FillSolidEffect(_Leds, _NumPixels, color, density));
    if (_currentEffectPtr->getEffectType() != FILLSOLID)
    {
      changeEffect(_currentEffectPtr, new FillSolidEffect(_Leds, _NumPixels));
      _currentEffectPtr->setBrightness(_LedsBrightness);
      _currentEffectPtr->setInterval(1000 / _FPS);
    }

    FillSolidEffect *f = static_cast<FillSolidEffect *>(_currentEffectPtr);
    f->setRgb(rgb > 0, saturation, rgbInterval);
    if (density < 1)
      fill_solid(_Leds, _NumPixels, CRGB::Black);
    f->setParameters(color, density > 0);
  }

  else if (strcmp(effect, "fillGradient") == 0)
  {
    CRGB color1 = hexToCRGB(_TempDoc["color1"]);
    CRGB color2 = hexToCRGB(_TempDoc["color2"]);
    uint8_t shortestPath = _TempDoc["lenghthue"];

    if (_currentEffectPtr->getEffectType() != FILLGRADIENT)
    {
      changeEffect(_currentEffectPtr, new FillGradientEffect(_Leds, _NumPixels));
      _currentEffectPtr->setBrightness(_LedsBrightness);
      _currentEffectPtr->setInterval(1000 / _FPS);
    }

    FillGradientEffect *f = static_cast<FillGradientEffect *>(_currentEffectPtr);
    f->setParameters(color1, color2, shortestPath > 0);
  }

  else if (strcmp(effect, "fillPalette") == 0)
  {
    uint8_t blendType = _TempDoc["palette"]["blendtype"];
    int8_t palette = _TempDoc["palette"]["palette"];
    uint8_t direction = _TempDoc["direction"];
    uint8_t deltaIndex = _TempDoc["deltaindex"];
    uint8_t bpm = _TempDoc["sin"][0];
    uint8_t low = _TempDoc["sin"][1];
    uint8_t high = _TempDoc["sin"][2];

    if (_currentEffectPtr->getEffectType() != FILLPALETTE)
    {
      changeEffect(_currentEffectPtr, new FillPaletteEffect(_Leds, _NumPixels));
      _currentEffectPtr->setBrightness(_LedsBrightness);
      _currentEffectPtr->setBrightness(_FPS);
    }

    else if (palette == -1)
      loadEffectConfig("CustomPalette");

    FillPaletteEffect *f = static_cast<FillPaletteEffect *>(_currentEffectPtr);
    f->setParameters(deltaIndex, (DirectionType)direction, (TBlendType)blendType);

    if (palette < 1){
      CRGB color1 = hexToCRGB(_TempDoc["palette"]["color1"]);
      CRGB color2 = hexToCRGB(_TempDoc["palette"]["color2"]);
      CRGB color3 = hexToCRGB(_TempDoc["palette"]["color3"]);
      CRGB color4 = hexToCRGB(_TempDoc["palette"]["color4"]);
      f->setPalette(CRGBPalette16(color1, color2, color3, color4));
    }
    else
      f->setPalette(palette);

    f->setSine(bpm, low, high);
  }

  else if (strcmp(effect, "fade") == 0){
    CRGB color1 = hexToCRGB(_TempDoc["color1"]);
    CRGB color2 = hexToCRGB(_TempDoc["color2"]);
    uint16_t totalSteps = _TempDoc["totalsteps"];

    if (_currentEffectPtr->getEffectType() != FADE)
    {
      changeEffect(_currentEffectPtr, new FadeEffect(_Leds, _NumPixels));
      _currentEffectPtr->setBrightness(_LedsBrightness);
      _currentEffectPtr->setInterval(1000 / _FPS);
    }

    FadeEffect *f = static_cast<FadeEffect *>(_currentEffectPtr);
    f->setParameters(color1, color2, totalSteps);
  }

  else if (strcmp(effect, "colorWipe") == 0){
    uint8_t direction = _TempDoc["direction"];
    uint8_t bpm = _TempDoc["sin"][0];
    uint8_t low = _TempDoc["sin"][1];
    uint8_t high = _TempDoc["sin"][2];

    uint8_t rgb = _TempDoc["rgb"][0];
    uint8_t saturation = _TempDoc["rgb"][1];
    uint16_t rgbInterval = _TempDoc["rgb"][2];

    if (_currentEffectPtr->getEffectType() != COLORWIPE)
    {
      changeEffect(_currentEffectPtr, new ColorWipeEffect(_Leds, _NumPixels));
      _currentEffectPtr->setBrightness(_LedsBrightness);
      _currentEffectPtr->setInterval(1000 / _FPS);
    }

    ColorWipeEffect *f = static_cast<ColorWipeEffect *>(_currentEffectPtr);
    fill_solid(_Leds, _NumPixels, CRGB::Black);
    f->setParameters((DirectionType)direction);
    f->setSine(bpm, low, high);
    f->setRgb(rgb > 0, 0, saturation, rgbInterval);
  }

  else if (strcmp(effect, "randomStick") == 0){
    uint8_t allHues = _TempDoc["hues"][0];
    CRGB lowHue = hexToCRGB(_TempDoc["hues"][1]);
    CRGB highHue = hexToCRGB(_TempDoc["hues"][2]);

    uint8_t rgb = _TempDoc["rgb"][0];
    uint8_t saturation = _TempDoc["rgb"][1];
    uint16_t rgbInterval = _TempDoc["rgb"][2];

    uint8_t spread = _TempDoc["spread"];
    uint8_t randomColor = _TempDoc["randomcolor"];
    uint8_t spawnOdd = _TempDoc["spawnodds"];
    uint8_t blend = _TempDoc["blend"];

    uint8_t lengthMin = _TempDoc["length"][0];
    uint8_t lengthMax = _TempDoc["length"][1];

    CRGB color = hexToCRGB(_TempDoc["color"]);

    if (_currentEffectPtr->getEffectType() != RANDOMSTICK)
    {
      changeEffect(_currentEffectPtr, new RandomStickEffect(_Leds, _NumPixels));
      _currentEffectPtr->setBrightness(_LedsBrightness);
      _currentEffectPtr->setInterval(1000 / _FPS);
    }

    RandomStickEffect *f = static_cast<RandomStickEffect *>(_currentEffectPtr);
    f->setParameters(spawnOdd, lengthMin, lengthMax, blend, spread > 0, randomColor > 0);
    f->setColor(color);
    f->setRgb(rgb > 0, 0, saturation, rgbInterval);
    f->setHueRange(allHues < 1, lowHue, highHue);
  }

  uint8_t store = _TempDoc["store"];
  if (store == 1)
    saveEffectConfig(effect);
}

void LedServer::saveEffectConfig(const char *effect)
{
  File file = SPIFFS.open("/json/" + String(effect) + ".json", "w");
  serializeJson(_TempDoc, file);
  file.close();
}
void LedServer::loadEffectConfig(const char *effect)
{
  File file = SPIFFS.open("/json/" + String(effect) + ".json", "r");
  deserializeJson(_TempDoc, file);
  file.close();
}

CRGB LedServer::hexToCRGB(String hexColor)
{
  if (hexColor.startsWith("#"))
    hexColor.remove(0, 1);
  long number = strtol(hexColor.c_str(), nullptr, 16);
  return CRGB((number >> 16) & 0xFF, (number >> 8) & 0xFF, number & 0xFF);
}

String LedServer::crgbToHex(CRGB color)
{
  char hex[8];
  sprintf(hex, "#%02X%02X%02X", color.r, color.g, color.b);
  return String(hex);
}