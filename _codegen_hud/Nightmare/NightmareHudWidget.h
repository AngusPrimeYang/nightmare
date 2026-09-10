// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NightmareHudTypes.h"
#include "NightmareHudWidget.generated.h"

class UBorder;
class UTextBlock;
class UVerticalBox;

/** In-game function bar: color-block stamina, inventory pips, status icons. Built in C++ (no .uasset). */
UCLASS()
class NIGHTMARE_API UNightmareHudWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UNightmareHudWidget(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, Category = "Nightmare|HUD")
	void ApplySnapshot(const FNightmareHudSnapshot& Snapshot);

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

	UPROPERTY()
	TArray<TObjectPtr<UBorder>> StaminaBlockBorders;

	UPROPERTY()
	TArray<TObjectPtr<UBorder>> InventoryFillBorders;

	UPROPERTY()
	TArray<TObjectPtr<UBorder>> InventoryFrameBorders;

	UPROPERTY()
	TArray<TObjectPtr<UBorder>> StatusIconBorders;

	UPROPERTY()
	TObjectPtr<UTextBlock> TestModeText;

	UPROPERTY()
	TObjectPtr<UVerticalBox> TestModePanel;
};
