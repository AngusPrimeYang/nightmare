// Copyright Epic Games, Inc. All Rights Reserved.

#if WITH_DEV_AUTOMATION_TESTS

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Misc/AutomationTest.h"
#include "NightmareCameraViewTypes.h"
#include "NightmareDevCharacter.h"
#include "UObject/Package.h"

BEGIN_DEFINE_SPEC(FNightmareCameraViewSpec,
	"Nightmare.CameraView",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
END_DEFINE_SPEC(FNightmareCameraViewSpec)

void FNightmareCameraViewSpec::Define()
{
	Describe("FNightmareCameraViewPose::Compute", [this]()
	{
		It("uses right-shoulder Y positive for ThirdPerson Right", [this]()
		{
			const FVector RightOffset(0.0f, 70.0f, 55.0f);
			const FVector Eye(12.0f, 0.0f, 64.0f);
			const FNightmareCameraViewPose Pose = FNightmareCameraViewPose::Compute(
				ENightmareCameraViewMode::ThirdPerson,
				ENightmareCameraShoulder::Right,
				400.0f,
				RightOffset,
				Eye);
			TestEqual(TEXT("arm"), Pose.TargetArmLength, 400.0f);
			TestEqual(TEXT("socket"), Pose.SocketOffset, RightOffset);
			TestTrue(TEXT("socket Y > 0"), Pose.SocketOffset.Y > 0.0f);
			TestFalse(TEXT("hide mesh"), Pose.bHideOwnerMesh);
			TestTrue(TEXT("orient"), Pose.bOrientRotationToMovement);
			TestFalse(TEXT("controller yaw"), Pose.bUseControllerRotationYaw);
			TestTrue(TEXT("collision"), Pose.bDoCollisionTest);
		});

		It("negates ThirdPersonSocketOffset.Y for Left shoulder", [this]()
		{
			const FVector RightOffset(0.0f, 70.0f, 55.0f);
			const FVector Eye(12.0f, 0.0f, 64.0f);
			const FNightmareCameraViewPose Right = FNightmareCameraViewPose::Compute(
				ENightmareCameraViewMode::ThirdPerson,
				ENightmareCameraShoulder::Right,
				400.0f,
				RightOffset,
				Eye);
			const FNightmareCameraViewPose Left = FNightmareCameraViewPose::Compute(
				ENightmareCameraViewMode::ThirdPerson,
				ENightmareCameraShoulder::Left,
				400.0f,
				RightOffset,
				Eye);
			TestEqual(TEXT("left Y"), static_cast<float>(Left.SocketOffset.Y), -static_cast<float>(Right.SocketOffset.Y));
			TestEqual(TEXT("left X"), static_cast<float>(Left.SocketOffset.X), static_cast<float>(Right.SocketOffset.X));
			TestEqual(TEXT("left Z"), static_cast<float>(Left.SocketOffset.Z), static_cast<float>(Right.SocketOffset.Z));
		});

		It("uses eye offset arm length 0 and hides mesh for FirstPerson", [this]()
		{
			const FVector RightOffset(0.0f, 70.0f, 55.0f);
			const FVector Eye(12.0f, 0.0f, 64.0f);
			const FNightmareCameraViewPose Pose = FNightmareCameraViewPose::Compute(
				ENightmareCameraViewMode::FirstPerson,
				ENightmareCameraShoulder::Right,
				400.0f,
				RightOffset,
				Eye);
			TestEqual(TEXT("arm"), Pose.TargetArmLength, 0.0f);
			TestEqual(TEXT("eye"), Pose.SocketOffset, Eye);
			TestTrue(TEXT("hide mesh"), Pose.bHideOwnerMesh);
			TestFalse(TEXT("orient"), Pose.bOrientRotationToMovement);
			TestTrue(TEXT("controller yaw"), Pose.bUseControllerRotationYaw);
			TestFalse(TEXT("collision"), Pose.bDoCollisionTest);
		});
	});

	Describe("ANightmareDevCharacter camera view", [this]()
	{
		It("defaults to ThirdPerson Right with shoulder offset applied", [this]()
		{
			ANightmareDevCharacter* Dev = NewObject<ANightmareDevCharacter>(GetTransientPackage());
			TestNotNull(TEXT("dev"), Dev);
			TestEqual(
				TEXT("mode"),
				static_cast<uint8>(Dev->GetCameraViewMode()),
				static_cast<uint8>(ENightmareCameraViewMode::ThirdPerson));
			TestEqual(
				TEXT("shoulder"),
				static_cast<uint8>(Dev->GetCameraShoulder()),
				static_cast<uint8>(ENightmareCameraShoulder::Right));
			TestNotNull(TEXT("boom"), Dev->GetCameraBoom());
			TestEqual(TEXT("arm"), Dev->GetCameraBoom()->TargetArmLength, 400.0f);
			TestEqual(TEXT("socket"), Dev->GetCameraBoom()->SocketOffset, FVector(0.0f, 70.0f, 55.0f));
			TestTrue(TEXT("socket Y > 0"), Dev->GetCameraBoom()->SocketOffset.Y > 0.0f);
			TestFalse(TEXT("hide"), Dev->IsViewHidingOwnerMesh());
			TestFalse(TEXT("controller yaw"), Dev->bUseControllerRotationYaw);
			TestTrue(TEXT("orient"), Dev->GetCharacterMovement()->bOrientRotationToMovement);
		});

		It("toggles FirstPerson then back to ThirdPerson without changing shoulder", [this]()
		{
			ANightmareDevCharacter* Dev = NewObject<ANightmareDevCharacter>(GetTransientPackage());
			Dev->ToggleCameraView();
			TestEqual(
				TEXT("1P"),
				static_cast<uint8>(Dev->GetCameraViewMode()),
				static_cast<uint8>(ENightmareCameraViewMode::FirstPerson));
			TestEqual(TEXT("1P arm"), Dev->GetCameraBoom()->TargetArmLength, 0.0f);
			TestEqual(TEXT("1P eye"), Dev->GetCameraBoom()->SocketOffset, FVector(12.0f, 0.0f, 64.0f));
			TestTrue(TEXT("1P hide"), Dev->IsViewHidingOwnerMesh());
			TestTrue(TEXT("1P yaw"), Dev->bUseControllerRotationYaw);
			TestFalse(TEXT("1P orient"), Dev->GetCharacterMovement()->bOrientRotationToMovement);
			TestEqual(
				TEXT("shoulder still right"),
				static_cast<uint8>(Dev->GetCameraShoulder()),
				static_cast<uint8>(ENightmareCameraShoulder::Right));

			Dev->ToggleCameraView();
			TestEqual(
				TEXT("3P"),
				static_cast<uint8>(Dev->GetCameraViewMode()),
				static_cast<uint8>(ENightmareCameraViewMode::ThirdPerson));
			TestEqual(TEXT("3P arm"), Dev->GetCameraBoom()->TargetArmLength, 400.0f);
			TestEqual(TEXT("3P socket"), Dev->GetCameraBoom()->SocketOffset, FVector(0.0f, 70.0f, 55.0f));
			TestFalse(TEXT("3P hide"), Dev->IsViewHidingOwnerMesh());
			TestEqual(
				TEXT("shoulder unchanged"),
				static_cast<uint8>(Dev->GetCameraShoulder()),
				static_cast<uint8>(ENightmareCameraShoulder::Right));
		});

		It("applies negated Y when SetCameraShoulder Left while ThirdPerson", [this]()
		{
			ANightmareDevCharacter* Dev = NewObject<ANightmareDevCharacter>(GetTransientPackage());
			Dev->SetCameraShoulder(ENightmareCameraShoulder::Left);
			TestEqual(
				TEXT("left"),
				static_cast<uint8>(Dev->GetCameraShoulder()),
				static_cast<uint8>(ENightmareCameraShoulder::Left));
			TestEqual(TEXT("left Y"), static_cast<float>(Dev->GetCameraBoom()->SocketOffset.Y), -70.0f);

			Dev->ToggleCameraView();
			TestEqual(
				TEXT("1P keeps left"),
				static_cast<uint8>(Dev->GetCameraShoulder()),
				static_cast<uint8>(ENightmareCameraShoulder::Left));
			Dev->ToggleCameraView();
			TestEqual(TEXT("back left Y"), static_cast<float>(Dev->GetCameraBoom()->SocketOffset.Y), -70.0f);
		});
	});
}

#endif // WITH_DEV_AUTOMATION_TESTS
