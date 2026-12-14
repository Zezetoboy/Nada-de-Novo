// NdnQualityProfiles.cpp
#include "Core/NdnQualityProfiles.h"
#include "HAL/IConsoleManager.h"

FNdnQualitySettings UNdnQualityLibrary::GetSettingsForTier(ENdnQualityTier Tier)
{
	FNdnQualitySettings S;
	switch (Tier)
	{
	case ENdnQualityTier::Low:
		S.ScreenPercentage = 0.5f;
		S.CullDistance = 3000.f;
		S.ShadowLevel = 0;
		S.MaxParticles = 24;
		S.MaxFullDetailPlayers = 2;
		S.TargetFPS = 30;
		break;
	case ENdnQualityTier::Medium:
		S.ScreenPercentage = 0.7f;
		S.CullDistance = 4500.f;
		S.ShadowLevel = 1;
		S.MaxParticles = 64;
		S.MaxFullDetailPlayers = 4;
		S.TargetFPS = 30;
		break;
	case ENdnQualityTier::High:
		S.ScreenPercentage = 0.85f;
		S.CullDistance = 6000.f;
		S.ShadowLevel = 2;
		S.MaxParticles = 128;
		S.MaxFullDetailPlayers = 8;
		S.TargetFPS = 60;
		break;
	}
	return S;
}

ENdnQualityTier UNdnQualityLibrary::SuggestTierForDevice(int32 RamMB, bool bHasVulkanLevel1_1, int32 GpuTier)
{
	// GpuTier: 0 a 3, vindo de um benchmark ou de tabela de dispositivos.
	if (!bHasVulkanLevel1_1 || RamMB < 4096 || GpuTier <= 0)
	{
		return ENdnQualityTier::Low;
	}
	if (RamMB < 6144 || GpuTier == 1)
	{
		return ENdnQualityTier::Medium;
	}
	return ENdnQualityTier::High;
}

void UNdnQualityLibrary::ApplyToEngine(const FNdnQualitySettings& Settings)
{
	auto SetCVar = [](const TCHAR* Name, float Value)
	{
		if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(Name))
		{
			CVar->Set(Value, ECVF_SetByCode);
		}
	};

	SetCVar(TEXT("r.ScreenPercentage"), Settings.ScreenPercentage * 100.f);
	SetCVar(TEXT("r.Shadow.MaxResolution"), Settings.ShadowLevel == 0 ? 256.f : (Settings.ShadowLevel == 1 ? 512.f : 1024.f));
	SetCVar(TEXT("r.Shadow.DistanceScale"), Settings.ShadowLevel == 0 ? 0.f : 0.6f);
	SetCVar(TEXT("foliage.DensityScale"), Settings.ShadowLevel == 0 ? 0.3f : 0.7f);
	SetCVar(TEXT("r.MobileMSAA"), Settings.ShadowLevel == 2 ? 4.f : 1.f);
	SetCVar(TEXT("t.MaxFPS"), Settings.TargetFPS);
}
