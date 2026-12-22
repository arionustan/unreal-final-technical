#include "CubeInventory.h"
#include "CubeSlot.h"
#include "EngineUtils.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

UCubeInventory* UCubeInventory::Get(const UObject* WorldContext)
{
	UWorld* W = WorldContext ? WorldContext->GetWorld() : nullptr;
	return W ? W->GetSubsystem<UCubeInventory>() : nullptr;
}

bool UCubeInventory::ShouldCreateSubsystem(UObject* Outer) const
{
	// Only in game worlds (PIE / packaged), not in the editor preview.
	UWorld* W = Cast<UWorld>(Outer);
	return W && W->IsGameWorld();
}

void UCubeInventory::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
	// The C++ HUD is shown only when the C++ slots are used on the level (the Blueprint version has its own HUD).
	for (TActorIterator<ACubeSlot> It(&InWorld); It; ++It) { ShowHud(); break; }
}

void UCubeInventory::Deinitialize()
{
	Remove(Hud);
	Remove(WinScreen);
	Super::Deinitialize();
}

void UCubeInventory::Remove(TSharedPtr<SWidget>& W)
{
	if (W.IsValid() && Viewport.IsValid()) Viewport->RemoveViewportWidgetContent(W.ToSharedRef());
	W.Reset();
}

void UCubeInventory::AddCube()
{
	Count++;
}

bool UCubeInventory::UseCube()
{
	if (Count <= 0) return false;
	Count--;
	return true;
}

void UCubeInventory::ShowHud()
{
	UGameViewportClient* VC = GetWorld() ? GetWorld()->GetGameViewport() : nullptr;
	if (!VC) return;
	Viewport = VC;
	TWeakObjectPtr<UCubeInventory> Self(this);
	// The text is a lambda: Slate asks for it every frame, so the counter always shows the current Count.
	Hud = SNew(SBox).HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(FMargin(30.f, 30.f))
		[
			SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FLinearColor(0.f, 0.f, 0.f, 0.55f)).Padding(FMargin(18.f, 10.f))
			[
				SNew(STextBlock)
				.Font(FCoreStyle::GetDefaultFontStyle("Bold", 26))
				.ColorAndOpacity(FLinearColor(1.f, 0.85f, 0.2f))
				.Text_Lambda([Self]() { return FText::FromString(FString::Printf(TEXT("Cubes: %d"), Self.IsValid() ? Self->Count : 0)); })
			]
		];
	VC->AddViewportWidgetContent(Hud.ToSharedRef(), 10);
}

void UCubeInventory::ShowWinScreen()
{
	if (WinScreen.IsValid() || !Viewport.IsValid()) return;
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	TWeakObjectPtr<UWorld> WeakWorld(GetWorld());

	WinScreen = SNew(SOverlay)
		+ SOverlay::Slot()
		[
			SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FLinearColor(0.f, 0.f, 0.f, 0.6f))
		]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
			[
				SNew(STextBlock).Text(FText::FromString(TEXT("YOU WIN"))).Font(FCoreStyle::GetDefaultFontStyle("Bold", 72)).ColorAndOpacity(FLinearColor(0.3f, 1.f, 0.4f))
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.f, 30.f, 0.f, 0.f))
			[
				SNew(SBox).WidthOverride(260.f).HeightOverride(64.f)
				[
					SNew(SButton).HAlign(HAlign_Center).VAlign(VAlign_Center)
					.OnClicked_Lambda([WeakWorld]()
					{
						// Restart = open the same level again.
						if (UWorld* W = WeakWorld.Get())
						{
							if (APlayerController* P = UGameplayStatics::GetPlayerController(W, 0))
							{
								P->SetShowMouseCursor(false);
								P->SetInputMode(FInputModeGameOnly());
							}
							UGameplayStatics::OpenLevel(W, FName(*UGameplayStatics::GetCurrentLevelName(W, true)));
						}
						return FReply::Handled();
					})
					[
						SNew(STextBlock).Text(FText::FromString(TEXT("Restart"))).Font(FCoreStyle::GetDefaultFontStyle("Bold", 28)).ColorAndOpacity(FLinearColor::Black)
					]
				]
			]
		];
	Viewport->AddViewportWidgetContent(WinScreen.ToSharedRef(), 100);

	if (PC)
	{
		PC->SetShowMouseCursor(true);
		FInputModeUIOnly Mode;
		Mode.SetWidgetToFocus(WinScreen);
		PC->SetInputMode(Mode);
		if (APawn* Pawn = PC->GetPawn()) Pawn->DisableInput(PC);
	}
}
