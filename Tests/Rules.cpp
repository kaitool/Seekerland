#include "SeekerRules.h"

namespace
{
using namespace seeker;
constexpr bool wallTests()
{
    Player p;
    p.wall(0, true);
    p.wall(19.999, false);
    p.wall(24, true);
    p.wall(43.999, true);
    if (p.hearts != 5) return false;
    p.wall(44, true);
    if (p.hearts != 4) return false;
    p.wall(64, false);
    p.wall(70, true);
    p.wall(69, false);
    p.wall(129.999, true);
    if (p.hearts != 1 || p.outsideSince != 110) return false;
    p.wall(130, true);
    Player q;
    q.wall(Limit - 19, true);
    q.wall(Limit + 10, true);
    return !p.alive() && p.cause == Exit::Wall && q.hearts == 5;
}

constexpr bool economyTests()
{
    for (int i = 0; i < Count; ++i)
    {
        Player p;
        const int amount = Catalog[i].reward;
        const int expiry = Catalog[i].minutes * 60;
        if (amount <= 0 || expiry <= 0 || p.publish(i,0,false) ||
            p.publish(i,0,true) != amount || p.publish(i,expiry-.01,true) ||
            p.publish(i,expiry,true) != amount || p.cash != 2*amount) return false;
    }
    Player p;
    if (p.publish(-1,0,true) || p.publish(40,0,true) ||
        p.publish(0,0,true) != 10 || p.publish(1,2,true) ||
        p.publish(1,3,true) != 30 || p.publish(2,6,true) != 55 ||
        p.ready[0]!=600 || p.ready[1]!=1203 || p.ready[2]!=906 ||
        p.cash!=95 || !p.live(605.99) || p.live(606)) return false;
    if (p.publish(39,9,true)!=42 || p.liveUntil!=606 || p.publish(2,Limit,true)) return false;
    p.forfeit();
    return !p.live(10) && !p.publish(4,20,true);
}

constexpr bool tagTests()
{
    Player a,b,c;
    if (tag(a,a,20,0,0,1,true) || tag(a,b,19,1,0,1,true) ||
        tag(a,b,20,5.501,0,1,true) || tag(a,b,20,2,3.1,1,true) ||
        tag(a,b,20,2,0,0,true) || tag(a,b,20,2,0,1,false)) return false;
    if (!tag(a,b,20,5.5,3,1,true) || b.alive() || b.hearts != 5 ||
        tag(b,c,25,1,0,1,true) || tag(a,c,21,1,0,1,true)) return false;
    return tag(a,c,21.25,1,0,-1,true) && a.kills==2;
}

constexpr bool fieldContracts()
{
    Player p;
    int expected = 0;
    for (int i = 0; i < FieldCount; ++i)
    {
        const int id = slotFor(i);
        if (!supported(id) || p.publish(id, i*3, true) != Catalog[id].reward) return false;
        expected += Catalog[id].reward;
    }
    Player shortSignal;
    return !supported(-1) && !supported(40) && !supported(15) &&
           slotFor(-1) == -2 && slotFor(FieldCount) == -2 &&
           p.cash == expected && p.liveUntil == 606 &&
           shortSignal.publish(39, 100, true) == 42 && shortSignal.live(159.99) &&
           !shortSignal.live(160) && !shortSignal.publish(39, 160, true);
}
static_assert(fieldContracts());
static_assert(grid20(-.01) == -20 && grid20(1199499.) == 1199480 && grid20(2601040.) == 2601040);
static_assert(compass8(-90) == 0 && compass8(0) == 2 && compass8(90) == 4 &&
              compass8(180) == 6 && compass8(-135) == 7 && compass8(-45) == 1);
static_assert(wallTests());
static_assert(economyTests());
static_assert(tagTests());
static_assert(result(10799.999,2) == Result::Running);
static_assert(result(10800,2) == Result::Draw);
static_assert(result(10800,1) == Result::Winner);
static_assert(result(130,0) == Result::Draw);
}

int main() { return wallTests() && economyTests() && tagTests() ? 0 : 1; }
