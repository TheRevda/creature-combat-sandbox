#include "SandboxGameMode.h"
#include "SandboxFighter.h"
#include "Engine/StaticMeshActor.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "HAL/PlatformMisc.h"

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
        Expect(Player->Stamina.Value==75 && Player->LungeCooldown==4 && Enemy->Health==110,TEXT("lunge cost, cooldown and damage"));
        Player->Lunge();
        Expect(Player->Stamina.Value==75 && Enemy->Health==110,TEXT("lunge cooldown rejects repeat"));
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
    UE_LOG(LogTemp,Display,TEXT("SANDBOX_SMOKE_RESULT failures=%d"),Failures);
    FPlatformMisc::RequestExitWithStatus(false,Failures ? 1 : 0);
#endif
}
