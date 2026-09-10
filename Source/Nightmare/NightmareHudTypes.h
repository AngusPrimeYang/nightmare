// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "NightmareCameraViewTypes.h"
#include "NightmareItemTypes.h"
#include "NightmareHudTypes.generated.h"

namespace NightmareHudDefaults
{
	/** Discrete stamina pips currently drawn. Extra reserved pips stay empty for future art. */
	static constexpr int32 ActiveStaminaBlocks = 10;
	static constexpr int32 ReservedStaminaBlocks = 4;
	static constexpr int32 StatusIconCount = 5;
}

UENUM(BlueprintType)
enum class ENightmareHudStatusIconKind : uint8
{
	Speed UMETA(DisplayName = "Speed"),
	Jump UMETA(DisplayName = "Jump"),
	Match UMETA(DisplayName = "Match"),
	Threat UMETA(DisplayName = "Threat"),
	Camera UMETA(DisplayName = "Camera")
};

USTRUCT(BlueprintType)
struct NIGHTMARE_API FNightmareHudStaminaBlock
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	FLinearColor Color;

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	bool bFilled;

	/** Leftmost active pip (healthy / start cap). */
	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	bool bIsHead;

	/** Rightmost active pip (danger / end cap). */
	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	bool bIsTail;

	/** Unused future pip; never counts toward fill. */
	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	bool bReserved;

	FNightmareHudStaminaBlock()
		: Color(FLinearColor::Black)
		, bFilled(false)
		, bIsHead(false)
		, bIsTail(false)
		, bReserved(false)
	{
	}
};

USTRUCT(BlueprintType)
struct NIGHTMARE_API FNightmareHudInventorySlot
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	bool bOccupied;

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	bool bSelected;

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	ENightmareItemEffectType EffectType;

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	FLinearColor FillColor;

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	FLinearColor FrameColor;

	FNightmareHudInventorySlot()
		: bOccupied(false)
		, bSelected(false)
		, EffectType(ENightmareItemEffectType::Stamina)
		, FillColor(FLinearColor::Black)
		, FrameColor(FLinearColor::Black)
	{
	}
};

USTRUCT(BlueprintType)
struct NIGHTMARE_API FNightmareHudStatusIcon
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	ENightmareHudStatusIconKind Kind;

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	FLinearColor Color;

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	bool bActive;

	FNightmareHudStatusIcon()
		: Kind(ENightmareHudStatusIconKind::Speed)
		, Color(FLinearColor::Black)
		, bActive(false)
	{
	}
};

USTRUCT(BlueprintType)
struct NIGHTMARE_API FNightmareHudBuildInput
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	float StaminaCurrent;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	float StaminaMax;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	int32 StaminaActiveBlocks;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	int32 StaminaReservedBlocks;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	TArray<bool> InventoryOccupied;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	TArray<ENightmareItemEffectType> InventoryEffects;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	int32 SelectedInventorySlot;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	bool bSpeedEffectActive;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	bool bJumpEffectActive;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	float SpeedTimeRemaining;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	float JumpTimeRemaining;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	ENightmareMatchState MatchState;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	float MatchElapsedSeconds;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	float SurviveDurationSeconds;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	bool bHasEnemySpawner;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	int32 EnemyAliveCount;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	float EnemyNextSpawnSeconds;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	ENightmareCameraViewMode CameraViewMode;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	ENightmareCameraShoulder CameraShoulder;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	float ProjectileSpeed;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	float ProjectileDamage;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	TArray<FString> InventoryTestLabels;

	UPROPERTY(BlueprintReadWrite, Category = "Nightmare|HUD")
	bool bTestMode;

	FNightmareHudBuildInput()
		: StaminaCurrent(0.0f)
		, StaminaMax(0.0f)
		, StaminaActiveBlocks(NightmareHudDefaults::ActiveStaminaBlocks)
		, StaminaReservedBlocks(NightmareHudDefaults::ReservedStaminaBlocks)
		, SelectedInventorySlot(0)
		, bSpeedEffectActive(false)
		, bJumpEffectActive(false)
		, SpeedTimeRemaining(0.0f)
		, JumpTimeRemaining(0.0f)
		, MatchState(ENightmareMatchState::Playing)
		, MatchElapsedSeconds(0.0f)
		, SurviveDurationSeconds(0.0f)
		, bHasEnemySpawner(false)
		, EnemyAliveCount(0)
		, EnemyNextSpawnSeconds(-1.0f)
		, CameraViewMode(ENightmareCameraViewMode::ThirdPerson)
		, CameraShoulder(ENightmareCameraShoulder::Right)
		, ProjectileSpeed(0.0f)
		, ProjectileDamage(0.0f)
		, bTestMode(false)
	{
	}
};

USTRUCT(BlueprintType)
struct NIGHTMARE_API FNightmareHudSnapshot
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	TArray<FNightmareHudStaminaBlock> StaminaBlocks;

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	TArray<FNightmareHudInventorySlot> InventorySlots;

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	TArray<FNightmareHudStatusIcon> StatusIcons;

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	TArray<FString> TestLines;

	UPROPERTY(BlueprintReadOnly, Category = "Nightmare|HUD")
	bool bTestMode;

	FNightmareHudSnapshot()
		: bTestMode(false)
	{
	}
};
