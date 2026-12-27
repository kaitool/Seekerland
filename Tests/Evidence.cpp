#include "SeekerEvidence.h"

namespace
{
using namespace seeker;

constexpr bool observation()
{
    Evidence f;
    f.begin(10, 9);
    if (f.observe(10, 1, Observer::Civilian, 8, .49, true, 1, 1) ||
        f.observe(10, 1, Observer::Civilian, 32, 1, true, 1, 1) ||
        f.observe(10, 1, Observer::Camera, 3, .70, true, 1, 1) ||
        f.observe(10, 1, Observer::Camera, 48, 1, true, 1, 1) ||
        f.observe(10, 1, Observer::Police, 5, 1, false, 1, 1) ||
        f.observe(10, 1, Observer::Police, 19, 1, true, .1, 1) ||
        f.observe(10, 1, Observer::Police, 2, 1, true, 1, .39) ||
        f.observe(10, 1, Observer::Police, 2, 1, true, 0, 1)) return false;
    if (f.stage(10) != Stage::None || !f.observe(10, 1, Observer::Civilian, 2, 1, true, 1, 1))
        return false;
    if (f.observe(10, 1, Observer::Civilian, 2, 1, true, 1, 1) ||
        f.observe(10, 2, Observer::Camera, 2, 1, true, 1, .2) ||
        f.observe(12, 3, Observer::Police, 1, 1, true, 1, 1)) return false;
    return f.stage(70) == Stage::Described && f.stage(100) == Stage::Expired;
}

constexpr bool reports()
{
    Evidence f;
    f.begin(0, 9);
    f.observe(0, 1, Observer::Civilian, 4, 1, true, 1, 1);
    f.observe(0, 2, Observer::Camera, 12, 1, true, 1, .85);
    return f.stage(.9) == Stage::Observed && f.stage(1) == Stage::Reported &&
           f.stage(1.5) == Stage::Described && f.stage(12.99) == Stage::Described &&
           f.stage(13) == Stage::Searching && f.stage(90) == Stage::Expired;
}

constexpr bool vague()
{
    Evidence f;
    f.begin(0, 9);
    f.observe(0, 1, Observer::Civilian, 31, 1, true, 1, 1);
    f.observe(0, 2, Observer::Police, 2, 1, true, 1, .6);
    if (f.stage(50) != Stage::Reported) return false;
    f.begin(0, 0);
    f.observe(0, 1, Observer::Police, 1, 1, true, 1, 1);
    return f.stage(50) == Stage::Reported;
}

constexpr bool pursuit()
{
    Evidence f;
    f.begin(0, 9);
    f.observe(0, 1, Observer::Police, 6, 1, true, 1, 1);
    if (f.stage(2) != Stage::Searching) return false;
    for (int i = 4; i <= 10; ++i)
    {
        if (f.police(i*.5, 1, 9, 2, 1, true, 1, 1)) return false;
        if (i == 8 && f.stage(4) != Stage::Identified) return false;
    }
    if (f.stage(5) != Stage::Pursuit) return false;
    f.police(5.5, 1, 9, 1, 1, true, 1, 1);
    f.police(6, 1, 9, 1, 1, false, 1, 1);
    if (f.stage(6) != Stage::Searching) return false;
    for (int i = 13; i <= 20; ++i)
        if (f.police(i*.5, 1, 9, 1.65, 1, true, 1, 1)) return false;
    if (!f.police(10.5, 1, 9, 1.65, 1, true, 1, 1)) return false;
    return f.stage(11) == Stage::Arrested && !f.police(11, 1, 9, 1, 1, true, 1, 1);
}

constexpr bool noTrackingThroughGaps()
{
    Evidence f;
    f.begin(0, 9);
    f.observe(0, 1, Observer::Police, 6, 1, true, 1, 1);
    for (int i = 4; i <= 22; ++i)
    {
        const double now = .5*i;
        if (f.police(now, 1, 8, 1, 1, true, 1, 1) ||
            f.police(now, 2, 9, 1, 1, true, 1, 1, i%2+1) ||
            f.police(now, 3, 9, 23, 1, true, 1, 1) ||
            f.police(now, 4, 9, 1, .17, true, 1, 1) ||
            f.police(now, 5, 9, 1, 1, true, .1, 1)) return false;
    }
    if (f.stage(11) != Stage::Searching) return false;
    for (int i = 12; i < 100; ++i)
        if (f.police(i, 2, 9, 1, 1, true, 1, 1)) return false;
    return f.stage(100) == Stage::Expired;
}

static_assert(observation());
static_assert(reports());
static_assert(vague());
static_assert(pursuit());
static_assert(noTrackingThroughGaps());
}

int main()
{
    return observation() && reports() && vague() && pursuit() && noTrackingThroughGaps() ? 0 : 1;
}
