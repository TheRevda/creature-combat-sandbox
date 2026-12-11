#include "SandboxFighter.h"
#include "SandboxGameMode.h"
#include "ArenaPath.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

bool ASandboxFighter::HasClearAttack(const AActor* Target) const
{
    if(!Target) return false;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(CombatVisibility),false,this);
    Query.AddIgnoredActor(Target);
    // Ignore the endpoints, but respect intervening arena geometry.
    return !GetWorld()->LineTraceTestByChannel(GetActorLocation(),Target->GetActorLocation(),ECC_Visibility,Query);
}

void ASandboxFighter::ResolveLungeContact(float Dt)
{
    if(LungeRemaining<=0) return;
    const FVector Current=GetActorLocation();
    FCollisionQueryParams Query(SCENE_QUERY_STAT(LungeContact),false,this);
    TArray<FHitResult> Hits;
    GetWorld()->SweepMultiByObjectType(Hits,LungePrevious+LungeDirection*65,Current+LungeDirection*65,
        FQuat::Identity,FCollisionObjectQueryParams(ECC_Pawn),FCollisionShape::MakeSphere(70),Query);
    const ASandboxGameMode* Mode=Cast<ASandboxGameMode>(GetWorld()->GetAuthGameMode());
    for(const FHitResult& Hit:Hits)
    {
        if(Mode && Mode->Enemy && !Mode->bEnemyDown && Hit.GetActor()==Mode->Enemy && HasClearAttack(Mode->Enemy))
        {
            Mode->Enemy->ReceiveHit(32);
            LungeRemaining=0;
            break;
        }
    }
    LungePrevious=Current;
    LungeRemaining=FMath::Max(0.f,LungeRemaining-Dt);
}

TArray<FVector> ASandboxFighter::BuildRouteTo(const FVector& Target) const
{
    // Fixed-size flat-arena grid, with clearance matching the creature capsule.
    // Rebuild occupancy when planning so changed/movable blockers are respected.
    constexpr int Width=32,Height=24;
    auto Position=[](int Node) { return FVector(-1550+(Node%Width)*100,-1150+(Node/Width)*100,100); };
    FCollisionQueryParams Query(SCENE_QUERY_STAT(ArenaRouting),false,this);
    Query.AddIgnoredActor(UGameplayStatics::GetPlayerCharacter(this,0));
    const FCollisionShape Capsule=FCollisionShape::MakeCapsule(50,88);
    auto Clear=[&](FVector A,FVector B) {
        return !GetWorld()->SweepTestByChannel(A,B,FQuat::Identity,ECC_Pawn,Capsule,Query);
    };
    std::vector<bool> Open(Width*Height);
    int Start=-1,Goal=-1;
    double StartDistance=TNumericLimits<double>::Max(),GoalDistance=StartDistance;
    for(int Node=0;Node<Width*Height;++Node)
    {
        const FVector P=Position(Node);
        Open[Node]=!GetWorld()->OverlapBlockingTestByChannel(P,FQuat::Identity,ECC_Pawn,Capsule,Query);
        if(!Open[Node]) continue;
        const double From=FVector::DistSquared2D(GetActorLocation(),P),To=FVector::DistSquared2D(Target,P);
        if(From<StartDistance && Clear(GetActorLocation(),P)) { Start=Node; StartDistance=From; }
        if(To<GoalDistance) { Goal=Node; GoalDistance=To; }
    }
    const auto Nodes=SandboxRules::FindPath(Width,Height,Start,Goal,
        [&](int Node){return Open[Node];},[&](int A,int B){return Clear(Position(A),Position(B));});
    TArray<FVector> Result;
    for(int Node:Nodes) Result.Add(Position(Node));
    return Result;
}

void ASandboxFighter::ChaseTarget(const FVector& Target,float Dt)
{
    FCollisionQueryParams Query(SCENE_QUERY_STAT(ChaseClearance),false,this);
    Query.AddIgnoredActor(UGameplayStatics::GetPlayerCharacter(this,0));
    auto Clear=[&](const FVector& Point) {
        return !GetWorld()->SweepTestByChannel(GetActorLocation(),Point,FQuat::Identity,ECC_Pawn,FCollisionShape::MakeCapsule(50,88),Query);
    };
    FVector Next=Target;
    RouteRefresh-=Dt;
    if(!Clear(Target))
    {
        if(RouteRefresh<=0 || FVector::DistSquared2D(Target,RouteTarget)>22500)
        {
            Route=BuildRouteTo(Target); RouteIndex=0; RouteTarget=Target; RouteRefresh=.6f;
        }
        while(RouteIndex<Route.Num() && FVector::Dist2D(GetActorLocation(),Route[RouteIndex])<55) ++RouteIndex;
        // Smooth only across capsule-clear segments, never through a pillar.
        while(RouteIndex+1<Route.Num() && Clear(Route[RouteIndex+1])) ++RouteIndex;
        if(RouteIndex>=Route.Num() || !Clear(Route[RouteIndex])) return;
        Next=Route[RouteIndex];
    }
    FVector Direction=Next-GetActorLocation(); Direction.Z=0;
    if(Direction.Normalize()) { SetActorRotation(Direction.Rotation()); AddMovementInput(Direction); }
}
