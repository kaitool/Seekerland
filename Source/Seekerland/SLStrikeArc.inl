// Horizontal cross section of a swing, in cm. Independent of rendering,
// animation LOD and the resident blueprint's actor origin.
struct FStrikeArc
{
    double Shoulder=0.;
    static constexpr double Abs(double X){return X<0.?-X:X;}

    // A finite reach with room for the shoulder, forearm and target torso.
    // Only the side the camera is on receives a parallax allowance. A point
    // near either the player's centre or the sight line is a plausible aim.
    constexpr double Score(double Forward,double Across,double Range,double Height) const
    {
        if(Range>145. || Forward<=.36*Range || Abs(Height)>55.)return -1.;
        const double Side=Abs(Across);
        const double Allowance=Across*Shoulder>0.?.40*Abs(Shoulder):0.;
        if(Side>84. || Side>33.+.37*Forward+Allowance)return -1.;
        return Abs(Across-Shoulder)+.35*Side+.42*Range+.10*Abs(Height);
    }

    // Once a punch has a destination, only somebody physically stepping
    // into its path can take the hit instead. No jump to a second target.
    static constexpr bool Intercepts(double X,double Y,double AimX,double AimY)
    {
        const double Along=X*AimX+Y*AimY;
        const double Cross=X*AimY-Y*AimX;
        const double Length2=AimX*AimX+AimY*AimY;
        // Keep a grazing contact on the same side of the boundary after yaw rotation.
        return Along>0. && Along<=Length2 && Cross*Cross<=(34.*34.+1.e-6)*Length2;
    }

    // Reconstruct the beginning of the last 40 ms of extension from the
    // wind-up sample. Never turn an evasion or teleport into a ranged hit.
    static constexpr double Rewind(double Elapsed,double Late,double Travel)
    {
        if(Elapsed<=0. || Travel<=0. || Travel>Elapsed*900.)return 0.;
        const double Fraction=(Late+.04)/Elapsed;
        return Fraction*Travel>16.?16./Travel:Fraction;
    }
};
