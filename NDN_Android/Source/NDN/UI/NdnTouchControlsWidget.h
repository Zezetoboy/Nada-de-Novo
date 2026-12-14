// NdnTouchControlsWidget.h
// Controles touch do protótipo. Metade esquerda da tela = joystick de movimento.
// Metade direita = arraste para girar a câmera. Botões à direita para ações.
// Base C++ de um Widget Blueprint: os botões são ligados pelo nome no editor.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "NdnTouchControlsWidget.generated.h"

class UButton;
class ANdnMobileCharacter;

UCLASS(Abstract)
class UNdnTouchControlsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// Raio do joystick em pixels lógicos (escala de DPI já aplicada pela UMG).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NDN|Touch")
	float JoystickRadius = 120.f;

	// Os nomes devem bater com os widgets do Widget Blueprint filho.
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> JumpButton;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> SprintButton;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> InteractButton;

protected:
	virtual void NativeConstruct() override;

	virtual FReply NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;

private:
	ANdnMobileCharacter* GetNdnCharacter() const;

	UFUNCTION()
	void HandleJumpClicked();

	UFUNCTION()
	void HandleSprintPressed();

	UFUNCTION()
	void HandleSprintReleased();

	UFUNCTION()
	void HandleInteractClicked();

	// Índices de ponteiro (dedos) ativos em cada lado. -1 = livre.
	int32 MoveFingerIndex = -1;
	int32 LookFingerIndex = -1;

	FVector2D MoveOrigin = FVector2D::ZeroVector;
	FVector2D LookLast = FVector2D::ZeroVector;
};
