// NdnQualityProfiles.h
// Perfis de qualidade para Android. Não presumir que todos os aparelhos
// suportam os mesmos recursos: a escolha inicial é feita pelo tier do aparelho.
#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class ENdnQualityTier : uint8
{
	Low    UMETA(DisplayName = "Baixo"),
	Medium UMETA(DisplayName = "Médio"),
	High   UMETA(DisplayName = "Alto")
};

USTRUCT(BlueprintType)
struct FNdnQualitySettings
{
	GENERATED_BODY()

	// Resolução de renderização como fração da tela (ex.: 0.6 = 60%, com upscale).
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float ScreenPercentage = 0.7f;

	// Distância máxima de desenho (cm) para objetos decorativos.
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float CullDistance = 6000.f;

	// Sombras: 0 = desligadas, 1 = só personagem, 2 = personagem + veículos + mapa próximo.
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 ShadowLevel = 0;

	// Número máximo de partículas simultâneas (limitação de efeitos).
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 MaxParticles = 64;

	// Número máximo de jogadores renderizados com malha completa (demais viram LOD baixo).
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 MaxFullDetailPlayers = 4;

	// Faixa de FPS alvo.
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 TargetFPS = 30;
};

UCLASS()
class UNdnQualityLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	// Retorna os valores de um tier. Os números são pontos de partida e devem
	// ser validados em aparelhos físicos (ver NdnPerformanceProbe).
	UFUNCTION(BlueprintPure, Category = "NDN|Quality")
	static FNdnQualitySettings GetSettingsForTier(ENdnQualityTier Tier);

	// Escolhe um tier inicial a partir da RAM e da capacidade da GPU reportadas.
	UFUNCTION(BlueprintPure, Category = "NDN|Quality")
	static ENdnQualityTier SuggestTierForDevice(int32 RamMB, bool bHasVulkanLevel1_1, int32 GpuTier);

	// Aplica os valores às CVars do motor (sombras, screen percentage, etc.).
	UFUNCTION(BlueprintCallable, Category = "NDN|Quality")
	static void ApplyToEngine(const FNdnQualitySettings& Settings);
};
