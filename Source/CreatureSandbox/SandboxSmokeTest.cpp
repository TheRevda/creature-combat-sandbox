#include "SandboxGameMode.h"
#include "SandboxFighter.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "HAL/PlatformMisc.h"
#include "TimerManager.h"

// Opt-in integration check, run in the real packaged world without rendering.
// It checks gameplay state transitions, not input mapping or visual quality.
void ASandboxGameMode::RunSmokeTest()
{
#if !UE_BUILD_SHIPPING
    int32 Failures=0;
    auto Expect=[&](bool Condition,const TCHAR* Name)
    {
        if(Condition) { UE_LOG(LogTemp,Display,TEXT("SANDBOX_CHECK PASS %s"),Name); }
        else { ++Failures; UE_LOG(LogTemp,Error,TEXT("SANDBOX_CHECK FAIL %s"),Name); }
    };
    ASandboxFighter* Player=Cast<ASandboxFighter>(UGameplayStatics::GetPlayerCharacter(this,0));
    Expect(Player && Enemy && ExitBeacon,TEXT("world contains player, opponent and beacon"));
    if(Player && Enemy && ExitBeacon)
    {
        Enemy->SetActorTickEnabled(false);
        Enemy->GetCharacterMovement()->StopMovementImmediately();
        Expect(!bStarted && !bFinished && Player->Health==100,TEXT("fresh encounter waits for start"));
        StartEncounter();
        Player->SetActorLocation(FVector(-400,0,100));
        Player->SetActorRotation(FRotator::ZeroRotator);
        Enemy->SetActorLocation(FVector(-180,0,100));
        Player->Attack();
        Expect(Enemy->Health==142,TEXT("bite applies damage in reach"));
        Player->Attack();
        Expect(Enemy->Health==142,TEXT("bite cooldown rejects repeat"));
        Player->Lunge();
        Expect(Player->Stamina.Value==75 && Player->LungeCooldown==4 && Enemy->Health==142,TEXT("lunge pays cost without immediate ranged damage"));
        Player->Lunge();
        Expect(Player->Stamina.Value==75 && Enemy->Health==142,TEXT("lunge cooldown rejects repeat"));
        Player->SetActorLocation(FVector(-260,0,100));
        Player->Tick(.01f);
        Expect(Enemy->Health==110,TEXT("lunge sweep resolves contact after movement"));
        Player->Tick(.01f);
        Expect(Enemy->Health==110,TEXT("lunge damages opponent at most once"));
        Player->Stamina.Value=75;
        Enemy->Windup=.5f;
        Player->Pulse();
        Expect(Player->Stamina.Value==35 && Enemy->Health==90 && Enemy->Windup<0 && Enemy->Slowed==3,TEXT("pulse spends stamina and interrupts"));
        Player->PulseCooldown=0;
        Player->Pulse();
        Expect(Player->Stamina.Value==35 && Player->PulseCooldown==0,TEXT("insufficient stamina rejects pulse"));
        Player->Dodge();
        Expect(Player->Stamina.Value==15 && Player->Invulnerable>0,TEXT("dodge cost and protection"));
        Player->ReceiveHit(22);
        Expect(Player->Health==100,TEXT("protected player rejects damage"));
        Player->Invulnerable=0;
        Player->ReceiveHit(22);
        Expect(Player->Health==78,TEXT("unprotected player receives damage"));

        AStaticMeshActor* Wall=GetWorld()->SpawnActor<AStaticMeshActor>(FVector(-220,0,150),FRotator::ZeroRotator);
        Wall->GetStaticMeshComponent()->SetMobility(EComponentMobility::Movable);
        Wall->GetStaticMeshComponent()->SetStaticMesh(LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Cube.Cube")));
        Wall->SetActorScale3D(FVector(.2f,4,3));
        Wall->GetStaticMeshComponent()->SetCollisionProfileName(TEXT("BlockAll"));
        Expect(!Player->HasClearAttack(Enemy),TEXT("arena wall blocks attack visibility"));
        Player->Tick(.5f);
        Player->Attack();
        Expect(Enemy->Health==90,TEXT("bite cannot pass through a wall"));
        Player->Stamina.Value=100; Player->PulseCooldown=0; Enemy->Windup=.5f;
        Player->Pulse();
        Expect(Enemy->Health==90 && Enemy->Windup==.5f,TEXT("pulse cannot damage or interrupt through wall"));
        Player->LungeCooldown=0; Player->Lunge(); Player->Tick(.02f);
        Expect(Enemy->Health==90,TEXT("lunge cannot reach through a wall"));
        Player->Invulnerable=0; Enemy->Windup=.01f; Enemy->Tick(.02f);
        Expect(Player->Health==78,TEXT("enemy warning impact respects walls"));
        Wall->SetActorEnableCollision(false); Wall->Destroy();

        Enemy->SetActorLocation(FVector(-400,750,100));
        Player->SetActorLocation(FVector(400,750,100));
        const TArray<FVector> Detour=Enemy->BuildRouteTo(Player->GetActorLocation());
        bool LeavesPillarLine=false;
        for(const FVector& Point:Detour) if(FMath::Abs(Point.Y-750)>100) LeavesPillarLine=true;
        Expect(Detour.Num()>0 && LeavesPillarLine,TEXT("world collision route detours around pillar"));
        Interact();
        Expect(!bFinished,TEXT("extraction blocked while enemy alive"));
        Enemy->ReceiveHit(90);
        Expect(bEnemyDown && Enemy->IsHidden(),TEXT("enemy defeat unlocks beacon"));
        Player->SetActorLocation(ExitBeacon->GetActorLocation()+FVector(0,0,120));
        Interact();
        Expect(bFinished && bWon,TEXT("nearby beacon completes encounter"));
        bFinished=false; bWon=false;
        Player->ReceiveHit(100);
        Expect(bFinished && !bWon && Player->Health==0,TEXT("player defeat completes encounter as loss"));
    }
    if(Player && Enemy)
    {
        // Let the real character movement and AI ticks follow the planned path.
        // This catches clearance/following failures that a path-only check misses.
        bFinished=false; bEnemyDown=false; bWon=false;
        Player->Health=100; Player->Invulnerable=0;
        Player->SetActorLocation(FVector(400,750,100));
        Player->GetCharacterMovement()->StopMovementImmediately();
        Player->GetCharacterMovement()->ClearAccumulatedForces();
        Enemy->Health=160; Enemy->Slowed=0; Enemy->Windup=-1;
        Enemy->SetActorHiddenInGame(false); Enemy->SetActorEnableCollision(true);
        Enemy->SetActorLocation(FVector(-400,750,100));
        Enemy->SetActorTickEnabled(true);
        FTimerHandle FinishHandle;
        GetWorldTimerManager().SetTimer(FinishHandle,[this,Player,Failures]() mutable
        {
            const bool Arrived=Enemy->GetActorLocation().X>150 && FVector::Dist2D(Enemy->GetActorLocation(),Player->GetActorLocation())<260;
            if(Arrived) { UE_LOG(LogTemp,Display,TEXT("SANDBOX_CHECK PASS enemy physically follows route around pillar")); }
            else { ++Failures; UE_LOG(LogTemp,Error,TEXT("SANDBOX_CHECK FAIL enemy route following at %s"),*Enemy->GetActorLocation().ToString()); }
            UE_LOG(LogTemp,Display,TEXT("SANDBOX_SMOKE_RESULT failures=%d"),Failures);
            FPlatformMisc::RequestExitWithStatus(false,Failures ? 1 : 0);
        },7.f,false);
    }
    else
    {
        UE_LOG(LogTemp,Display,TEXT("SANDBOX_SMOKE_RESULT failures=%d"),Failures);
        FPlatformMisc::RequestExitWithStatus(false,1);
    }
#endif
}
