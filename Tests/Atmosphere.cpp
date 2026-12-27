#include "SeekerAtmosphere.h"

namespace
{
constexpr bool cycle()
{
    using SLWeather::AtPhase;
    for (int i=0; i<=840; ++i)
    {
        const auto s = AtPhase(i * .5f);
        if (!(s.Soil >= 0 && s.Soil <= 1 && s.Roof >= 0 && s.Roof <= 1 &&
              s.Stone >= 0 && s.Stone <= 1 && s.SunLux >= 4000 && s.SunLux <= 28000 &&
              s.SkyScale >= .78f && s.SkyScale <= 1)) return false;
    }
    return AtPhase(0).Soil == 0 && AtPhase(0).SunLux == AtPhase(420).SunLux &&
        AtPhase(420).Soil == 0 && AtPhase(420).Roof == 0 && AtPhase(420).Stone == 0 &&
        AtPhase(90).SunLux < AtPhase(0).SunLux && AtPhase(90).Soil == 0 &&
        AtPhase(160).Roof > .8f && AtPhase(160).Soil > .9f &&
        AtPhase(320).Soil > AtPhase(320).Roof && AtPhase(320).Stone > 0;
}
static_assert(cycle());
}
int main() { return cycle() ? 0 : 1; }
