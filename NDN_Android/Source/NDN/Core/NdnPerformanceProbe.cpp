// NdnPerformanceProbe.cpp
#include "Core/NdnPerformanceProbe.h"
#include "HAL/PlatformMemory.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Engine/Engine.h"

UNdnPerformanceProbe::UNdnPerformanceProbe()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f; // Amostragem leve, sem custo por frame.
}

void UNdnPerformanceProbe::StartTest()
{
	bRunning = true;
	ElapsedTime = 0.f;
	SampleTimer = 0.f;
	FrameTimeAccum = 0.f;
	FrameCount = 0;
	Rows.Reset();
	Rows.Add(TEXT("t_sec,fps,frame_ms,used_mb,available_mb,thermal_note"));
}

void UNdnPerformanceProbe::StopTest()
{
	if (!bRunning) return;
	bRunning = false;
	WriteCsv();
}

void UNdnPerformanceProbe::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	if (!bRunning) return;

	ElapsedTime += DeltaTime;
	SampleTimer += DeltaTime;
	FrameTimeAccum += DeltaTime;
	++FrameCount;

	if (SampleTimer >= SampleIntervalSeconds)
	{
		const float AvgFrameMs = (FrameTimeAccum / FMath::Max(FrameCount, 1)) * 1000.f;
		const float Fps = AvgFrameMs > 0.f ? 1000.f / AvgFrameMs : 0.f;

		const FPlatformMemoryStats Mem = FPlatformMemory::GetStats();
		const double UsedMB = Mem.UsedPhysical / (1024.0 * 1024.0);
		const double AvailMB = Mem.AvailablePhysical / (1024.0 * 1024.0);

		// Temperatura não é lida aqui: registre manualmente ou via plugin de sensor.
		Rows.Add(FString::Printf(TEXT("%.1f,%.1f,%.2f,%.0f,%.0f,"),
			ElapsedTime, Fps, AvgFrameMs, UsedMB, AvailMB));

		SampleTimer = 0.f;
		FrameTimeAccum = 0.f;
		FrameCount = 0;
	}

	if (ElapsedTime >= SampleDurationSeconds)
	{
		StopTest();
	}
}

void UNdnPerformanceProbe::WriteCsv() const
{
	const FString Path = FPaths::ProjectSavedDir() / TEXT("Profiling") /
		FString::Printf(TEXT("ndn_perf_%s.csv"), *FDateTime::Now().ToString(TEXT("%Y%m%d_%H%M%S")));
	FFileHelper::SaveStringArrayToFile(Rows, *Path);
	UE_LOG(LogTemp, Log, TEXT("NDN perf CSV: %s"), *Path);
}

void UNdnPerformanceProbe::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	StopTest();
	Super::EndPlay(EndPlayReason);
}
