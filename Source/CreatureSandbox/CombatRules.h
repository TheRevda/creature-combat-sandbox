#pragma once
#include <algorithm>
#include <cmath>

namespace SandboxRules
{
struct Stamina
{
    double Value = 100.0;
    bool Spend(double Cost)
    {
        if (!std::isfinite(Cost) || Cost < 0 || Value + 1e-9 < Cost) return false;
        Value = std::max(0.0, Value - Cost);
        return true;
    }
    void Regenerate(double Seconds, double Rate)
    {
        if (!std::isfinite(Seconds) || !std::isfinite(Rate) || Seconds < 0 || Rate < 0) return;
        Value = std::min(100.0, Value + Seconds * Rate);
    }
};
inline bool InTelegraph(double X, double Y, double TargetX, double TargetY, double Radius)
{
    if (!std::isfinite(X) || !std::isfinite(Y) || !std::isfinite(TargetX) || !std::isfinite(TargetY) || !std::isfinite(Radius) || Radius < 0) return false;
    const double DX = X - TargetX, DY = Y - TargetY;
    return DX * DX + DY * DY <= Radius * Radius;
}
}
