#include "ArenaPath.h"
#include <iostream>
#include <stdexcept>
#include <vector>

void require(bool Value,const char* Message) { if(!Value) throw std::runtime_error(Message); }
int main()
{
    try {
        auto Clear=[](int,int){return true;};
        auto Open=[](int){return true;};
        auto Straight=SandboxRules::FindPath(5,5,0,24,Open,Clear);
        require(Straight.size()==5 && Straight.front()==0 && Straight.back()==24,"Open grid must use shortest diagonals");
        auto Wall=[](int N){return N%5!=2 || N/5==4;};
        auto Around=SandboxRules::FindPath(5,5,0,4,Wall,Clear);
        require(!Around.empty(),"Must route around wall through bottom gap");
        bool UsedGap=false;
        for(int N:Around) { require(Wall(N),"Path enters wall"); if(N==22) UsedGap=true; }
        require(UsedGap,"Path bypassed the only opening");
        require(SandboxRules::FindPath(2,2,0,3,[](int N){return N==0 || N==3;},Clear).empty(),"Must not cut a diagonal blocked corner");
        require(SandboxRules::FindPath(2,1,0,1,Open,[](int,int){return false;}).empty(),"Blocked swept edge must be rejected");
        require(SandboxRules::FindPath(5,5,0,4,[](int N){return N%5!=2;},Clear).empty(),"Unreachable goal must return no route");
        require(SandboxRules::FindPath(0,5,0,4,Open,Clear).empty(),"Invalid grid must return no route");
        require(SandboxRules::FindPath(5,5,-1,4,Open,Clear).empty(),"Invalid endpoint must return no route");
        require(SandboxRules::FindPath(5,5,4,4,Open,Clear)==std::vector<int>{4},"Already at goal must return one point");
        std::cout<<"PASS: shortest route, obstacle detour, corners, swept edges and unreachable goals\n";
    } catch(const std::exception& Error) { std::cerr<<Error.what()<<'\n'; return 1; }
}
