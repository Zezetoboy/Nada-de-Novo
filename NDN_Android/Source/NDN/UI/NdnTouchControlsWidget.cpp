// NdnTouchControlsWidget.cpp
#include "UI/NdnTouchControlsWidget.h"
#include "Player/NdnMobileCharacter.h"
#include "Components/Button.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Input/Events.h"
#include "GameFramework/PlayerController.h"

void UNdnTouchControlsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (JumpButton)
	{
		JumpButton->OnClicked.AddDynamic(this, &UNdnTouchControlsWidget::HandleJumpClicked);
	}
	if (SprintButton)
	{
		SprintButton->OnPressed.AddDynamic(this, &UNdnTouchControlsWidget::HandleSprintPressed);
		SprintButton->OnReleased.AddDynamic(this, &UNdnTouchControlsWidget::HandleSprintReleased);
	}
	if (InteractButton)
	{
		InteractButton->OnClicked.AddDynamic(this, &UNdnTouchControlsWidget::HandleInteractClicked);
	}
}

ANdnMobileCharacter* UNdnTouchControlsWidget::GetNdnCharacter() const
{
	APlayerController* PC = GetOwningPlayer();
	return PC ? Cast<ANdnMobileCharacter>(PC->GetPawn()) : nullptr;
}

FReply UNdnTouchControlsWidget::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	const FVector2D Local = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
	const FVector2D Size = InGeometry.GetLocalSize();
	const int32 Index = InGestureEvent.GetPointerIndex();

	// Lado esquerdo: joystick de movimento.
	if (Local.X < Size.X * 0.5f && MoveFingerIndex == -1)
	{
		MoveFingerIndex = Index;
		MoveOrigin = Local;
		return FReply::Handled();
	}

	// Lado direito: arraste para câmera.
	if (Local.X >= Size.X * 0.5f && LookFingerIndex == -1)
	{
		LookFingerIndex = Index;
		LookLast = Local;
		return FReply::Handled();
	}

	return FReply::Unhandled();
}

FReply UNdnTouchControlsWidget::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	const FVector2D Local = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
	const FVector2D Size = InGeometry.GetLocalSize();
	const int32 Index = InGestureEvent.GetPointerIndex();
	ANdnMobileCharacter* Character = GetNdnCharacter();

	if (Index == MoveFingerIndex && Character)
	{
		// Arrastar para cima = frente, por isso Y invertido.
		const FVector2D Delta = Local - MoveOrigin;
		FVector2D Axis(Delta.X / JoystickRadius, -Delta.Y / JoystickRadius);
		if (Axis.Size() > 1.f)
		{
			Axis.Normalize();
		}
		Character->TouchMove(Axis);
		return FReply::Handled();
	}

	if (Index == LookFingerIndex && Character)
	{
		// Normaliza pela largura para o giro não depender da resolução.
		const FVector2D Delta = (Local - LookLast) / FMath::Max(Size.X, 1.f);
		LookLast = Local;
		Character->TouchLook(Delta);
		return FReply::Handled();
	}

	return FReply::Unhandled();
}

FReply UNdnTouchControlsWidget::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	const int32 Index = InGestureEvent.GetPointerIndex();
	ANdnMobileCharacter* Character = GetNdnCharacter();

	if (Index == MoveFingerIndex)
	{
		MoveFingerIndex = -1;
		if (Character)
		{
			Character->TouchMove(FVector2D::ZeroVector);
		}
		return FReply::Handled();
	}

	if (Index == LookFingerIndex)
	{
		LookFingerIndex = -1;
		return FReply::Handled();
	}

	return FReply::Unhandled();
}

void UNdnTouchControlsWidget::HandleJumpClicked()
{
	if (ANdnMobileCharacter* Character = GetNdnCharacter())
	{
		Character->TouchJumpPressed();
	}
}

void UNdnTouchControlsWidget::HandleSprintPressed()
{
	if (ANdnMobileCharacter* Character = GetNdnCharacter())
	{
		Character->TouchSprintSet(true);
	}
}

void UNdnTouchControlsWidget::HandleSprintReleased()
{
	if (ANdnMobileCharacter* Character = GetNdnCharacter())
	{
		Character->TouchSprintSet(false);
	}
}

void UNdnTouchControlsWidget::HandleInteractClicked()
{
	if (ANdnMobileCharacter* Character = GetNdnCharacter())
	{
		Character->TouchInteractPressed();
	}
}
