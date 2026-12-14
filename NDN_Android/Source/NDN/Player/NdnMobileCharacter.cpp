// NdnMobileCharacter.cpp
#include "Player/NdnMobileCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"

ANdnMobileCharacter::ANdnMobileCharacter()
{
	PrimaryActorTick.bCanEverTick = false; // Sem tick desnecessário em mobile.

	GetCapsuleComponent()->InitCapsuleSize(40.f, 90.f);

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.f, 0.f, 64.f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	ArmsMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("ArmsMesh"));
	ArmsMesh->SetupAttachment(FirstPersonCamera);
	ArmsMesh->SetOnlyOwnerSee(true); // Braços só para o dono; outros jogadores veem o corpo.
	ArmsMesh->bCastDynamicShadow = false;
	ArmsMesh->CastShadow = false;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->NavAgentProps.bCanCrouch = false;
	bUseControllerRotationYaw = true;
}

void ANdnMobileCharacter::BeginPlay()
{
	Super::BeginPlay();
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

FVector2D ANdnMobileCharacter::ApplyDeadZone(FVector2D Axis) const
{
	if (Axis.Size() < JoystickDeadZone)
	{
		return FVector2D::ZeroVector;
	}
	// Reescala para que a borda do joystick continue valendo 1.0.
	const float Scaled = (Axis.Size() - JoystickDeadZone) / (1.f - JoystickDeadZone);
	return Axis.GetSafeNormal() * FMath::Clamp(Scaled, 0.f, 1.f);
}

void ANdnMobileCharacter::TouchMove(FVector2D Axis)
{
	const FVector2D Clean = ApplyDeadZone(Axis);
	const FRotator YawRot(0.f, GetControlRotation().Yaw, 0.f);
	const FVector Forward = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
	const FVector Right = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);

	AddMovementInput(Forward, Clean.Y);
	AddMovementInput(Right, Clean.X);
}

void ANdnMobileCharacter::TouchLook(FVector2D DeltaNormalized)
{
	AddControllerYawInput(DeltaNormalized.X * LookSensitivity);
	AddControllerPitchInput(-DeltaNormalized.Y * LookSensitivity);
}

void ANdnMobileCharacter::TouchJumpPressed()
{
	Jump();
}

void ANdnMobileCharacter::TouchSprintSet(bool bPressed)
{
	bSprinting = bPressed;
	GetCharacterMovement()->MaxWalkSpeed = bPressed ? SprintSpeed : WalkSpeed;
}

void ANdnMobileCharacter::TouchInteractPressed()
{
	// Ponto de extensão: ray-cast curto do FirstPersonCamera até IInteractable.
	// Implementar no sistema de Ambientes interativos.
}
