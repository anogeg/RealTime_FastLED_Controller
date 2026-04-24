#include "LEDEffect.h"

//----------------------------------------------------LEDEffect
LEDEffect::LEDEffect(CRGB *leds, uint16_t numPixels)
{
    _Leds = leds;
    _NumPixels = numPixels;
    _Brightness = 255;
    _Interval = 50;
    removeGlint();
}
LEDEffect::~LEDEffect() {}
void LEDEffect::setInterval(uint16_t interval)
{
    _Interval = interval;
}
void LEDEffect::setBrightness(uint8_t brightness)
{
    _Brightness = brightness;
}
uint16_t LEDEffect::getInterval()
{
    return _Interval;
}
uint8_t LEDEffect::getBrightness()
{
    return _Brightness;
}
void LEDEffect::addGlint(uint8_t chance, uint8_t interval)
{
    _Glint = true;
    _GlintChance = chance > 100 ? 100 : chance;
    _GlintInterval = interval;
}
void LEDEffect::removeGlint()
{
    _Glint = false;
}
void LEDEffect::renderGlint()
{
    if (_Glint)
    {
        _Leds[_GlintPixNum] = _GlintPixColor;
        if (map(random8(), 0, 255, 0, 100) < _GlintChance)
        {
            _GlintPixNum = random16(_NumPixels);
            _GlintPixColor = _Leds[_GlintPixNum];
            _Leds[_GlintPixNum] = CRGB::White;
        }
        FastLED.show(_Brightness);
    }
}
uint8_t LEDEffect::getGlintInterval()
{
    return _GlintInterval;
}
void LEDEffect::rgbToHsv(CRGB color, uint8_t &hue, uint8_t &saturation, uint8_t &value)
{
    auto rd = static_cast<double>(color.red) / 255;
    auto gd = static_cast<double>(color.green) / 255;
    auto bd = static_cast<double>(color.blue) / 255;
    auto maximum = max(rd, max(gd, bd)), minimum = min(rd, min(gd, bd));

    double h, s, v;
    v = maximum;

    auto d = maximum - minimum;
    s = maximum == 0 ? 0 : d / maximum;

    h = 0;
    if (maximum != minimum)
    {
        if (maximum == rd)
        {
            h = (gd - bd) / d + (gd < bd ? 6 : 0);
        }
        else if (maximum == gd)
        {
            h = (bd - rd) / d + 2;
        }
        else if (maximum == bd)
        {
            h = (rd - gd) / d + 4;
        }
        h /= 6;
    }

    hue = static_cast<uint8_t>(h * 255);
    saturation = static_cast<uint8_t>(s * 255);
    value = static_cast<uint8_t>(v * 255);
}
// void LEDEffect::setRgb(bool rgb, uint8_t hue, uint8_t saturation, uint16_t rgbInterval)
// {
// }
// void LEDEffect::setRgb(bool rgb, uint8_t hue, uint16_t rgbInterval)
// {
// }
// void LEDEffect::setRgb(bool rgb, uint16_t rgbInterval)
// {
// }
// void LEDEffect::setSine(uint8_t bpm, uint16_t minPos, uint16_t maxPos)
// {
// }
// void LEDEffect::setBlend(uint8_t blend, uint8_t min, uint8_t max)
// {
// }
// void LEDEffect::setColor(CRGB color)
// {
// }

//----------------------------------------------------FillSolidEffect
FillSolidEffect::FillSolidEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _Color = CRGB::Red;
    _Density = 0;
    _Rgb = false;
    _RgbInterval = 0;
    _Hue = 0;
    _Saturation = 0;
}
void FillSolidEffect::render()
{
    if (_Density)
        fill_solid(_Leds, _NumPixels, _Color);
    else
        for (uint16_t i = 0; i < _NumPixels; i += 2)
            _Leds[i] = _Color;

    FastLED.show(_Brightness);
    if (_Rgb)
        rgbUpdate();
}
void FillSolidEffect::setRgb(bool rgb, uint8_t saturation, uint16_t rgbInterval)
{
    _Rgb = rgb;
    _RgbInterval = rgbInterval;
    _Saturation = saturation;
}
void FillSolidEffect::setParameters(CRGB color, bool density)
{
    _Color = color;
    _Density = density;
}
EffectType FillSolidEffect::getEffectType()
{
    return FILLSOLID;
}

void FillSolidEffect::rgbUpdate()
{
    if (millis() - _lastRgbUpdate > _RgbInterval * 8)
    {
        _Hue++;
        _Color = CHSV(_Hue, _Saturation, 255);
        _lastRgbUpdate = millis();
    }
}

//----------------------------------------------------FillGradientEffect
FillGradientEffect::FillGradientEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _Color1 = CRGB::Red;
    _Color2 = CRGB::Blue;
    _ShortestPath = SHORTEST_HUES;
}
void FillGradientEffect::render()
{
    uint8_t h1, s1, v1;
    uint8_t h2, s2, v2;

    rgbToHsv(_Color1, h1, s1, v1);
    rgbToHsv(_Color2, h2, s2, v2);

    fill_gradient(_Leds, _NumPixels, CHSV(h1, s1, v1), CHSV(h2, s2, v2), _ShortestPath ? SHORTEST_HUES : LONGEST_HUES);
    FastLED.show(_Brightness);
}
EffectType FillGradientEffect::getEffectType()
{
    return FILLGRADIENT;
}
void FillGradientEffect::setParameters(CRGB color1, CRGB color2, bool shortestPath)
{
    _Color1 = color1;
    _Color2 = color2;
    _ShortestPath = shortestPath;
}

//----------------------------------------------------FillPaletteEffect
FillPaletteEffect::FillPaletteEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _Palette = RainbowColors_p;
    _Direction = FORWARD;
    _BlendType = LINEARBLEND;
    _DeltaColor = 1;
    _Position = 0;

    _BPM = 0;
    _MinPos = 0;
    _MaxPos = 0;
}
void FillPaletteEffect::render()
{
    fill_palette(_Leds + 15, 255, _Position, _DeltaColor, _Palette, 255, _BlendType);
    FastLED.show(_Brightness);
    increment();
}
void FillPaletteEffect::setSine(uint8_t bpm, uint16_t minPos, uint16_t maxPos)
{
    _BPM = bpm;

    if (minPos <= maxPos)
    {
        _MinPos = minPos;
        _MaxPos = maxPos >= _NumPixels ? _NumPixels - 1 : maxPos;
    }
    else
    {
        _MinPos = maxPos;
        _MaxPos = minPos >= _NumPixels ? _NumPixels - 1 : minPos;
    }
}
void FillPaletteEffect::setParameters(uint8_t deltaColor, DirectionType direction, TBlendType blendType)
{
    _DeltaColor = deltaColor;
    _Direction = direction;
    _BlendType = blendType;
}
void FillPaletteEffect::setPalette(uint8_t palette)
{
    switch (palette)
    {
    case 1:
        _Palette = PartyColors_p;
        break;
    case 2:
        _Palette = HeatColors_p;
        break;
    case 3:
        _Palette = RainbowColors_p;
        break;
    case 4:
        _Palette = RainbowStripeColors_p;
        break;
    case 5:
        _Palette = CloudColors_p;
        break;
    case 6:
        _Palette = OceanColors_p;
        break;
    case 7:
        _Palette = ColdWater_gp;
        break;
    case 8:
        _Palette = WarmWater_gp;
        break;
    case 9:
        _Palette = ForestColors_p;
        break;
    }
}
void FillPaletteEffect::setPalette(CRGBPalette16 palette)
{
    _Palette = palette;
}
EffectType FillPaletteEffect::getEffectType()
{
    return FILLPALETTE;
}

void FillPaletteEffect::increment()
{
    switch (_Direction)
    {
    case FORWARD:
        _Position = (_Position + 1) % 256;
        break;
    case REVERSE:
        _Position = (_Position + 255) % 256;
        break;
    case SINE:
        _Position = beatsin8(_BPM, _MinPos, _MaxPos);
        break;
    }
}

//----------------------------------------------------FadeEffect
FadeEffect::FadeEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _Color1 = CRGB::Red;
    _Color2 = CRGB::Gold;
    _TotalSteps = 255;
    _Position = 0;
    _Direction = FORWARD;
}
void FadeEffect::render()
{
    uint8_t red = ((_Color1.red * (_TotalSteps - _Position)) + (_Color2.red * _Position)) / _TotalSteps;
    uint8_t green = ((_Color1.green * (_TotalSteps - _Position)) + _Color2.green * _Position) / _TotalSteps;
    uint8_t blue = ((_Color1.blue * (_TotalSteps - _Position)) + (_Color2.blue * _Position)) / _TotalSteps;

    fill_solid(_Leds, _NumPixels, CRGB(red, green, blue));
    FastLED.show(_Brightness);
    increment();
}
void FadeEffect::setParameters(CRGB color1, CRGB color2, uint16_t totalSteps)
{
    _Color1 = color1;
    _Color2 = color2;
    _TotalSteps = totalSteps;
}
EffectType FadeEffect::getEffectType()
{
    return FADE;
}

void FadeEffect::increment()
{
    if (_Position == 0)
        _Direction = FORWARD;
    else if (_Position == _TotalSteps)
        _Direction = REVERSE;

    _Position += _Direction == FORWARD ? 1 : -1;
}

//----------------------------------------------------ColorWipeEffect
ColorWipeEffect::ColorWipeEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _Position = 0;
    _Direction = SINE;
    _BPM = 0;
    _MinPos = 0;
    _MaxPos = _NumPixels - 1;
    _Rgb = false;
    _RgbInterval = 0;
    _Hue = 0;
    _Saturation = 0;
    _lastRgbUpdate = 0;
}
void ColorWipeEffect::render()
{
    if (_Direction == SINE)
    {
        if (_SineDirection)
            fill_solid(_Leds + _MinPos, _Position - _MinPos, _Color);
        else
            fill_solid(_Leds + _Position, _MaxPos - _Position, _Color);
    }
    else
        _Leds[_Position] = _Color;
    FastLED.show(_Brightness);
    increment();
    if (_Rgb)
        rgbUpdate();
}
void ColorWipeEffect::setSine(uint8_t bpm, uint16_t minPos, uint16_t maxPos)
{
    _BPM = bpm;

    if (minPos <= maxPos)
    {
        _MinPos = minPos;
        _MaxPos = maxPos >= _NumPixels ? _NumPixels - 1 : maxPos;
    }
    else
    {
        _MinPos = maxPos;
        _MaxPos = minPos >= _NumPixels ? _NumPixels - 1 : minPos;
    }
}
void ColorWipeEffect::setRgb(bool rgb, uint8_t hue, uint8_t saturation, uint16_t rgbInterval)
{
    _Rgb = rgb;
    _Hue = hue;
    _Saturation = saturation;
    _RgbInterval = rgbInterval;
}
void ColorWipeEffect::setParameters(DirectionType direction)
{
    _Direction = direction;
}
EffectType ColorWipeEffect::getEffectType()
{
    return COLORWIPE;
}

void ColorWipeEffect::increment()
{
    switch (_Direction)
    {
    case FORWARD:
        _Position = (_Position + 1) > _MaxPos ? _MinPos : _Position + 1;
        break;
    case REVERSE:
        _Position = (_Position - 1) < _MinPos ? _MaxPos : _Position - 1;
        break;
    case SINE:
        _Position = beatsin8(_BPM, _MinPos, _MaxPos);
        if (_Position == _MinPos)
            _SineDirection = true;
        else if (_Position == _MaxPos)
            _SineDirection = false;
        break;
    }

    if (!_Rgb)
    {
        if (_lastColor == _Color && (_Position == _MinPos || _Position == _MaxPos))
        {
            _Color = CHSV(random8(), 255, 255);
        }
        else if (_Position > _MinPos && _Position < _MaxPos)
        {
            _lastColor = _Color;
        }
    }
}
void ColorWipeEffect::rgbUpdate()
{
    if (millis() - _lastRgbUpdate > _RgbInterval)
    {
        _Hue++;
        _Color = CHSV(_Hue, _Saturation, 255);
        _lastRgbUpdate = millis();
    }
}

//----------------------------------------------------RandomStickEffect
RandomStickEffect::RandomStickEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _SpawnOdd = 3;
    _Length[0] = 2;
    _Length[1] = 10;
    _Blend = 20;
    _Color = CRGB::Red;
    _RandomColor = false;
    _Spread = false;
    _Rgb = false;
    _HueRange = false;
    _RgbInterval = 0;
    _Hue = 0;
    _Saturation = 0;
    _lastRgbUpdate = 0;
}
void RandomStickEffect::render()
{
    if (_Spread)
        blur1d(_Leds, _NumPixels, _Blend);
    else
        fadeToBlackBy(_Leds, _NumPixels, _Blend);

    if (random8(1, 100) <= _SpawnOdd)
    {
        if (_RandomColor)
        {
            if (_HueRange)
                fill_solid(_Leds + random16(_NumPixels), random16(_Length[0], _Length[1]), CHSV(random8(_Hues[0], _Hues[1]), _Saturation, 255));
            else
                fill_solid(_Leds + random16(_NumPixels), random16(_Length[0], _Length[1]), CHSV(random8(), _Saturation, 255));
        }
        else if (_Rgb)
            fill_solid(_Leds + random16(_NumPixels), random16(_Length[0], _Length[1]), CHSV(_Hue, _Saturation, 255));
        else fill_solid(_Leds + random16(_NumPixels), random16(_Length[0], _Length[1]), _Color);
    }

    FastLED.show(_Brightness);
    if (_Rgb)
        rgbUpdate();
}
void RandomStickEffect::setRgb(bool rgb, uint8_t hue, uint8_t saturation, uint16_t rgbInterval)
{
    _Rgb = rgb;
    _Hue = hue;
    _Saturation = saturation;
    _RgbInterval = rgbInterval;
}
void RandomStickEffect::setColor(CRGB color)
{
    _Color = color;
}
void RandomStickEffect::setParameters(uint8_t spawnOdd, uint8_t lengthMin, uint8_t lengthMax, uint8_t blend, bool spread, bool randomColor)
{
    _SpawnOdd = spawnOdd;
    _Length[0] = lengthMin;
    _Length[1] = lengthMax;
    _Blend = blend;
    _Spread = spread;
    _RandomColor = randomColor;
}
void RandomStickEffect::setHueRange(bool hueRange, CRGB hueMin, CRGB hueMax)
{
    uint8_t lhue, lsat, lval, mhue, msat, mval;
    rgbToHsv(hueMin, lhue, lsat, lval);
    rgbToHsv(hueMax, mhue, msat, mval);
    _HueRange = hueRange;
    _Hues[0] = min(lhue, mhue);
    _Hues[1] = max(lhue, mhue);
}
EffectType RandomStickEffect::getEffectType()
{
    return RANDOMSTICK;
}

void RandomStickEffect::rgbUpdate()
{
    if (millis() - _lastRgbUpdate > _RgbInterval)
    {
        _Hue++;
        _lastRgbUpdate = millis();
    }
}

//----------------------------------------------------FlushPaletteEffect
FlushPaletteEffect::FlushPaletteEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    setPalette(1);
    _Position = new uint8_t[_NumPixels];
    for (uint16_t i = 0; i < _NumPixels; i++)
        _Position[i] = random8();
}
FlushPaletteEffect::~FlushPaletteEffect()
{
    delete[] _Position;
}
void FlushPaletteEffect::render()
{
    for (uint16_t i = 0; i < _NumPixels; i++)
    {
        _Leds[i] = ColorFromPalette(_Palette, _Position[i], 255, LINEARBLEND);
        _Position[i]++;
    }

    FastLED.show(_Brightness);
}
void FlushPaletteEffect::setPalette(uint8_t palette)
{
    switch (palette)
    {
    case 1:
        _Palette = PartyColors_p;
        break;
    case 2:
        _Palette = HeatColors_p;
        break;
    case 3:
        _Palette = RainbowColors_p;
        break;
    case 4:
        _Palette = RainbowStripeColors_p;
        break;
    case 5:
        _Palette = CloudColors_p;
        break;
    case 6:
        _Palette = OceanColors_p;
        break;
    case 7:
        _Palette = ColdWater_gp;
        break;
    case 8:
        _Palette = WarmWater_gp;
        break;
    case 9:
        _Palette = ForestColors_p;
        break;
    }
}
void FlushPaletteEffect::setPalette(CRGBPalette16 palette)
{
    _Palette = palette;
}
EffectType FlushPaletteEffect::getEffectType()
{
    return FLUSHPALETTE;
}

//----------------------------------------------------TwinklePaletteToBlackEffect
TwinklePaletteToBlackEffect::TwinklePaletteToBlackEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    setPalette(1);
    _Blend = 20;
}
void TwinklePaletteToBlackEffect::render()
{
    fadeToBlackBy(_Leds, _NumPixels, _Blend);
    _Leds[random16(0, _NumPixels)] = ColorFromPalette(_Palette, random8());
    FastLED.show(_Brightness);
}
void TwinklePaletteToBlackEffect::setPalette(uint8_t palette)
{
    switch (palette)
    {
    case 1:
        _Palette = PartyColors_p;
        break;
    case 2:
        _Palette = HeatColors_p;
        break;
    case 3:
        _Palette = RainbowColors_p;
        break;
    case 4:
        _Palette = RainbowStripeColors_p;
        break;
    case 5:
        _Palette = CloudColors_p;
        break;
    case 6:
        _Palette = OceanColors_p;
        break;
    case 7:
        _Palette = ColdWater_gp;
        break;
    case 8:
        _Palette = WarmWater_gp;
        break;
    default:
        _Palette = ForestColors_p;
        break;
    }
}
void TwinklePaletteToBlackEffect::setPalette(CRGBPalette16 palette)
{
    _Palette = palette;
}
void TwinklePaletteToBlackEffect::setBlend(uint8_t blend)
{
    _Blend = blend;
}
EffectType TwinklePaletteToBlackEffect::getEffectType()
{
    return TWINKLEPALLETTETOBLACK;
}

//----------------------------------------------------SparkleEffect
SparkleEffect::SparkleEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _Color = CRGB::Purple;
    _BackgroundColor = CRGB::Black;
    _Blend = 20;
    _SpawnOdd = 5;
}
void SparkleEffect::render()
{
    for (uint16_t i = 0; i < _NumPixels; i++)
        _Leds[i] = fadeFromColorToColor(_Leds[i], _BackgroundColor, _Blend);

    if (random8(1, _SpawnOdd) == 1)
        _Leds[random16(0, _NumPixels)] = _Color;

    FastLED.show(_Brightness);
}
void SparkleEffect::setParameters(CRGB color, CRGB backgroundColor, uint8_t blend, uint8_t spawnOdd)
{
    _Color = color;
    _BackgroundColor = backgroundColor;
    _Blend = blend;
    _SpawnOdd = spawnOdd;
}
CRGB SparkleEffect::fadeFromColorToColor(CRGB &color1, const CRGB &color2, uint8_t amount)
{
    blend(color1.red, color2.red, amount);
    blend(color1.green, color2.green, amount);
    blend(color1.blue, color2.blue, amount);

    return color1;
}
void SparkleEffect::blend(uint8_t &current, uint8_t target, uint8_t amount)
{
    if (current == target)
        return;
    if (current > target)
    {
        uint8_t delta = current - target;
        delta = scale8_video(delta, amount);
        current -= delta;
    }
    else
    {
        uint8_t delta = target - current;
        delta = scale8_video(delta, amount);
        current += delta;
    }
}
EffectType SparkleEffect::getEffectType()
{
    return SPARKLE;
}

//----------------------------------------------------ConfettiEffect
ConfettiEffect::ConfettiEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _Blend = 50;
    _Variance = 50;
}
void ConfettiEffect::render()
{
    fadeToBlackBy(_Leds, _NumPixels, _Blend);
    _Leds[random16(_NumPixels)] += CHSV(_h + random8(_Variance), 255, 255);
    FastLED.show(_Brightness);
    rgbUpdate();
}
void ConfettiEffect::setRgb(uint8_t hue, uint16_t rgbInterval)
{
    _RgbInterval = rgbInterval;
    _Hue = hue;
}
void ConfettiEffect::setParameters(uint8_t blend, uint8_t variance)
{
    _Blend = blend;
    _Variance = variance;
}
EffectType ConfettiEffect::getEffectType()
{
    return CONFETTI;
}

void ConfettiEffect::rgbUpdate()
{
    if (millis() - _lastRgbUpdate > _RgbInterval)
    {
        _lastRgbUpdate = millis();
        _h += _Hue;
    }
}

//----------------------------------------------------RandomTailEffect
RandomTailEffect::RandomTailEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    pinMode(RANDOM_SEED_PIN, INPUT);
    _BPM = 10;
    _Blend = 20;
    _Color = CRGB::Red;
}
void RandomTailEffect::render()
{
    uint16_t beat = beatsin16(_BPM, 0, _NumPixels);
    if (beat == _NumPixels || beat == 0)
    {
        randomSeed(analogRead(RANDOM_SEED_PIN));
        _Color = CHSV(random8(), random8(192, 255), 255);
        _BPM = random8(3, 15);

        if (random8(5) == 1)
            _Blend = 0;
        else
            _Blend = random8(16);
    }

    fadeToBlackBy(_Leds, _NumPixels, _Blend);
    _Leds[beat] = _Color;

    FastLED.show(_Brightness);
}
EffectType RandomTailEffect::getEffectType()
{
    return RANDOMTAIL;
}

//----------------------------------------------------CometEffect
CometEffect::CometEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _Color = CRGB::Cyan;
    _Length = 3;
    _Blend = 40;
    _BlendOdds = 3;
    _Rgb = false;
    _RgbInterval = 0;
    _Hue = 0;
    _Saturation = 0;
    _Position = 0;
    _Direction = SINE;
    _BPM = 10;
    _MinPos = 0;
    _MaxPos = _NumPixels;
}
void CometEffect::render()
{
    for (uint16_t i = 0; i < _NumPixels; i++)
        if (_Leds[i] != CRGB::Black && random8(1, _BlendOdds) == 1)
            _Leds[i].fadeToBlackBy(_Blend);

    for (uint8_t i = 0; i < _Length; i++)
        if (_Position + i < _NumPixels)
            _Leds[_Position + i] = _Color;

    FastLED.show(_Brightness);
    increment();
    if (_Rgb)
        rgbUpdate();
}
void CometEffect::setBlend(uint8_t blend, uint8_t odd)
{
    _Blend = blend;
    _BlendOdds = odd;
}
void CometEffect::setRgb(bool rgb, uint8_t hue, uint8_t saturation, uint16_t rgbInterval)
{
    _Rgb = rgb;
    _RgbInterval = rgbInterval;
    _Hue = hue;
    _Saturation = saturation;
}
void CometEffect::setSine(uint8_t bpm, uint16_t minPos, uint16_t maxPos)
{
    _BPM = bpm;

    if (minPos <= maxPos)
    {
        _MinPos = minPos;
        _MaxPos = maxPos >= _NumPixels - _Length ? _NumPixels - _Length - 1 : maxPos;
    }
    else
    {
        _MinPos = maxPos;
        _MaxPos = minPos >= _NumPixels - _Length ? _NumPixels - _Length - 1 : minPos;
    }
}
void CometEffect::setColor(CRGB color)
{
    _Color = color;
    _Rgb = false;
}
void CometEffect::setParameters(uint8_t length, DirectionType direction)
{
    _Length = length;
    _Direction = direction;
}
EffectType CometEffect::getEffectType()
{
    return COMET;
}

void CometEffect::rgbUpdate()
{
    if (millis() - _lastRgbUpdate > _RgbInterval)
    {
        _lastRgbUpdate = millis();
        _Hue++;
        _Color = CHSV(_Hue, _Saturation, 255);
    }
}
void CometEffect::increment()
{
    switch (_Direction)
    {
    case SINE:
        _Position = beatsin16(_BPM, _MinPos, _MaxPos);
        break;
    case FORWARD:
        _Position = (_Position + 1) % _NumPixels - _Length;
        break;
    case REVERSE:
        _Position = (_Position + _NumPixels - _Length - 1) % _NumPixels - _Length;
        break;
    }
}

//----------------------------------------------------RainbowEffect
RainbowEffect::RainbowEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _NbColor = 300;
    _Saturation = 255;
    _Position = 0;
    _Direction = FORWARD;
    _BPM = 10;
    _MinPos = 0;
    _MaxPos = _NumPixels;
}
void RainbowEffect::render()
{
    for (uint16_t i = 0; i < _NumPixels; i++)
    {
        if (_Direction == FORWARD)
            _Leds[i] = CHSV((i * 256.0 / static_cast<double>(_NbColor)) + _Position, _Saturation, 255);
        else
            _Leds[i] = CHSV(255 - (i * 256.0 / static_cast<double>(_NbColor)) + _Position, _Saturation, 255);
    }
    FastLED.show(_Brightness);
    increment();
}
void RainbowEffect::setSine(uint8_t bpm, uint16_t minPos, uint16_t maxPos)
{
    _BPM = bpm;

    if (minPos <= maxPos)
    {
        _MinPos = minPos;
        _MaxPos = maxPos >= _NumPixels ? _NumPixels - 1 : maxPos;
    }
    else
    {
        _MinPos = maxPos;
        _MaxPos = minPos >= _NumPixels ? _NumPixels - 1 : minPos;
    }
}
void RainbowEffect::setParameters(uint16_t nbColor, uint8_t saturation, DirectionType direction)
{
    _NbColor = nbColor;
    _Saturation = saturation;
    _Direction = direction;
}
EffectType RainbowEffect::getEffectType()
{
    return RAINBOW;
}

void RainbowEffect::increment()
{
    switch (_Direction)
    {
    case SINE:
        _Position = beatsin16(_BPM, _MinPos, _MaxPos);
        break;
    case FORWARD:
        _Position = (_Position + 1) % _NumPixels;
        break;
    case REVERSE:
        _Position = (_Position + _NumPixels - 1) % _NumPixels;
        break;
    }
}

//----------------------------------------------------FireEffect
FireEffect::FireEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _Heat = new uint8_t[_NumPixels];
    _Cooling = 60;
    _Sparking = 36;
    _Direction = FORWARD;
    _Rgb = false;
    _RgbInterval = 0;
    _Hue = 0;
    _lastRgbUpdate = millis();

    setPalette(2);
}
FireEffect::~FireEffect()
{
    delete[] _Heat;
}
void FireEffect::render()
{
    for (uint16_t i = 0; i < _NumPixels; i++)
        _Heat[i] = qsub8(_Heat[i], random8(0, ((_Cooling * 10) / _NumPixels) + 2));

    for (uint16_t k = _NumPixels - 1; k >= 2; k--)
        _Heat[k] = (_Heat[k - 1] + _Heat[k - 2] + _Heat[k - 2]) / 3;

    if (random8() < _Sparking)
    {
        uint8_t y = random8(7);
        _Heat[y] = qadd8(_Heat[y], random8(160, 255));
    }

    for (uint16_t j = 0; j < _NumPixels; j++)
    {
        uint8_t colorindex = scale8(_Heat[j], 240);
        CRGB color = ColorFromPalette(_Palette, colorindex);
        uint16_t pixelnumber;
        if (_Direction == FORWARD)
            pixelnumber = j;
        else
            pixelnumber = _NumPixels - j - 1;

        _Leds[pixelnumber] = color;
    }

    random16_add_entropy(analogRead(RANDOM_SEED_PIN));

    FastLED.show(_Brightness);
    if (_Rgb)
        rgbUpdate();
}
void FireEffect::setRgb(bool rgb, uint16_t rgbInterval)
{
    _Rgb = rgb;
    _RgbInterval = rgbInterval;
}
void FireEffect::setPalette(uint8_t palette, uint8_t hue)
{
    switch (palette)
    {
    case 1:
        _Palette = PartyColors_p;
        break;
    case 2:
        _Palette = HeatColors_p;
        break;
    case 3:
        _Palette = RainbowColors_p;
        break;
    case 4:
        _Palette = RainbowStripeColors_p;
        break;
    case 5:
        _Palette = CloudColors_p;
        break;
    case 6:
        _Palette = OceanColors_p;
        break;
    case 7:
        _Palette = ColdWater_gp;
        break;
    case 8:
        _Palette = WarmWater_gp;
        break;
    case 9:
        _Palette = ForestColors_p;
        break;
    case 210:
        _Palette = GreenFire_gp;
        break;
    case 211:
        _Palette = BlueFire_gp;
        break;
    case 212:
        _Palette = PinkFire_gp;
        break;
    case 213:
        _Palette = YellowFire_gp;
        break;
    case 254:
        _Palette = CRGBPalette16(CRGB::Black, CHSV(hue, 255, 192), CHSV(hue, 170, 255), CHSV(hue, 80, 255));
        break;
    default:
        _Palette = HeatColors_p;
        break;
    }
}
void FireEffect::setParameters(uint16_t cooling, uint16_t sparking, bool direction)
{
    _Cooling = cooling;
    _Sparking = sparking;
    _Direction = direction ? FORWARD : REVERSE;
}
EffectType FireEffect::getEffectType()
{
    return FIRE;
}

void FireEffect::updatePalette()
{
    _Palette = CRGBPalette16(CRGB::Black, CHSV(_Hue, 255, 192), CHSV(_Hue, 170, 255), CHSV(_Hue, 80, 255));
}
void FireEffect::rgbUpdate()
{
    if (millis() - _lastRgbUpdate > _RgbInterval)
    {
        _lastRgbUpdate = millis();
        _Hue++;
        updatePalette();
    }
}

//----------------------------------------------------PaletteRandomEffect
PaletteRandomEffect::PaletteRandomEffect(CRGB *leds, uint16_t numPixels)
    : LEDEffect(leds, numPixels)
{
    _PaletteTime = _PaletteTime;
    _lastPaletteUpdate = 0;
    _DeltaIndex = 3;
    _ColorVariance = 32;
    _Blend = 20;
    _BlendType = LINEARBLEND;
    _Hues[0] = 127;
    _Hues[1] = 255;
    _FadeLimits[0] = 10;
    _FadeLimits[1] = 20;

    _Palette = PartyColors_p;
    updatePalette();
}
void PaletteRandomEffect::render()
{
    nblendPaletteTowardPalette(_Palette, _Target, _Blend);

    random16_set_seed(535);
    for (uint16_t i = 0; i < _NumPixels; i++)
    {
        uint8_t blend = sin8(millis() / random8(_FadeLimits[0], _FadeLimits[1]));
        _Leds[i] = ColorFromPalette(_Palette, i * _DeltaIndex, blend, _BlendType);
    }
    random16_set_seed(analogRead(RANDOM_SEED_PIN));

    FastLED.show(_Brightness);
    updatePalette();
}
void PaletteRandomEffect::setParameters(uint8_t _PaletteTime, uint8_t deltaIndex, uint8_t colorVariance, uint8_t blend, TBlendType blendType,
                                        uint8_t hueMin, uint8_t hueMax, uint8_t fadeMin, uint8_t fadeMax)
{
    _PaletteTime = _PaletteTime;
    _DeltaIndex = deltaIndex;
    _ColorVariance = colorVariance;
    _Blend = blend;
    _BlendType = blendType;
    _Hues[0] = hueMin;
    _Hues[1] = hueMax;
    _FadeLimits[0] = fadeMin;
    _FadeLimits[1] = fadeMax;
}
EffectType PaletteRandomEffect::getEffectType()
{
    return PALETTERANDOM;
}

void PaletteRandomEffect::updatePalette()
{
    if (millis() - _lastPaletteUpdate > _PaletteTime * 1000)
    {
        _lastPaletteUpdate = millis();
        uint8_t baseC = random8(_Hues[0], _Hues[1]);
        _Target = CRGBPalette16(CHSV(baseC + random8(0, _ColorVariance), 255, random8(128, 255)),
                                CHSV(baseC + random8(0, _ColorVariance), 255, random8(128, 255)),
                                CHSV(baseC + random8(0, _ColorVariance), 192, random8(128, 255)),
                                CHSV(baseC + random8(0, _ColorVariance), 255, random8(128, 255)));
    }
}