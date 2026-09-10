// Copyright Epic Games, Inc. All Rights Reserved.

#include "NightmareHudLayout.h"

#include "NightmareInventoryComponent.h"
#include "NightmareItemInstance.h"

FLinearColor UNightmareHudLayout::HeadFillColor()
{
	return FLinearColor(0.08f, 0.95f, 0.72f, 1.0f);
}

FLinearColor UNightmareHudLayout::TailFillColor()
{
	return FLinearColor(0.95f, 0.14f, 0.22f, 1.0f);
}

FLinearColor UNightmareHudLayout::ReservedBlockColor()
{
	return FLinearColor(0.16f, 0.18f, 0.26f, 0.28f);
}

FLinearColor UNightmareHudLayout::DimBlockColor(const FLinearColor& FillColor)
{
	return FLinearColor(FillColor.R * 0.16f, FillColor.G * 0.16f, FillColor.B * 0.16f, 0.42f);
}

FLinearColor UNightmareHudLayout::EmptyInventoryFillColor()
{
	return FLinearColor(0.07f, 0.07f, 0.08f, 0.55f);
}

FLinearColor UNightmareHudLayout::OccupiedInventoryFillColor(ENightmareItemEffectType EffectType)
{
	switch (EffectType)
	{
	case ENightmareItemEffectType::Speed:
		return FLinearColor(0.18f, 0.78f, 0.95f, 1.0f);
	case ENightmareItemEffectType::Jump:
		return FLinearColor(0.95f, 0.58f, 0.16f, 1.0f);
	default:
		return FLinearColor(0.28f, 0.88f, 0.34f, 1.0f);
	}
}

FLinearColor UNightmareHudLayout::InventoryFrameColor(bool bOccupied, bool bSelected)
{
	if (bSelected)
	{
		return FLinearColor(1.0f, 0.86f, 0.18f, 1.0f);
	}
	if (bOccupied)
	{
		return FLinearColor(0.62f, 0.62f, 0.64f, 0.95f);
	}
	return FLinearColor(0.22f, 0.22f, 0.24f, 0.75f);
}

TArray<FNightmareHudStaminaBlock> UNightmareHudLayout::BuildStaminaBlocks(
	float Current,
	float Max,
	int32 ActiveCount,
	int32 ReservedCount)
{
	ActiveCount = FMath::Max(1, ActiveCount);
	ReservedCount = FMath::Max(0, ReservedCount);

	const float SafeMax = FMath::Max(0.0f, Max);
	const float SafeCurrent = FMath::Clamp(Current, 0.0f, SafeMax);
	const float Ratio = (SafeMax > 0.0f) ? (SafeCurrent / SafeMax) : 0.0f;

	int32 FilledCount = 0;
	if (SafeCurrent > 0.0f)
	{
		FilledCount = FMath::Clamp(
			FMath::RoundToInt(Ratio * static_cast<float>(ActiveCount)),
			1,
			ActiveCount);
	}

	TArray<FNightmareHudStaminaBlock> Blocks;
	Blocks.Reserve(ActiveCount + ReservedCount);

	const FLinearColor HeadFill = HeadFillColor();
	const FLinearColor TailFill = TailFillColor();

	for (int32 Index = 0; Index < ActiveCount; ++Index)
	{
		FNightmareHudStaminaBlock Block;
		Block.bReserved = false;
		Block.bIsHead = (Index == 0);
		Block.bIsTail = (Index == ActiveCount - 1);
		Block.bFilled = Index < FilledCount;

		const float T = (ActiveCount <= 1)
			? 0.0f
			: (static_cast<float>(Index) / static_cast<float>(ActiveCount - 1));
		const FLinearColor PositionFill = FLinearColor::LerpUsingHSV(HeadFill, TailFill, T);
		Block.Color = Block.bFilled ? PositionFill : DimBlockColor(PositionFill);
		Blocks.Add(Block);
	}

	const FLinearColor Reserved = ReservedBlockColor();
	for (int32 Index = 0; Index < ReservedCount; ++Index)
	{
		FNightmareHudStaminaBlock Block;
		Block.bReserved = true;
		Block.bIsHead = false;
		Block.bIsTail = false;
		Block.bFilled = false;
		Block.Color = Reserved;
		Blocks.Add(Block);
	}

	return Blocks;
}

TArray<FNightmareHudInventorySlot> UNightmareHudLayout::BuildInventorySlots(
	const TArray<bool>& Occupied,
	const TArray<ENightmareItemEffectType>& Effects,
	int32 SelectedIndex)
{
	TArray<FNightmareHudInventorySlot> Slots;
	const int32 Count = Occupied.Num();
	Slots.Reserve(Count);

	for (int32 Index = 0; Index < Count; ++Index)
	{
		FNightmareHudInventorySlot Slot;
		Slot.bOccupied = Occupied[Index];
		Slot.bSelected = (Index == SelectedIndex);
		Slot.EffectType = Effects.IsValidIndex(Index) ? Effects[Index] : ENightmareItemEffectType::Stamina;
		Slot.FillColor = Slot.bOccupied
			? OccupiedInventoryFillColor(Slot.EffectType)
			: EmptyInventoryFillColor();
		Slot.FrameColor = InventoryFrameColor(Slot.bOccupied, Slot.bSelected);
		Slots.Add(Slot);
	}

	return Slots;
}

void UNightmareHudLayout::ApplyInventoryToInput(
	FNightmareHudBuildInput& Input,
	const UNightmareInventoryComponent* Inventory,
	int32 SelectedIndex)
{
	Input.InventoryOccupied.Reset();
	Input.InventoryEffects.Reset();
	Input.InventoryTestLabels.Reset();
	Input.SelectedInventorySlot = SelectedIndex;

	if (!Inventory)
	{
		return;
	}

	for (int32 Index = 0; Index < Inventory->GetSlotCount(); ++Index)
	{
		const UNightmareItemInstance* Item = Inventory->GetSlotItem(Index);
		Input.InventoryOccupied.Add(Item != nullptr);
		Input.InventoryEffects.Add(Item ? Item->GetEffectType() : ENightmareItemEffectType::Stamina);

		if (Item)
		{
			Input.InventoryTestLabels.Add(FString::Printf(
				TEXT("%s x%d"),
				*Item->GetItemId().ToString(),
				Item->GetRemainingUses()));
		}
		else
		{
			Input.InventoryTestLabels.Add(TEXT("-"));
		}
	}
}

TArray<FNightmareHudStatusIcon> UNightmareHudLayout::BuildStatusIcons(const FNightmareHudBuildInput& Input)
{
	TArray<FNightmareHudStatusIcon> Icons;
	Icons.SetNum(NightmareHudDefaults::StatusIconCount);

	Icons[0].Kind = ENightmareHudStatusIconKind::Speed;
	Icons[0].bActive = Input.bSpeedEffectActive;
	Icons[0].Color = Input.bSpeedEffectActive
		? FLinearColor(0.2f, 0.88f, 1.0f, 1.0f)
		: FLinearColor(0.12f, 0.24f, 0.28f, 0.4f);

	Icons[1].Kind = ENightmareHudStatusIconKind::Jump;
	Icons[1].bActive = Input.bJumpEffectActive;
	Icons[1].Color = Input.bJumpEffectActive
		? FLinearColor(0.95f, 0.55f, 0.14f, 1.0f)
		: FLinearColor(0.28f, 0.16f, 0.08f, 0.4f);

	Icons[2].Kind = ENightmareHudStatusIconKind::Match;
	Icons[2].bActive = true;
	switch (Input.MatchState)
	{
	case ENightmareMatchState::Won:
		Icons[2].Color = FLinearColor(0.95f, 0.84f, 0.18f, 1.0f);
		break;
	case ENightmareMatchState::Failed:
		Icons[2].Color = FLinearColor(0.9f, 0.18f, 0.18f, 1.0f);
		break;
	default:
		Icons[2].Color = FLinearColor(0.28f, 0.82f, 0.4f, 1.0f);
		break;
	}

	Icons[3].Kind = ENightmareHudStatusIconKind::Threat;
	Icons[3].bActive = Input.bHasEnemySpawner && Input.EnemyAliveCount > 0;
	Icons[3].Color = Icons[3].bActive
		? FLinearColor(0.95f, 0.42f, 0.12f, 1.0f)
		: FLinearColor(0.24f, 0.12f, 0.08f, 0.38f);

	Icons[4].Kind = ENightmareHudStatusIconKind::Camera;
	Icons[4].bActive = true;
	if (Input.CameraViewMode == ENightmareCameraViewMode::FirstPerson)
	{
		Icons[4].Color = FLinearColor(0.95f, 0.95f, 1.0f, 1.0f);
	}
	else if (Input.CameraShoulder == ENightmareCameraShoulder::Left)
	{
		Icons[4].Color = FLinearColor(0.55f, 0.72f, 0.95f, 1.0f);
	}
	else
	{
		Icons[4].Color = FLinearColor(0.72f, 0.7f, 0.55f, 1.0f);
	}

	return Icons;
}

TArray<FString> UNightmareHudLayout::BuildTestLines(const FNightmareHudBuildInput& Input)
{
	TArray<FString> Lines;
	if (!Input.bTestMode)
	{
		return Lines;
	}

	Lines.Add(FString::Printf(TEXT("Stamina: %.1f / %.1f"), Input.StaminaCurrent, Input.StaminaMax));

	FString InvLine = FString::Printf(TEXT("Inventory (sel=%d):"), Input.SelectedInventorySlot);
	const int32 SlotCount = Input.InventoryOccupied.Num();
	for (int32 Index = 0; Index < SlotCount; ++Index)
	{
		const bool bSelected = (Index == Input.SelectedInventorySlot);
		const FString Label = Input.InventoryTestLabels.IsValidIndex(Index)
			? Input.InventoryTestLabels[Index]
			: (Input.InventoryOccupied[Index] ? FString(TEXT("item")) : FString(TEXT("-")));
		InvLine += FString::Printf(
			TEXT(" %s[%d]%s%s"),
			bSelected ? TEXT(">") : TEXT(" "),
			Index,
			*Label,
			bSelected ? TEXT("<") : TEXT(""));
	}
	Lines.Add(InvLine);

	Lines.Add(FString::Printf(
		TEXT("Effects: speed=%.1fs jump=%.1fs"),
		Input.SpeedTimeRemaining,
		Input.JumpTimeRemaining));

	switch (Input.MatchState)
	{
	case ENightmareMatchState::Won:
		Lines.Add(TEXT("Match: WON"));
		break;
	case ENightmareMatchState::Failed:
		Lines.Add(TEXT("Match: FAILED"));
		break;
	default:
		Lines.Add(FString::Printf(TEXT("Match: Playing  t=%.1fs"), Input.MatchElapsedSeconds));
		break;
	}

	if (Input.bHasEnemySpawner)
	{
		Lines.Add(FString::Printf(
			TEXT("Enemies: alive=%d  next=%.1fs"),
			Input.EnemyAliveCount,
			Input.EnemyNextSpawnSeconds));
	}
	else
	{
		Lines.Add(TEXT("Enemies: (no spawner)"));
	}

	const TCHAR* ViewLabel = (Input.CameraViewMode == ENightmareCameraViewMode::FirstPerson) ? TEXT("1P") : TEXT("3P");
	const TCHAR* ShoulderLabel = (Input.CameraShoulder == ENightmareCameraShoulder::Left) ? TEXT("L") : TEXT("R");
	Lines.Add(FString::Printf(TEXT("View: %s  Shoulder: %s"), ViewLabel, ShoulderLabel));

	Lines.Add(FString::Printf(
		TEXT("WASD Move  Space Jump  LMB Fire(%.0f/%.0f)  E Collect  1/2/3 Select  F Use  V View  |  Touch enemy=hit"),
		Input.ProjectileSpeed,
		Input.ProjectileDamage));

	return Lines;
}

FNightmareHudSnapshot UNightmareHudLayout::BuildSnapshot(const FNightmareHudBuildInput& Input)
{
	FNightmareHudSnapshot Snapshot;
	Snapshot.bTestMode = Input.bTestMode;
	Snapshot.StaminaBlocks = BuildStaminaBlocks(
		Input.StaminaCurrent,
		Input.StaminaMax,
		Input.StaminaActiveBlocks,
		Input.StaminaReservedBlocks);
	Snapshot.InventorySlots = BuildInventorySlots(
		Input.InventoryOccupied,
		Input.InventoryEffects,
		Input.SelectedInventorySlot);
	Snapshot.StatusIcons = BuildStatusIcons(Input);
	Snapshot.TestLines = BuildTestLines(Input);
	return Snapshot;
}

int32 UNightmareHudLayout::CountFilledStaminaBlocks(const TArray<FNightmareHudStaminaBlock>& Blocks)
{
	int32 Count = 0;
	for (const FNightmareHudStaminaBlock& Block : Blocks)
	{
		if (Block.bFilled && !Block.bReserved)
		{
			++Count;
		}
	}
	return Count;
}
