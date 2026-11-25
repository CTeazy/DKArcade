// Fill out your copyright notice in the Description page of Project Settings.


#include "DKStageCamera.h"
#include "Camera/CameraComponent.h"

ADKStageCamera::ADKStageCamera()
{
	//Configure orthographic projection
	GetCameraComponent()->SetProjectionMode(ECameraProjectionMode::Orthographic);

	// Set the inital horizontal viewing width
	GetCameraComponent()->SetOrthoWidth(2000.0f);
}

