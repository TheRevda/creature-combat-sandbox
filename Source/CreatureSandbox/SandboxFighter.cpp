#include "SandboxFighter.h"
#include "SandboxGameMode.h"
#include "AIController.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

ASandboxFighter::ASandboxFighter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(42.f, 88.f);
    GetCharacterMovement()->MaxWalkSpeed = 460.f;
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.f;
    GetCharacterMovement()->AirControl = .3f;
    bUseControllerRotationYaw = true;
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
    SpringArm->SetupAttachment(GetRootComponent());
    SpringArm->TargetArmLength = 650.f;
    SpringArm->SocketOffset = FVector(0, 0, 130);
    SpringArm->bUsePawnControlRotation = true;
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(SpringArm);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    const FVector Positions[] = {FVector(0,0,-5),FVector(85,0,20),FVector(-110,0,-2),FVector(45,-35,-52),FVector(45,35,-52),FVector(-45,-35,-52),FVector(-45,35,-52),FVector(108,-22,33),FVector(108,22,33)};
    const FVector Scales[] = {FVector(1.6,.8,.7),FVector(.75,.6,.55),FVector(1.4,.22,.22),FVector(.24,.24,.65),FVector(.24,.24,.65),FVector(.24,.24,.65),FVector(.24,.24,.65),FVector(.12),FVector(.12)};
    for (int32 Index = 0; Index < UE_ARRAY_COUNT(Positions); ++Index)
    {
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Body%d"), Index));
        Part->SetupAttachment(GetRootComponent());
        Part->SetStaticMesh(Sphere.Object);
        Part->SetRelativeLocation(Positions[Index]);
        Part->SetRelativeScale3D(Scales[Index]);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        BodyParts.Add(Part);
    }
    WarningDisc = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AttackWarning"));
    WarningDisc->SetupAttachment(GetRootComponent());
    WarningDisc->SetStaticMesh(Cylinder.Object);
    WarningDisc->SetAbsolute(true, true, true);
    WarningDisc->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    WarningDisc->SetHiddenInGame(true);
}

ASandboxEnemy::ASandboxEnemy()
{
    bEnemy = true;
    MaxHealth = Health = 160.f;
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    bUseControllerRotationYaw = false;
}

void ASandboxFighter::BeginPlay()
{
    Super::BeginPlay();
    UMaterialInterface* Surface = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Materials/M_Surface.M_Surface"));
    UMaterialInterface* Glow = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Materials/M_Glow.M_Glow"));
    if (Surface)
    {
        Skin = UMaterialInstanceDynamic::Create(Surface, this);
        Skin->SetVectorParameterValue(TEXT("Tint"), bEnemy ? FLinearColor(.7f,.18f,.1f) : FLinearColor(.04f,.5f,.4f));
        for (int32 Index=0; Index<BodyParts.Num(); ++Index)
        {
            if (Index < 7) BodyParts[Index]->SetMaterial(0, Skin);
            else
            {
                UMaterialInstanceDynamic* Eye = UMaterialInstanceDynamic::Create(Surface, this);
                Eye->SetVectorParameterValue(TEXT("Tint"), FLinearColor(.9f,.85f,.6f));
                BodyParts[Index]->SetMaterial(0, Eye);
            }
        }
    }
    if (Glow)
    {
        UMaterialInstanceDynamic* Warning = UMaterialInstanceDynamic::Create(Glow, this);
        Warning->SetVectorParameterValue(TEXT("Tint"), FLinearColor(1.f,.16f,.02f));
        WarningDisc->SetMaterial(0, Warning);
    }
    if (!bEnemy)
    {
        SetActorLocation(FVector(-700,0,100));
        if (APlayerController* PC=Cast<APlayerController>(GetController()))
        {
            PC->SetControlRotation(FRotator(-28,0,0));
            PC->bShowMouseCursor = false;
        }
    }
}

bool ASandboxFighter::CanAct() const
{
    const ASandboxGameMode* Mode=Cast<ASandboxGameMode>(GetWorld()->GetAuthGameMode());
    return Mode && Mode->bStarted && !Mode->bFinished && Health > 0;
}

void ASandboxFighter::Tick(float Dt)
{
    Super::Tick(Dt);
    if (!CanAct()) return;
    AttackCooldown=FMath::Max(0.f,AttackCooldown-Dt);
    LungeCooldown=FMath::Max(0.f,LungeCooldown-Dt);
    PulseCooldown=FMath::Max(0.f,PulseCooldown-Dt);
    DodgeCooldown=FMath::Max(0.f,DodgeCooldown-Dt);
    Invulnerable=FMath::Max(0.f,Invulnerable-Dt);
    Slowed=FMath::Max(0.f,Slowed-Dt);
    WalkTime+=Dt;
    const float Movement=FMath::Clamp(GetVelocity().Size2D()/460.f,0.f,1.5f);
    for (int32 Index=3; Index<7; ++Index)
        BodyParts[Index]->SetRelativeRotation(FRotator(FMath::Sin(WalkTime*11.f+Index*PI)*Movement*25.f,0,0));
    if (!bEnemy)
    {
        ResolveLungeContact(Dt);
        const bool Moving=GetLastMovementInputVector().SizeSquared()>.01;
        const bool Sprinting=bSprint && Moving && Stamina.Spend(20.0*Dt);
        GetCharacterMovement()->MaxWalkSpeed=Sprinting ? 720.f : 460.f;
        if (!Sprinting && (!bSprint || !Moving)) Stamina.Regenerate(Dt,16.0);
        return;
    }
    ASandboxFighter* Player=Cast<ASandboxFighter>(UGameplayStatics::GetPlayerCharacter(this,0));
    if (!Player) return;
    GetCharacterMovement()->MaxWalkSpeed=Slowed>0 ? 150.f : 320.f;
    Recovery=FMath::Max(0.f,Recovery-Dt);
    if (Windup>=0)
    {
        GetCharacterMovement()->StopMovementImmediately();
        Windup-=Dt;
        if (Windup<=0)
        {
            if (SandboxRules::InTelegraph(Player->GetActorLocation().X,Player->GetActorLocation().Y,LockedTarget.X,LockedTarget.Y,190) && HasClearAttack(Player)) Player->ReceiveHit(22);
            WarningDisc->SetHiddenInGame(true);
            Windup=-1; Recovery=1.3f;
        }
        return;
    }
    if (Recovery>0) return;
    FVector Direction=Player->GetActorLocation()-GetActorLocation(); Direction.Z=0;
    if (Direction.Size2D()<240.f && HasClearAttack(Player))
    {
        LockedTarget=Player->GetActorLocation(); LockedTarget.Z=5;
        WarningDisc->SetWorldLocation(LockedTarget);
        WarningDisc->SetWorldScale3D(FVector(3.8f,3.8f,.02f));
        WarningDisc->SetHiddenInGame(false);
        Windup=.9f;
    }
    else
    {
        ChaseTarget(Player->GetActorLocation(),Dt);
    }
}

void ASandboxFighter::ReceiveHit(float Amount)
{
    if (!CanAct() || Invulnerable>0 || !FMath::IsFinite(Amount) || Amount<=0) return;
    Health=FMath::Max(0.f,Health-Amount);
    if (Health>0) return;
    WarningDisc->SetHiddenInGame(true);
    ASandboxGameMode* Mode=Cast<ASandboxGameMode>(GetWorld()->GetAuthGameMode());
    if (bEnemy)
    {
        Mode->EnemyDefeated();
        SetActorHiddenInGame(true); SetActorEnableCollision(false);
    }
    else { Mode->bFinished=true; Mode->bWon=false; }
}

void ASandboxFighter::ApplyPulse()
{
    Slowed=3.f; Windup=-1.f; Recovery=1.2f;
    WarningDisc->SetHiddenInGame(true);
    ReceiveHit(20);
}

void ASandboxFighter::HitOpponent(float Damage,float Reach)
{
    ASandboxGameMode* Mode=Cast<ASandboxGameMode>(GetWorld()->GetAuthGameMode());
    if (!Mode || !Mode->Enemy || Mode->bEnemyDown) return;
    FVector To=Mode->Enemy->GetActorLocation()-GetActorLocation(); To.Z=0;
    if (FVector::Dist(GetActorLocation(),Mode->Enemy->GetActorLocation())<=Reach && FVector::DotProduct(GetActorForwardVector(),To.GetSafeNormal())>.25f && HasClearAttack(Mode->Enemy))
        Mode->Enemy->ReceiveHit(Damage);
}

void ASandboxFighter::Attack() { if (CanAct() && AttackCooldown<=0) { AttackCooldown=.4f; HitOpponent(18,260); } }
void ASandboxFighter::Lunge()
{
    if (!CanAct() || LungeCooldown>0 || !Stamina.Spend(25)) return;
    LungeCooldown=4; Invulnerable=.15f;
    DrawDebugLine(GetWorld(),GetActorLocation(),GetActorLocation()+GetActorForwardVector()*450,FColor::Orange,false,.3f,0,5.f);
    LungeRemaining=.35f;
    LungePrevious=GetActorLocation();
    LungeDirection=GetActorForwardVector();
    LaunchCharacter(GetActorForwardVector()*850+FVector(0,0,80),true,true);
}
void ASandboxFighter::Pulse()
{
    if (!CanAct() || PulseCooldown>0 || !Stamina.Spend(40)) return;
    PulseCooldown=7;
    DrawDebugSphere(GetWorld(),GetActorLocation(),650,24,FColor::Cyan,false,.4f,0,3.f);
    ASandboxGameMode* Mode=Cast<ASandboxGameMode>(GetWorld()->GetAuthGameMode());
    if (Mode->Enemy && FVector::Dist(GetActorLocation(),Mode->Enemy->GetActorLocation())<650 && !Mode->bEnemyDown && HasClearAttack(Mode->Enemy)) Mode->Enemy->ApplyPulse();
}
void ASandboxFighter::Dodge()
{
    if (!CanAct() || DodgeCooldown>0 || !Stamina.Spend(20)) return;
    DodgeCooldown=1.2f; Invulnerable=.28f;
    LungeRemaining=0;
    FVector Direction=GetLastMovementInputVector().GetSafeNormal();
    if (Direction.IsNearlyZero()) Direction=GetActorForwardVector();
    LaunchCharacter(Direction*950+FVector(0,0,40),true,true);
}
void ASandboxFighter::MoveForward(float Value) { if(CanAct() && Controller) AddMovementInput(FRotationMatrix(FRotator(0,Controller->GetControlRotation().Yaw,0)).GetUnitAxis(EAxis::X),Value); }
void ASandboxFighter::MoveRight(float Value) { if(CanAct() && Controller) AddMovementInput(FRotationMatrix(FRotator(0,Controller->GetControlRotation().Yaw,0)).GetUnitAxis(EAxis::Y),Value); }
void ASandboxFighter::Turn(float Value) { if(!bEnemy) AddControllerYawInput(Value); }
void ASandboxFighter::Look(float Value) { if(!bEnemy) AddControllerPitchInput(Value); }
void ASandboxFighter::SprintOn() { bSprint=true; }
void ASandboxFighter::SprintOff() { bSprint=false; }

void ASandboxFighter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis("Forward",this,&ASandboxFighter::MoveForward);
    Input->BindAxis("Right",this,&ASandboxFighter::MoveRight);
    Input->BindAxis("Turn",this,&ASandboxFighter::Turn);
    Input->BindAxis("Look",this,&ASandboxFighter::Look);
    Input->BindAction("Attack",IE_Pressed,this,&ASandboxFighter::Attack);
    Input->BindAction("Lunge",IE_Pressed,this,&ASandboxFighter::Lunge);
    Input->BindAction("Pulse",IE_Pressed,this,&ASandboxFighter::Pulse);
    Input->BindAction("Dodge",IE_Pressed,this,&ASandboxFighter::Dodge);
    Input->BindAction("Sprint",IE_Pressed,this,&ASandboxFighter::SprintOn);
    Input->BindAction("Sprint",IE_Released,this,&ASandboxFighter::SprintOff);
    if (ASandboxGameMode* Mode=Cast<ASandboxGameMode>(GetWorld()->GetAuthGameMode()))
    {
        Input->BindAction("Start",IE_Pressed,Mode,&ASandboxGameMode::StartEncounter).bExecuteWhenPaused=true;
        Input->BindAction("Interact",IE_Pressed,Mode,&ASandboxGameMode::Interact);
        Input->BindAction("Restart",IE_Pressed,Mode,&ASandboxGameMode::Restart).bExecuteWhenPaused=true;
        Input->BindAction("Pause",IE_Pressed,Mode,&ASandboxGameMode::TogglePause).bExecuteWhenPaused=true;
    }
}
