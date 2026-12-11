#include "CombatRules.h"
#include <iostream>
#include <limits>
#include <stdexcept>

void require(bool condition, const char* message) { if (!condition) throw std::runtime_error(message); }
int main()
{
    try
    {
        SandboxRules::Stamina stamina;
        require(stamina.Spend(25) && stamina.Value==75, "Ability cost must be deducted");
        require(!stamina.Spend(80) && stamina.Value==75, "Insufficient stamina must not spend anything");
        require(!stamina.Spend(-1) && !stamina.Spend(std::numeric_limits<double>::quiet_NaN()), "Invalid costs must be rejected");
        stamina.Regenerate(10,16);
        require(stamina.Value==100, "Regeneration must cap at maximum");
        stamina.Regenerate(-1,16);
        require(stamina.Value==100, "Invalid time must not mutate stamina");
        require(SandboxRules::InTelegraph(3,4,0,0,5), "Telegraph boundary must be inclusive");
        require(!SandboxRules::InTelegraph(6,0,0,0,5), "Outside the warning zone must miss");
        require(!SandboxRules::InTelegraph(0,0,0,0,-1), "Negative radius must be rejected");
        std::cout << "PASS: stamina spending, regeneration, invalid inputs and warning boundaries\n";
        return 0;
    }
    catch(const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
