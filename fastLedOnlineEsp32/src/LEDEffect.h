#pragma once
#include <FastLED.h>
#include "Pal.h"

#define RANDOM_SEED_PIN 14

enum DirectionType
{
    FORWARD,
    REVERSE,
    SINE,
    BOUNCE
};

enum EffectType
{
    FILLSOLID,
    FILLGRADIENT,
    FILLPALETTE,
    FADE,
    COLORWIPE,
    RANDOMSTICK,
    FLUSHPALETTE,
    TWINKLEPALLETTETOBLACK,
    SPARKLE,
    CONFETTI,
    RANDOMTAIL,
    COMET,
    RAINBOW,
    FIRE,
    PALETTERANDOM
};

//----------------------------------------------------LEDEffect
class LEDEffect
{
public:
    CRGB *_Leds;
    uint16_t _NumPixels;
    uint8_t _Brightness;
    uint16_t _Interval;

    bool _Glint;
    uint8_t _GlintChance;
    uint8_t _GlintInterval;
    uint16_t _GlintPixNum;
    CRGB _GlintPixColor;

    LEDEffect(CRGB *leds, uint16_t numPixels);
    virtual ~LEDEffect();
    virtual void render() = 0;

    void setInterval(uint16_t interval);
    void setBrightness(uint8_t brightness);

    uint16_t getInterval();
    uint8_t getBrightness();

    void addGlint(uint8_t chance = 20, uint8_t interval = 100);
    void removeGlint();
    void renderGlint();
    uint8_t getGlintInterval();

    virtual EffectType getEffectType() = 0;

    // virtual void setRgb();//bool rgb, uint8_t hue, uint8_t saturation, uint16_t rgbInterval);
    // virtual void setRgb(bool rgb, uint8_t saturation, uint16_t rgbInterval);
    // virtual void setRgb(bool rgb, uint8_t hue, uint16_t rgbInterval);
    // virtual void setRgb(bool rgb, uint16_t rgbInterval);

    // virtual void setSine(uint8_t bpm, uint16_t minPos, uint16_t maxPos);

    // virtual void setBlend(uint8_t blend, uint8_t min, uint8_t max);

    // virtual void setColor(CRGB color);

protected:
    void rgbToHsv(CRGB color, uint8_t &h, uint8_t &s, uint8_t &v);
};

//----------------------------------------------------FillSolidEffect
class FillSolidEffect : public LEDEffect
{
public:
    CRGB _Color;
    bool _Density;

    bool _Rgb;
    uint16_t _RgbInterval;
    uint8_t _Hue;
    uint8_t _Saturation;

    FillSolidEffect(CRGB *leds, uint16_t numPixels);

    void render();
    void setRgb(bool rgb, uint8_t saturation, uint16_t _RgbInterval);
    void setParameters(CRGB color, bool density);

    EffectType getEffectType();

private:
    long _lastRgbUpdate;
    void rgbUpdate();
};

//----------------------------------------------------FillGradientEffect
class FillGradientEffect : public LEDEffect
{
public:
    CRGB _Color1;
    CRGB _Color2;
    bool _ShortestPath;

    FillGradientEffect(CRGB *leds, uint16_t numPixels);

    void render();
    void setParameters(CRGB color1, CRGB color2, bool shortestPath);

    EffectType getEffectType();
};

//----------------------------------------------------FillPaletteEffect
class FillPaletteEffect : public LEDEffect
{
public:
    CRGBPalette16 _Palette;
    uint16_t _Position;
    uint8_t _DeltaColor;
    TBlendType _BlendType;

    DirectionType _Direction;
    uint8_t _BPM;
    uint16_t _MinPos;
    uint16_t _MaxPos;

    FillPaletteEffect(CRGB *leds, uint16_t numPixels);

    void render();
    void setSine(uint8_t bpm, uint16_t minPos, uint16_t maxPos);
    void setParameters(uint8_t deltaColor, DirectionType direction, TBlendType blendType);
    void setPalette(uint8_t palette);
    void setPalette(CRGBPalette16 palette);

    EffectType getEffectType();

private:
    void increment();
};

//----------------------------------------------------FadeEffect
class FadeEffect : public LEDEffect
{
public:
    CRGB _Color1;
    CRGB _Color2;
    uint16_t _Position;
    uint16_t _TotalSteps;
    DirectionType _Direction;

    FadeEffect(CRGB *leds, uint16_t numPixels);

    void render();
    void setParameters(CRGB color1, CRGB color2, uint16_t totalSteps);

    EffectType getEffectType();

private:
    void increment();
};

//----------------------------------------------------ColorWipeEffect
class ColorWipeEffect : public LEDEffect
{
public:
    CRGB _Color;
    uint16_t _Position;
    DirectionType _Direction;
    bool _SineDirection;

    uint8_t _BPM;
    uint16_t _MinPos;
    uint16_t _MaxPos;

    bool _Rgb;
    uint16_t _RgbInterval;
    uint8_t _Hue;
    uint8_t _Saturation;

    ColorWipeEffect(CRGB *leds, uint16_t numPixels);

    void render();
    void setSine(uint8_t bpm, uint16_t minPos, uint16_t maxPos);
    void setRgb(bool rgb, uint8_t hue, uint8_t saturation, uint16_t rgbInterval);
    void setParameters(DirectionType direction);

    EffectType getEffectType();

private:
    CRGB _lastColor;
    long _lastRgbUpdate;
    void rgbUpdate();
    void increment();
};

//----------------------------------------------------RandomStickEffect
class RandomStickEffect : public LEDEffect
{
public:
    CRGB _Color;
    uint8_t _SpawnOdd;
    uint8_t _Length[2]; // min, max
    uint8_t _Blend;
    bool _Spread;

    bool _RandomColor;
    bool _Rgb;
    bool _HueRange;
    uint16_t _RgbInterval;
    uint8_t _Hue;
    uint8_t _Hues[2];
    uint8_t _Saturation;

    RandomStickEffect(CRGB *leds, uint16_t numPixels);

    void render();
    void setRgb(bool rgb, uint8_t hue, uint8_t saturation, uint16_t rgbInterval);
    void setColor(CRGB color);
    void setParameters(uint8_t spawnOdd, uint8_t lengthMin, uint8_t lengthMax, uint8_t blend, bool spread, bool randomColor);
    void setHueRange(bool hueRange, CRGB hueMin, CRGB hueMax);

    EffectType getEffectType();

private:
    long _lastRgbUpdate;
    void rgbUpdate();
};

//----------------------------------------------------FlushPaletteEffect
class FlushPaletteEffect : public LEDEffect
{
public:
    CRGBPalette16 _Palette;
    uint8_t *_Position;

    FlushPaletteEffect(CRGB *leds, uint16_t numPixels);
    ~FlushPaletteEffect();

    void render();
    void setPalette(uint8_t palette);
    void setPalette(CRGBPalette16 palette);

    EffectType getEffectType();
};

//----------------------------------------------------TwinklePaletteToBlackEffect
class TwinklePaletteToBlackEffect : public LEDEffect
{
public:
    CRGBPalette16 _Palette;
    uint8_t _Blend;

    TwinklePaletteToBlackEffect(CRGB *leds, uint16_t numPixels);

    void render();
    void setPalette(uint8_t palette);
    void setPalette(CRGBPalette16 palette);
    void setBlend(uint8_t blend);

    EffectType getEffectType();
};

//----------------------------------------------------SparkleEffect
class SparkleEffect : public LEDEffect
{
public:
    CRGB _Color;
    CRGB _BackgroundColor;
    uint8_t _Blend;
    uint8_t _SpawnOdd;

    SparkleEffect(CRGB *leds, uint16_t numPixels);
    void render();
    void setParameters(CRGB color, CRGB backgroundColor, uint8_t blend, uint8_t spawnOdd = 2);

    EffectType getEffectType();

private:
    CRGB fadeFromColorToColor(CRGB &color1, const CRGB &color2, uint8_t amount);
    void blend(uint8_t &current, uint8_t target, uint8_t amount);
};

//----------------------------------------------------ConfettiEffect
class ConfettiEffect : public LEDEffect
{
public:
    uint16_t _RgbInterval;
    uint8_t _Hue;
    uint8_t _Blend;
    uint8_t _Variance;

    ConfettiEffect(CRGB *leds, uint16_t numPixels);

    void render();
    void setRgb(uint8_t hue, uint16_t rgbInterval);
    void setParameters(uint8_t blend, uint8_t variance);

    EffectType getEffectType();

private:
    long _lastRgbUpdate;
    uint8_t _h;
    void rgbUpdate();
};

//----------------------------------------------------RandomTailEffect
class RandomTailEffect : public LEDEffect
{
public:
    uint8_t _BPM;
    uint8_t _Blend;
    CRGB _Color;

    RandomTailEffect(CRGB *leds, uint16_t numPixels);

    void render();

    EffectType getEffectType();
};

//----------------------------------------------------CometEffect
class CometEffect : public LEDEffect
{
public:
    CRGB _Color;
    uint16_t _Position;
    uint8_t _Length;
    uint8_t _Blend;
    uint8_t _BlendOdds;

    DirectionType _Direction;
    uint8_t _BPM;
    uint16_t _MinPos;
    uint16_t _MaxPos;

    bool _Rgb;
    uint16_t _RgbInterval;
    uint8_t _Hue;
    uint8_t _Saturation;

    CometEffect(CRGB *leds, uint16_t numPixels);

    void render();
    void setRgb(bool rgb, uint8_t hue, uint8_t saturation, uint16_t rgbInterval);
    void setBlend(uint8_t blend, uint8_t odd);
    void setSine(uint8_t bpm, uint16_t minPos, uint16_t maxPos);
    void setColor(CRGB color);
    void setParameters(uint8_t length, DirectionType direction = SINE);

    EffectType getEffectType();

private:
    long _lastRgbUpdate;
    void rgbUpdate();
    void increment();
};

//----------------------------------------------------RainbowEffect
class RainbowEffect : public LEDEffect
{
public:
    DirectionType _Direction;
    uint16_t _Position;
    uint16_t _NbColor;
    uint8_t _Saturation;

    uint8_t _BPM;
    uint16_t _MinPos;
    uint16_t _MaxPos;

    RainbowEffect(CRGB *leds, uint16_t numPixels);

    void render();
    void setSine(uint8_t bpm, uint16_t minPos, uint16_t maxPos);
    void setParameters(uint16_t nbColor = 300, uint8_t saturation = 255, DirectionType direction = FORWARD);

    EffectType getEffectType();

private:
    void increment();
};

//----------------------------------------------------FireEffect
class FireEffect : public LEDEffect
{
public:
    uint8_t *_Heat;
    CRGBPalette16 _Palette;
    uint16_t _Cooling;
    uint16_t _Sparking;
    bool _Direction;

    bool _Rgb;
    uint16_t _RgbInterval;
    uint8_t _Hue;

    FireEffect(CRGB *leds, uint16_t numPixels);
    ~FireEffect();

    void render();
    void setRgb(bool rgb, uint16_t rgbInterval);
    void setPalette(uint8_t palette, uint8_t hue = 0);
    void setParameters(uint16_t cooling = 60, uint16_t sparking = 36, bool direction = FORWARD);

    EffectType getEffectType();

private:
    long _lastRgbUpdate;
    void updatePalette();
    void rgbUpdate();
};

//----------------------------------------------------PaletteRandomEffect
class PaletteRandomEffect : public LEDEffect
{
public:
    CRGBPalette16 _Palette, _Target;
    uint8_t _ColorVariance;
    uint8_t _DeltaIndex;
    uint8_t _Blend;
    uint8_t _FadeLimits[2]; // min, max
    TBlendType _BlendType;
    uint8_t _PaletteTime;
    uint8_t _Hues[2]; // min, max

    PaletteRandomEffect(CRGB *leds, uint16_t numPixels);

    void render();
    void setParameters(uint8_t _PaletteTime, uint8_t deltaIndex, uint8_t colorVariance, uint8_t blend, TBlendType blendType,
                       uint8_t hueMin = 0, uint8_t hueMax = 255, uint8_t fadeMin = 10, uint8_t fadeMax = 20);

    EffectType getEffectType();

private:
    long _lastPaletteUpdate;
    void updatePalette();
};