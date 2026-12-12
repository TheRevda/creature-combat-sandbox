#include "SandboxHUD.h"
#include "SandboxFighter.h"
#include "SandboxGameMode.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

void ASandboxHUD::Label(const FString& Text,float X,float Y,FLinearColor Color,float Scale)
{
    DrawText(Text,Color,X,Y,GEngine->GetMediumFont(),Scale,false);
}
void ASandboxHUD::Bar(const FString& Name,float Value,float Maximum,float X,float Y,FLinearColor Color)
{
    DrawRect(FLinearColor(.02f,.04f,.07f,.9f),X,Y,300,62);
    Label(FString::Printf(TEXT("%s  %.0f / %.0f"),*Name,Value,Maximum),X+12,Y+8,FLinearColor::White);
    DrawRect(FLinearColor(.12f,.16f,.2f),X+12,Y+39,276,10);
    DrawRect(Color,X+12,Y+39,276*FMath::Clamp(Value/Maximum,0.f,1.f),10);
}
void ASandboxHUD::DrawHUD()
{
    Super::DrawHUD();
    if(!Canvas) return;
    ASandboxGameMode* Mode=Cast<ASandboxGameMode>(GetWorld()->GetAuthGameMode());
    ASandboxFighter* Player=Cast<ASandboxFighter>(UGameplayStatics::GetPlayerCharacter(this,0));
    if(!Mode || !Player) return;
    const float W=Canvas->SizeX,H=Canvas->SizeY;
    const FLinearColor Gold(.95f,.76f,.4f),Teal(.12f,.85f,.65f);
    DrawRect(FLinearColor(.015f,.025f,.05f,.86f),0,0,W,86);
    Label(TEXT("CREATURE COMBAT SANDBOX"),24,22,Gold,1.2f);
    Label(Mode->bEnemyDown ? TEXT("Reach the green beacon and press F to extract") : TEXT("Defeat the sentinel. Leave its marked attack zone before impact."),24,54,FLinearColor::White,.9f);
    Bar(TEXT("LIFE"),Player->Health,Player->MaxHealth,24,H-100,FLinearColor(.9f,.25f,.2f));
    Bar(TEXT("STAMINA"),static_cast<float>(Player->Stamina.Value),100,340,H-100,Teal);
    DrawRect(FLinearColor(.015f,.025f,.05f,.9f),W-364,H-118,340,92);
    Label(FString::Printf(TEXT("Q  Lunge  [25]  %s"),Player->LungeCooldown>0 ? *FString::Printf(TEXT("%.1fs"),Player->LungeCooldown) : TEXT("READY")),W-340,H-104,Gold,.9f);
    Label(FString::Printf(TEXT("E  Pulse   [40]  %s"),Player->PulseCooldown>0 ? *FString::Printf(TEXT("%.1fs"),Player->PulseCooldown) : TEXT("READY")),W-340,H-74,Teal,.9f);
    Label(TEXT("WASD move | Mouse look | LMB/J bite | Shift sprint | Space dodge | Esc pause | R restart"),24,H-25,FLinearColor(.75f,.83f,.88f),.75f);
    DrawLine(W*.5f-5,H*.5f,W*.5f+5,H*.5f,FLinearColor::White);
    DrawLine(W*.5f,H*.5f-5,W*.5f,H*.5f+5,FLinearColor::White);
    if(Mode->Enemy && !Mode->bEnemyDown)
    {
        const FVector P=Project(Mode->Enemy->GetActorLocation()+FVector(0,0,150));
        if(P.Z>0)
        {
            DrawRect(FLinearColor(.04f,.06f,.08f),P.X-70,P.Y,140,8);
            DrawRect(FLinearColor(.9f,.3f,.17f),P.X-70,P.Y,140*Mode->Enemy->Health/Mode->Enemy->MaxHealth,8);
            Label(Mode->Enemy->Windup>=0 ? TEXT("ATTACK INCOMING") : Mode->Enemy->Slowed>0 ? TEXT("SLOWED / DISRUPTED") : TEXT("SENTINEL"),P.X-70,P.Y-24,Gold,.75f);
        }
    }
    const bool Paused=UGameplayStatics::IsGamePaused(this);
    if(!Mode->bStarted || Mode->bFinished || Paused)
    {
        const float X=W*.5f-310,Y=H*.5f-140;
        DrawRect(FLinearColor(.015f,.025f,.05f,.94f),X,Y,620,280);
        const FString Title=Paused ? TEXT("PAUSED") : Mode->bFinished ? Mode->bWon ? TEXT("ENCOUNTER COMPLETE") : TEXT("YOU FELL") : TEXT("CREATURE COMBAT SANDBOX");
        Label(Title,X+26,Y+24,Gold,1.25f);
        if(!Mode->bStarted)
        {
            Label(TEXT("Manage stamina. Read the enemy's attack warning."),X+26,Y+79,FLinearColor::White,.95f);
            Label(TEXT("Q lunges forward. E interrupts and slows nearby enemies."),X+26,Y+115,Teal,.85f);
            Label(TEXT("Press ENTER to begin"),X+26,Y+173,Gold,1.1f);
        }
        else
        {
            Label(FString::Printf(TEXT("Encounter time: %.1f seconds"),Mode->Elapsed),X+26,Y+86,FLinearColor::White);
            Label(Paused ? TEXT("Esc to resume | R to restart") : TEXT("Press R to try again"),X+26,Y+160,Teal);
        }
        Label(TEXT("Original C++ prototype | Unreal Engine 5.7"),X+26,Y+232,FLinearColor(.6f,.7f,.78f),.8f);
    }
}
