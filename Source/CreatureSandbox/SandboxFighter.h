#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CombatRules.h"
#include "SandboxFighter.generated.h"

UCLASS()
class CREATURESANDBOX_API ASandboxFighter : public ACharacter
{
    GENERATED_BODY()
public:
    ASandboxFighter();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    void ReceiveHit(float Amount);
    void ApplyPulse();
    void Attack();
    void Lunge();
    void Pulse();
    void Dodge();
    float Health = 100.f;
    float MaxHealth = 100.f;
    float LungeCooldown = 0.f;
    float PulseCooldown = 0.f;
    float DodgeCooldown = 0.f;
    float Invulnerable = 0.f;
    float Slowed = 0.f;
    float Windup = -1.f;
    bool bEnemy = false;
    SandboxRules::Stamina Stamina;
private:
    UPROPERTY() TObjectPtr<class USpringArmComponent> SpringArm;
    UPROPERTY() TObjectPtr<class UCameraComponent> Camera;
    UPROPERTY() TArray<TObjectPtr<class UStaticMeshComponent>> BodyParts;
    UPROPERTY() TObjectPtr<class UStaticMeshComponent> WarningDisc;
    UPROPERTY() TObjectPtr<class UMaterialInstanceDynamic> Skin;
    float AttackCooldown = 0.f;
    float Recovery = 0.f;
    float WalkTime = 0.f;
    bool bSprint = false;
    FVector LockedTarget = FVector::ZeroVector;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void Look(float Value);
    void SprintOn();
    void SprintOff();
    bool CanAct() const;
    void HitOpponent(float Damage, float Reach);
};

UCLASS()
class CREATURESANDBOX_API ASandboxEnemy : public ASandboxFighter
{
    GENERATED_BODY()
public:
    ASandboxEnemy();
};
