#pragma once
#include <algorithm>
#include <cmath>
#include <limits>
#include <queue>
#include <vector>

namespace SandboxRules
{
// Eight-neighbour A* on a bounded grid. The caller supplies occupancy and
// collision-tested edges; diagonal moves cannot cut blocked corners.
template<class Walkable, class ClearEdge>
std::vector<int> FindPath(int Width, int Height, int Start, int Goal, Walkable Open, ClearEdge Clear)
{
    if(Width<=0 || Height<=0 || Width>128 || Height>128) return {};
    const int Count=Width*Height;
    if(Start<0 || Goal<0 || Start>=Count || Goal>=Count || !Open(Start) || !Open(Goal)) return {};
    auto Estimate=[&](int Node) {
        const int X=std::abs(Node%Width-Goal%Width),Y=std::abs(Node/Width-Goal/Width);
        return std::max(X,Y)+(std::sqrt(2.0)-1)*std::min(X,Y);
    };
    struct Entry { double Priority; int Node; bool operator<(const Entry& Other) const { return Priority>Other.Priority; } };
    std::priority_queue<Entry> Queue;
    std::vector<double> Cost(Count,std::numeric_limits<double>::infinity());
    std::vector<int> Parent(Count,-1);
    std::vector<bool> Closed(Count,false);
    Cost[Start]=0; Queue.push({Estimate(Start),Start});
    while(!Queue.empty())
    {
        const int Current=Queue.top().Node; Queue.pop();
        if(Closed[Current]) continue;
        if(Current==Goal)
        {
            std::vector<int> Path;
            for(int Node=Goal;Node!=-1;Node=Parent[Node]) Path.push_back(Node);
            std::reverse(Path.begin(),Path.end()); return Path;
        }
        Closed[Current]=true;
        const int X=Current%Width,Y=Current/Width;
        for(int DY=-1;DY<=1;++DY) for(int DX=-1;DX<=1;++DX)
        {
            if((DX==0 && DY==0) || X+DX<0 || X+DX>=Width || Y+DY<0 || Y+DY>=Height) continue;
            const int Next=(Y+DY)*Width+X+DX;
            if(Closed[Next] || !Open(Next)) continue;
            if(DX && DY && (!Open(Y*Width+X+DX) || !Open((Y+DY)*Width+X))) continue;
            if(!Clear(Current,Next)) continue;
            const double Candidate=Cost[Current]+(DX && DY ? std::sqrt(2.0) : 1.0);
            if(Candidate<Cost[Next]) { Cost[Next]=Candidate; Parent[Next]=Current; Queue.push({Candidate+Estimate(Next),Next}); }
        }
    }
    return {};
}
}
