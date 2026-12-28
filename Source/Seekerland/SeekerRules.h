#pragma once

// Server only. All times are monotonic seconds since this round began.
namespace seeker
{
inline constexpr double Limit = 10800;
enum class Result { Running, Winner, Draw };
enum class Exit { None, Wall, Tagged, Forfeit, Arrest };

constexpr Result result(double now, int survivors)
{
    if (survivors == 1) return Result::Winner;
    return survivors > 1 && now >= 0 && now < Limit ? Result::Running : Result::Draw;
}

struct Contract
{
    const char* title;
    int reward;
    int minutes;
    const char* kind;
};

// Preserve engine.js IDs and terms. Kinds are historical metadata, not evidence.
inline constexpr Contract Catalog[] = {
    {"Selfie posten",10,10,"self"},
    {"Kanton verraten",30,20,"area"},
    {"Live-Ort für 10 Min.",55,15,"live"},
    {"Bahnhofsuhr",18,9,"town"},
    {"Gipfelblick",12,6,"angle"},
    {"Schweizer Raster",25,12,"cell"},
    {"Wetterbericht",8,4,"half"},
    {"Poststempel",28,14,"area"},
    {"Funkpeilung",22,8,"ping"},
    {"Postkarte",14,7,"self"},
    {"Tramansage",21,12,"town"},
    {"Wegweiser",20,9,"angle"},
    {"Ostkoordinate",19,10,"east"},
    {"Nordkoordinate",19,10,"north"},
    {"Bergfunk",15,9,"range"},
    {"Drohnenbild",38,18,"exact"},
    {"Anruf aus der Zelle",25,15,"cell"},
    {"Glockengeläut",14,9,"range"},
    {"Abstand zum Rand",22,10,"edge"},
    {"Schattenfoto",12,5,"self"},
    {"Radarfalle",32,17,"exact"},
    {"Wildkamera",24,12,"cell"},
    {"Alpenpanorama",15,6,"angle"},
    {"Billett scannen",26,14,"town"},
    {"Paket abholen",23,14,"area"},
    {"Wandermarke",16,8,"edge"},
    {"Wetterballon",10,6,"half"},
    {"Polarstern",21,13,"north"},
    {"Kompass teilen",13,8,"bearing"},
    {"Scheibenblitz",20,8,"ping"},
    {"Zugfenster",18,8,"east"},
    {"Höhenfeuer",29,16,"cell"},
    {"Rega-Funkspiel",26,10,"ping"},
    {"Passfoto",17,6,"self"},
    {"Luftlinie zur Mitte",16,7,"range"},
    {"Fahrtenbuch",15,8,"vehicle"},
    {"Tourenfoto",26,14,"town"},
    {"Nachtbus",18,9,"angle"},
    {"Notiz am Brunnen",35,19,"exact"},
    {"Sender für 60 Sek.",42,12,"short"}
};
inline constexpr int Count = sizeof(Catalog) / sizeof(Contract);
static_assert(Count == 40);

// Slots index the Bern phone. The wire protocol carries the original stable catalogue ID.
inline constexpr int FieldContracts[] = {0, 1, 2, 5, 28, 34, 39, 12, 13, 18};
inline constexpr int FieldCount = sizeof(FieldContracts) / sizeof(int);
constexpr bool supported(int id)
{
    for (int key : FieldContracts) if (id == key) return true;
    return false;
}
constexpr int slotFor(int selection)
{
    return selection >= 0 && selection < FieldCount ? FieldContracts[selection] : -2;
}
constexpr int grid20(double metres)
{
    const int truncated = static_cast<int>(metres / 20.);
    return truncated * 20 - (metres < truncated * 20 ? 20 : 0);
}
constexpr int compass8(double yaw)
{
    // UE east is 0 degrees, positive yaw turns south. Input in [-360,360].
    return static_cast<int>((yaw + 472.5) / 45.) % 8;
}

struct Player
{
    int hearts = 5;
    int cash = 0;
    int kills = 0;
    Exit cause = Exit::None;
    double outsideSince = -1;
    double lastSample = 0;
    double ready[Count]{};
    double publishAt = 0;
    double tagAt = 20;
    double liveUntil = 0;

    constexpr bool alive() const { return cause == Exit::None && hearts > 0; }
    constexpr bool active(double now) const
    {
        return alive() && now >= lastSample && now < Limit;
    }
    constexpr bool live(double now) const { return active(now) && now < liveUntil; }
    constexpr void forfeit() { if (alive()) cause = Exit::Forfeit; }

    // Sample at spawn, crossings and each tick. Settle the preceding interval
    // before re-entry. Retain the remainder when several periods elapse.
    constexpr void wall(double now, bool outside)
    {
        if (!alive() || !(now >= lastSample)) return;
        lastSample = now > Limit ? Limit : now;
        if (outsideSince >= 0)
        {
            while (hearts > 0 && lastSample >= outsideSince + 20)
            {
                --hearts;
                outsideSince += 20;
            }
            if (hearts == 0) cause = Exit::Wall;
        }
        if (!outside || !alive()) outsideSince = -1;
        else if (outsideSince < 0) outsideSince = lastSample;
    }

    // The server constructs the evidence and confirms a recipient before
    // committing. Never pass in a verification flag received from a client.
    constexpr int publish(int id, double now, bool verified)
    {
        if (!verified || !active(now) || id < 0 || id >= Count ||
            now < publishAt || now < ready[id]) return 0;
        const Contract& c = Catalog[id];
        ready[id] = now + c.minutes * 60;
        publishAt = now + 3;
        if (id == 2 || id == 39)
        {
            const double end = now + (id == 2 ? 600 : 60);
            if (end > liveUntil) liveUntil = end > Limit ? Limit : end;
        }
        cash += c.reward;
        return c.reward;
    }
};

// Server trace and positions. Facing uses normalised horizontal vectors.
constexpr bool tag(Player& a, Player& b, double now, double planarMetres,
                   double absVerticalMetres, double facingDot, bool sight)
{
    if (&a == &b || !a.active(now) || !b.active(now) || now < a.tagAt ||
        !sight || !(planarMetres >= 0 && planarMetres <= 5.5 &&
                    absVerticalMetres >= 0 && absVerticalMetres <= 3 &&
                    facingDot >= -1 && facingDot <= 1)) return false;
    if (planarMetres > 1 && facingDot < 0.4888720818605275) return false;
    a.tagAt = now + 1.25;
    ++a.kills;
    b.cause = Exit::Tagged;
    return true;
}
}
