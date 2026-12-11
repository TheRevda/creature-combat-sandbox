#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SandboxGameMode.generated.h"

UCLASS()
class CREATURESANDBOX_API ASandboxGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ASandboxGameMode();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    void StartEncounter();
    void EnemyDefeated();
    void Interact();
    void Restart();
    void TogglePause();
    bool bStarted = false;
    bool bEnemyDown = false;
    bool bFinished = false;
    bool bWon = false;
    float Elapsed = 0.f;
    UPROPERTY() TObjectPtr<class ASandboxEnemy> Enemy;
    UPROPERTY() TObjectPtr<class AStaticMeshActor> ExitBeacon;
private:
    UPROPERTY() TObjectPtr<class UStaticMesh> Cube;
    UPROPERTY() TObjectPtr<class UStaticMesh> Cylinder;
    void BuildArena();
    void RunSmokeTest();
    bool bSmokeTest = false;
    float SmokeWait = 0.f;
};
