// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "NightmareCameraViewTypes.h"
#include "NightmareHudTypes.h"
#include "NightmareProjectileTypes.h"
#include "NightmareDevCharacter.generated.h"

class UNightmareStaminaComponent;
class UNightmareInventoryComponent;
class UNightmareMatchComponent;
class UNightmarePlayerEffectComponent;
class UNightmareHudWidget;
class UInputComponent;
class UCameraComponent;
class USpringArmComponent;
class UInputMappingContext;
class UInputAction;
class UStaticMeshComponent;
class ANightmareProjectileActor;

/**
 * Dev Character: components + Enhanced Input + P10 select/use + P11 jump + P13 fire projectile + C1 camera view.
 */
UCLASS(Blueprintable)
class NIGHTMARE_API ANightmareDevCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ANightmareDevCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void PawnClientRestart() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintCallable, Category = "Nightmare|Dev")
	void TryCollectNearbyPickups();

	UFUNCTION(BlueprintCallable, Category = "Nightmare|Dev")
	void TryUseSelectedInventorySlot();

	UFUNCTION(BlueprintCallable, Category = "Nightmare|Dev")
	void SelectInventorySlot(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category = "Nightmare|Dev")
	void ResetForNewRound();

	UFUNCTION(BlueprintPure, Category = "Nightmare|Dev")
	int32 GetSelectedInventorySlot() const { return SelectedInventorySlot; }

	UFUNCTION(BlueprintPure, Category = "Nightmare|Dev")
	UNightmareMatchComponent* GetNightmareMatch() const { return Match; }

	UFUNCTION(BlueprintPure, Category = "Nightmare|Dev")
	UNightmarePlayerEffectComponent* GetPlayerEffects() const { return PlayerEffects; }

	UFUNCTION(BlueprintPure, Category = "Nightmare|Dev")
	bool IsLookYInverted() const { return bInvertLookY; }

	UFUNCTION(BlueprintPure, Category = "Nightmare|Dev")
	static float ComputeLookPitchInput(float MouseY, bool bInvertY);

	/** P13: spawns configured projectile along view direction. */
	UFUNCTION(BlueprintCallable, Category = "Nightmare|Dev")
	void TryFireProjectile();

	UFUNCTION(BlueprintPure, Category = "Nightmare|Dev")
	float GetProjectileSpeed() const { return ProjectileSpeed; }

	UFUNCTION(BlueprintPure, Category = "Nightmare|Dev")
	float GetProjectileDamage() const { return ProjectileDamage; }

	UFUNCTION(BlueprintCallable, Category = "Nightmare|Camera")
	void ApplyCameraView();

	UFUNCTION(BlueprintCallable, Category = "Nightmare|Camera")
	void ToggleCameraView();

	UFUNCTION(BlueprintCallable, Category = "Nightmare|Camera")
	void SetCameraViewMode(ENightmareCameraViewMode NewMode);

	UFUNCTION(BlueprintCallable, Category = "Nightmare|Camera")
	void SetCameraShoulder(ENightmareCameraShoulder NewShoulder);

	UFUNCTION(BlueprintPure, Category = "Nightmare|Camera")
	ENightmareCameraViewMode GetCameraViewMode() const { return CameraViewMode; }

	UFUNCTION(BlueprintPure, Category = "Nightmare|Camera")
	ENightmareCameraShoulder GetCameraShoulder() const { return CameraShoulder; }

	UFUNCTION(BlueprintPure, Category = "Nightmare|Camera")
	USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	UFUNCTION(BlueprintPure, Category = "Nightmare|Camera")
	bool IsViewHidingOwnerMesh() const;

	UFUNCTION(BlueprintPure, Category = "Nightmare|HUD")
	bool IsTestModeHud() const { return bTestModeHud; }

	UFUNCTION(BlueprintCallable, Category = "Nightmare|HUD")
	void SetTestModeHud(bool bEnabled);

	UFUNCTION(BlueprintPure, Category = "Nightmare|HUD")
	FNightmareHudBuildInput BuildHudInput() const;

protected:
	virtual void BeginPlay() override;

	void EnsureInputAssets();
	void AddMappingContext();
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartJump();
	void StopJump();
	void SelectSlot0();
	void SelectSlot1();
	void SelectSlot2();
	void DrawDevStatusHud();
	void EnsureStatusHudWidget();
	void RefreshStatusHud();
	void ClampSelectedInventorySlot();
	void SyncProjectileDefaultsFromBaselines();
	bool IsGameplaySimulationActive() const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UNightmareStaminaComponent> Stamina;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UNightmareInventoryComponent> Inventory;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UNightmareMatchComponent> Match;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UNightmarePlayerEffectComponent> PlayerEffects;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Graybox")
	TObjectPtr<UStaticMeshComponent> GrayboxBody;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Graybox")
	TObjectPtr<UStaticMeshComponent> GrayboxHead;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Dev", meta = (ClampMin = "50.0"))
	float CollectRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Dev")
	bool bInvertLookY;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nightmare|Dev")
	int32 SelectedInventorySlot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|HUD")
	bool bTestModeHud;

	UPROPERTY()
	TObjectPtr<UNightmareHudWidget> StatusHudWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Projectile")
	TSubclassOf<ANightmareProjectileActor> ProjectileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Projectile", meta = (ClampMin = "0.0"))
	float ProjectileSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Projectile", meta = (ClampMin = "0.0"))
	float ProjectileDamage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Projectile")
	ENightmareProjectileTrajectory ProjectileTrajectory;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Projectile", meta = (ClampMin = "0.0"))
	FVector ProjectileHalfExtents;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Projectile", meta = (ClampMin = "0.0"))
	float ProjectileSpawnForwardOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Camera")
	ENightmareCameraViewMode CameraViewMode;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Camera")
	ENightmareCameraShoulder CameraShoulder;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Camera", meta = (ClampMin = "0.0"))
	float ThirdPersonArmLength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Camera")
	FVector ThirdPersonSocketOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nightmare|Camera")
	FVector FirstPersonEyeOffset;

	UPROPERTY()
	TObjectPtr<UInputMappingContext> MappingContext;

	UPROPERTY()
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY()
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY()
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY()
	TObjectPtr<UInputAction> CollectAction;

	UPROPERTY()
	TObjectPtr<UInputAction> UseSelectedSlotAction;

	UPROPERTY()
	TObjectPtr<UInputAction> SelectSlot0Action;

	UPROPERTY()
	TObjectPtr<UInputAction> SelectSlot1Action;

	UPROPERTY()
	TObjectPtr<UInputAction> SelectSlot2Action;

	UPROPERTY()
	TObjectPtr<UInputAction> FireAction;

	UPROPERTY()
	TObjectPtr<UInputAction> ToggleViewAction;
};
