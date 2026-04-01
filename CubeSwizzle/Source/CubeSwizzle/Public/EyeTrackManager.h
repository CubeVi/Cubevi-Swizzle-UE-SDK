#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "EyeTrackManager.generated.h"

/**
 * Eye Tracking Manager
 * Responsible for loading external DLL and invoking its functions
 */
UCLASS(Blueprintable, BlueprintType)
class CUBESWIZZLE_API UEyeTrackManager : public UObject
{
	GENERATED_BODY()

public:
	UEyeTrackManager();
	virtual ~UEyeTrackManager();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|EyeTracking")
	FString ServerIP = TEXT("172.28.128.100");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|EyeTracking")
	int32 ServerPort = 8080;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|EyeTracking")
	float UpdateIntervalSec = 0.02f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|EyeTracking")
	float StartupDelaySec = 0.2f;

	// Initialize: Read config, load DLL, and call init functions sequentially
	UFUNCTION(BlueprintCallable, Category = "CubeSwizzle|EyeTracking")
	bool InitializeEyeTracker(class UDeviceDataManager* DeviceData);

	// Shutdown: Unload DLL
	UFUNCTION(BlueprintCallable, Category = "CubeSwizzle|EyeTracking")
	void ShutdownEyeTracker();

	// Called every frame: Get X0Array and pass to rendering system
	UFUNCTION(BlueprintCallable, Category = "CubeSwizzle|EyeTracking")
	bool UpdateEyeTrackingData(class ACubeSwizzleStereoRig* StereoRig);

private:
	// Error checking wrapper
	void CheckAndLogErrors();

	// X0Array cache
	TArray<float> CachedX0Array;

	double InitTimeSec = 0.0;
	double LastUpdateTimeSec = 0.0;
	bool bTrackerInitialized = false;
};
