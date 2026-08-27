// Copyright Epic Games, Inc. All Rights Reserved.

#include "NightmareCameraViewTypes.h"

FNightmareCameraViewPose FNightmareCameraViewPose::Compute(
	ENightmareCameraViewMode Mode,
	ENightmareCameraShoulder Shoulder,
	float ThirdPersonArmLength,
	FVector ThirdPersonSocketOffset,
	FVector FirstPersonEyeOffset)
{
	FNightmareCameraViewPose Pose;
	if (Mode == ENightmareCameraViewMode::FirstPerson)
	{
		Pose.TargetArmLength = 0.0f;
		Pose.SocketOffset = FirstPersonEyeOffset;
		Pose.bHideOwnerMesh = true;
		Pose.bOrientRotationToMovement = false;
		Pose.bUseControllerRotationYaw = true;
		Pose.bDoCollisionTest = false;
		return Pose;
	}

	Pose.TargetArmLength = ThirdPersonArmLength;
	Pose.SocketOffset = ThirdPersonSocketOffset;
	if (Shoulder == ENightmareCameraShoulder::Left)
	{
		Pose.SocketOffset.Y = -ThirdPersonSocketOffset.Y;
	}
	Pose.bHideOwnerMesh = false;
	Pose.bOrientRotationToMovement = true;
	Pose.bUseControllerRotationYaw = false;
	Pose.bDoCollisionTest = true;
	return Pose;
}
