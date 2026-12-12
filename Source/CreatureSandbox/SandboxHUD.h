#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "SandboxHUD.generated.h"

UCLASS()
class CREATURESANDBOX_API ASandboxHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
private:
    void Label(const FString& Text, float X, float Y, FLinearColor Color, float Scale = 1.f);
    void Bar(const FString& Name, float Value, float Maximum, float X, float Y, FLinearColor Color);
};
