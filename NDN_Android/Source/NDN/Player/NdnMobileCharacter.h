// NdnMobileCharacter.h
// Personagem FPS do protótipo Android. Os controles virtuais (UMG) chamam
// as funções Touch* abaixo; o personagem não conhece o layout da tela.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NdnMobileCharacter.generated.h"

class UCameraComponent;

UCLASS()
class ANdnMobileCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ANdnMobileCharacter();

	// Joystick esquerdo: valores de -1 a 1 em X (direita) e Y (frente).
	UFUNCTION(BlueprintCallable, Category = "NDN|Touch")
	void TouchMove(FVector2D Axis);

	// Área direita da tela: delta de arraste em pixels normalizados pela tela.
	UFUNCTION(BlueprintCallable, Category = "NDN|Touch")
	void TouchLook(FVector2D DeltaNormalized);

	UFUNCTION(BlueprintCallable, Category = "NDN|Touch")
	void TouchJumpPressed();

	UFUNCTION(BlueprintCallable, Category = "NDN|Touch")
	void TouchSprintSet(bool bPressed);

	UFUNCTION(BlueprintCallable, Category = "NDN|Touch")
	void TouchInteractPressed();

	// Sensibilidade de câmera configurável nas opções.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NDN|Touch")
	float LookSensitivity = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NDN|Movement")
	float WalkSpeed = 450.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NDN|Movement")
	float SprintSpeed = 650.f;

	// Dead zone do joystick para evitar deriva em aparelhos com sensor ruim.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NDN|Touch")
	float JoystickDeadZone = 0.12f;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "NDN|Camera")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "NDN|Camera")
	TObjectPtr<USkeletalMeshComponent> ArmsMesh;

private:
	FVector2D ApplyDeadZone(FVector2D Axis) const;
	bool bSprinting = false;
};
