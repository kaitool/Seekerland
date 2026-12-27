#pragma once

namespace seeker
{
// Distances in centimetres. Alpha is a time-based blend weight supplied by UE.
struct CameraRig
{
    double preferred = 255;
    double length = 255;
    double shoulder = 38;
    double fov = 78;
    double focus = 0;
    bool right = true;
    bool damped = true;
    double wideFov = 78;

    constexpr void zoom(double steps)
    {
        const double wanted = preferred - 25 * steps;
        preferred = wanted < 110 ? 110 : wanted > 420 ? 420 : wanted;
    }

    constexpr void update(double alpha, double headroom, bool aiming)
    {
        const double t = headroom < 35 ? 0 : headroom > 145 ? 1 : (headroom - 35) / 110;
        const double openness = t * t * (3 - 2 * t);
        const double cap = aiming ? 135 : 170 + 250 * openness;
        const double width = aiming ? 42 : 25 + 13 * openness;
        length += ((preferred < cap ? preferred : cap) - length) * alpha;
        shoulder += ((right ? width : -width) - shoulder) * alpha;
        fov += ((aiming ? 65 : wideFov) - fov) * alpha;
        focus += ((aiming ? 1 : 0) - focus) * alpha;
    }
};

// Never blend past this frame's safe sweep. Only ease the return after contact.
struct BoomRecovery
{
    double previous = -1;
    constexpr double travel(double clear, bool blocked, double alpha)
    {
        const double safe = previous >= 0 && previous < clear
            ? previous + (clear - previous) * alpha : clear;
        previous = blocked || clear - safe > .25 ? safe : -1;
        return safe;
    }
};
}
