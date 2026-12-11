#include "SandboxGameMode.h"
#include "SandboxFighter.h"
#include "SandboxHUD.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

ASandboxGameMode::ASandboxGameMode()
{
    DefaultPawnClass=ASandboxFighter::StaticClass();
    HUDClass=ASandboxHUD::StaticClass();
    PrimaryActorTick.bCanEverTick=true;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    Cube=CubeAsset.Object; Cylinder=CylinderAsset.Object;
}

void ASandboxGameMode::BeginPlay()
{
    Super::BeginPlay();
    BuildArena();
#if !UE_BUILD_SHIPPING
    bSmokeTest=FParse::Param(FCommandLine::Get(),TEXT("SandboxSmokeTest"));
#endif
    FActorSpawnParameters Spawn;
    Spawn.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
    Enemy=GetWorld()->SpawnActor<ASandboxEnemy>(FVector(650,0,100),FRotator(0,180,0),Spawn);
    if (ASandboxFighter* Player=Cast<ASandboxFighter>(UGameplayStatics::GetPlayerCharacter(this,0)))
    {
        Player->SetActorLocation(FVector(-700,0,100));
        if (APlayerController* PC=Cast<APlayerController>(Player->GetController())) PC->SetControlRotation(FRotator(-28,0,0));
    }
}

void ASandboxGameMode::BuildArena()
{
    UMaterialInterface* Surface=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Materials/M_Surface.M_Surface"));
    auto Block=[&](FVector Location,FVector Scale,FLinearColor Color,UStaticMesh* Mesh=nullptr)
    {
        AStaticMeshActor* Actor=GetWorld()->SpawnActor<AStaticMeshActor>(Location,FRotator::ZeroRotator);
        UStaticMeshComponent* Component=Actor->GetStaticMeshComponent();
        Component->SetMobility(EComponentMobility::Movable);
        Component->SetStaticMesh(Mesh ? Mesh : Cube.Get());
        Component->SetWorldScale3D(Scale);
        Component->SetCollisionProfileName(TEXT("BlockAll"));
        if (Surface)
        {
            UMaterialInstanceDynamic* Mat=UMaterialInstanceDynamic::Create(Surface,Actor);
            Mat->SetVectorParameterValue(TEXT("Tint"),Color); Component->SetMaterial(0,Mat);
        }
        return Actor;
    };
    Block(FVector(0,0,-25),FVector(32,24,.5),FLinearColor(.11f,.15f,.19f));
    for(int X=0;X<8;++X) for(int Y=0;Y<6;++Y)
        Block(FVector(-1400+X*400,-1000+Y*400,1),FVector(3.98f,3.98f,.02f),(X+Y)%2 ? FLinearColor(.16f,.22f,.24f) : FLinearColor(.12f,.18f,.2f));
    for(int Side : {-1,1})
    {
        Block(FVector(0,Side*1250,80),FVector(32,.2f,1.6f),FLinearColor(.24f,.31f,.34f));
        Block(FVector(Side*1650,0,80),FVector(.2f,25,1.6f),FLinearColor(.24f,.31f,.34f));
        Block(FVector(0,Side*750,150),FVector(1.4f,1.4f,3),FLinearColor(.45f,.37f,.22f),Cylinder.Get());
    }
    ExitBeacon=Block(FVector(1250,0,35),FVector(1.4f,1.4f,.7f),FLinearColor(.2f,.3f,.32f),Cylinder.Get());
    GetWorld()->SpawnActor<ASkyAtmosphere>();
    ADirectionalLight* Sun=GetWorld()->SpawnActor<ADirectionalLight>(FVector(0,0,500),FRotator(-45,-35,0));
    Sun->GetLightComponent()->SetMobility(EComponentMobility::Movable);
    UDirectionalLightComponent* SunLight=CastChecked<UDirectionalLightComponent>(Sun->GetLightComponent());
    SunLight->SetIntensity(4.f);
    SunLight->SetAtmosphereSunLight(true);
    ASkyLight* Sky=GetWorld()->SpawnActor<ASkyLight>();
    Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
    Sky->GetLightComponent()->SetIntensity(1.5f);
    Sky->GetLightComponent()->SetRealTimeCapture(true);
}

void ASandboxGameMode::Tick(float Dt)
{
    Super::Tick(Dt);
    if(bSmokeTest)
    {
        SmokeWait+=Dt;
        if(SmokeWait>.5f) { bSmokeTest=false; RunSmokeTest(); }
    }
    if(bStarted && !bFinished) Elapsed+=Dt;
}
void ASandboxGameMode::StartEncounter() { if(!bFinished) bStarted=true; }
void ASandboxGameMode::EnemyDefeated()
{
    bEnemyDown=true;
    if(ExitBeacon)
    {
        UMaterialInterface* Glow=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Materials/M_Glow.M_Glow"));
        if(Glow)
        {
            UMaterialInstanceDynamic* Mat=UMaterialInstanceDynamic::Create(Glow,this);
            Mat->SetVectorParameterValue(TEXT("Tint"),FLinearColor(.04f,1.f,.5f));
            ExitBeacon->GetStaticMeshComponent()->SetMaterial(0,Mat);
        }
    }
}
void ASandboxGameMode::Interact()
{
    if(!bStarted || bFinished || !bEnemyDown || !ExitBeacon) return;
    ACharacter* Player=UGameplayStatics::GetPlayerCharacter(this,0);
    if(Player && FVector::Dist2D(Player->GetActorLocation(),ExitBeacon->GetActorLocation())<230)
    { bFinished=true; bWon=true; }
}
void ASandboxGameMode::Restart() { UGameplayStatics::SetGamePaused(this,false); UGameplayStatics::OpenLevel(this,TEXT("Arena")); }
void ASandboxGameMode::TogglePause() { UGameplayStatics::SetGamePaused(this,!UGameplayStatics::IsGamePaused(this)); }
