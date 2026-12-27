#include "SeekerCamera.h"

namespace
{
constexpr bool transitions()
{
    seeker::CameraRig rig;
    rig.zoom(-100);
    if (rig.preferred != 420 || rig.length != 255) return false;
    rig.update(1, 200, false);
    if (rig.length != 420) return false;
    rig.right = false;
    rig.update(.5, 200, false);
    if (rig.shoulder != 0) return false;
    rig.update(1, 20, false);
    if (rig.length != 170 || rig.shoulder != -25) return false;
    rig.update(1, 150, true);
    if (rig.length != 135 || rig.shoulder != -42 || rig.fov != 65) return false;
    rig.update(1, 190, false);
    if (rig.length != 420 || rig.fov != 78) return false;
    rig.zoom(100);
    rig.update(1, 0, true);
    return rig.length == 110 && rig.focus == 1;
}

constexpr bool contact()
{
    seeker::BoomRecovery arm;
    if (arm.travel(250, false, .5) != 250 || arm.travel(50, true, .5) != 50) return false;
    if (arm.travel(250, false, .5) != 150 || arm.travel(250, false, .5) != 200) return false;
    if (arm.travel(30, true, .1) != 30 || arm.travel(0, true, .9) != 0) return false;
    for (int i=0; i<30; ++i)
        if (arm.travel(250, false, .5) > 250) return false;
    return arm.previous < 0 && arm.travel(310, false, .3) == 310;
}

constexpr bool timing()
{
    seeker::CameraRig a, b;
    a.update(.75, 90, true);
    b.update(.5, 90, true);
    b.update(.5, 90, true);
    return a.length == b.length && a.shoulder == b.shoulder && a.fov == b.fov;
}

static_assert(transitions());
static_assert(contact());
static_assert(timing());
}

int main() { return transitions() && contact() && timing() ? 0 : 1; }
