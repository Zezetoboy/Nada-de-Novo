// NdnPerformanceProbe.h
// Coleta FPS, frame time e memória durante o teste em aparelho físico e
// grava um CSV em Saved/Profiling. Use em um ator de teste no mapa do protótipo.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "NdnPerformanceProbe.generated.h"

UCLASS(ClassGroup = (NDN), meta = (BlueprintSpawnableComponent))
class UNdnPerformanceProbe : public UActorComponent
{
	GENERATED_BODY()

public:
	UNdnPerformanceProbe();

	// Duração do teste em segundos.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NDN|Profiling")
	float SampleDurationSeconds = 180.f;

	// Intervalo entre amostras.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NDN|Profiling")
	float SampleIntervalSeconds = 1.f;

	UFUNCTION(BlueprintCallable, Category = "NDN|Profiling")
	void StartTest();

	UFUNCTION(BlueprintCallable, Category = "NDN|Profiling")
	void StopTest();

protected:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	void WriteCsv() const;

	bool bRunning = false;
	float ElapsedTime = 0.f;
	float SampleTimer = 0.f;
	float FrameTimeAccum = 0.f;
	int32 FrameCount = 0;
	TArray<FString> Rows;
};
