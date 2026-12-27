#pragma once

// Authority only. One incident per instance, using the server's round clock.
// No target identity or coordinates are stored. Supply geometry from traces.
namespace seeker
{
enum class Observer { Civilian, Camera, Police };
enum class Stage { None, Observed, Reported, Described, Searching, Identified, Pursuit, Arrested, Expired };

class Evidence
{
    static constexpr double Never = 1.e30;
    static constexpr double MaxGap = .5;

    struct Track
    {
        unsigned officer = 0;
        unsigned visual = 0;
        double seen = -1;
        double last = -1;
        double nearSince = -1;
    };

    unsigned sources[32]{};
    int count = 0;
    Track tracks[8]{};
    unsigned description = 0;
    double start = -1;
    double clock = -1;
    double reported = Never;
    double described = Never;
    double search = Never;
    bool arrested = false;

    constexpr bool advance(double now)
    {
        if (start < 0 || arrested || !(now >= clock && now < Never)) return false;
        clock = now;
        return now < start + 90;
    }

    // A dim scene shortens visual range. A poor observation can still
    // generate a report, but cannot supply a reliable description.
    static constexpr bool visible(double distance, double dot, bool los, double light,
                                  double reliability, double range, double threshold)
    {
        return los && dot >= threshold && dot <= 1 && light > 0 && light <= 1 &&
               reliability >= .4 && reliability <= 1 && distance >= 0 &&
               distance < range * (.35 + .65 * light);
    }

public:
    // Description is an observed appearance category shared by similar outfits.
    // Zero means no specific visual identification is possible.
    constexpr void begin(double now, unsigned appearance)
    {
        *this = Evidence{};
        if (!(now >= 0 && now < Never)) return;
        start = clock = now;
        description = appearance;
    }

    // One call per distinct witness who can see the act. Failed observations
    // do not consume slots. The observer must be present during the incident.
    constexpr bool observe(double now, unsigned observerId, Observer kind, double metres,
                           double facingDot, bool clearLOS, double light01, double reliability01)
    {
        if (!advance(now) || now > start + 1 || !observerId || count == 32) return false;
        for (int i = 0; i < count; ++i) if (sources[i] == observerId) return false;
        const bool camera = kind == Observer::Camera;
        const bool officer = kind == Observer::Police;
        if (!camera && !officer && kind != Observer::Civilian) return false;
        const double range = camera ? 48 : 32;
        if (!visible(metres, facingDot, clearLOS, light01, reliability01, range, camera ? .71 : .5))
            return false;

        sources[count++] = observerId;
        const double arrival = now + (officer ? .5 : camera ? 1 : 5);
        if (arrival < reported) reported = arrival;
        if (description && reliability01 >= .7 && light01 >= .25 &&
            metres < .7 * range * (.35 + .65 * light01))
        {
            // Independent corroboration can arrive out of observation order.
            // A police eyewitness can initiate a search without a second report.
            const double later = arrival > described ? arrival : described;
            const double dispatch = officer ? arrival + 1.5 : later + 8;
            if (dispatch < search) search = dispatch;
            if (arrival < described) described = arrival;
        }
        return true;
    }

    constexpr Stage stage(double now) const
    {
        if (start < 0 || !(now >= clock)) return Stage::None;
        if (arrested) return Stage::Arrested;
        if (now >= start + 90) return Stage::Expired;
        if (!count) return Stage::None;
        if (now < reported) return Stage::Observed;
        if (now < described + .5) return Stage::Reported;
        if (now < search) return Stage::Described;
        Stage status = Stage::Searching;
        for (const Track& t : tracks)
        {
            if (!t.officer || now - t.last > MaxGap) continue;
            if (t.last >= t.seen + 3) return Stage::Pursuit;
            if (t.last >= t.seen + 2) status = Stage::Identified;
        }
        return status;
    }

    // Sample the officer's current visually tracked candidate every server tick.
    // Send clearLOS=false on loss. Supply a new nonzero visualTrack when the
    // observed person changes, even for an identical outfit. Never reuse a player
    // ID as the description. True is a one-shot arrest of THIS visible candidate.
    constexpr bool police(double now, unsigned officerId, unsigned visibleAppearance,
                          double metres, double facingDot, bool clearLOS, double light01,
                          double reliability01, unsigned visualTrack = 1)
    {
        if (!advance(now) || now < search || !officerId) return false;
        Track* current = nullptr;
        Track* freeSlot = nullptr;
        for (Track& t : tracks)
        {
            if (t.officer == officerId) current = &t;
            if (!t.officer || now - t.last > MaxGap) freeSlot = &t;
        }
        if (!visualTrack || visibleAppearance != description || light01 < .25 ||
            reliability01 < .7 || !visible(metres, facingDot, clearLOS, light01, reliability01, 23, .18))
        {
            if (current) *current = Track{};
            return false;
        }
        if (!current) current = freeSlot;
        if (!current) return false;
        Track& t = *current;
        if (t.officer != officerId || t.visual != visualTrack || now - t.last > MaxGap)
            t = {officerId, visualTrack, now, now, -1};
        t.last = now;
        if (now < t.seen + 3 || metres > 1.65) t.nearSince = -1;
        else if (t.nearSince < 0) t.nearSince = now;
        else if (now >= t.nearSince + 1) arrested = true;
        return arrested;
    }
};
}
