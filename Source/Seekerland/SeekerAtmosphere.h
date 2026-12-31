#pragma once
#include <algorithm>

namespace SLWeather
{
// A repeatable seven-minute lighting and surface study.
// Surface moisture lags the shower and remains after direct light returns.
struct FSurveySample
{
    float Soil, Roof, Stone, SunLux, SkyScale;
    float CloudCover, HazeDensity;
};

inline constexpr FSurveySample AtPhase(float Seconds)
{
    const auto Ramp = [Seconds](float Start, float End)
    {
        const float X = std::clamp((Seconds - Start) / (End - Start), 0.f, 1.f);
        return X * X * (3.f - 2.f * X);
    };
    const float Cloud = Ramp(35, 95) * (1.f - Ramp(210, 325));
    const float Shower = Ramp(95, 135) * (1.f - Ramp(165, 210));
    return {
        .98f * Ramp(99, 156) * (1.f - Ramp(214, 407)),
        .84f * Ramp(96, 134) * (1.f - Ramp(185, 298)),
        .64f * Ramp(105, 163) * (1.f - Ramp(220, 362)),
        28000.f - 15400.f * Cloud - 6100.f * Shower,
        1.f - .07f * Cloud - .10f * Shower,
        Cloud,
        .0030f + .0018f * Cloud + .0032f * Shower
    };
}
}
