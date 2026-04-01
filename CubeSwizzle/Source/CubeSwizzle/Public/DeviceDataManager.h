#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "DeviceDataManager.generated.h"

// Camera configuration data mapping to JSON
USTRUCT(BlueprintType)
struct FCameraConfigData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	int32 ViewNum = 2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float FocalCam = 2778.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float TanAlpha2 = 0.3456f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float TotalFov = 3.783f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float SubImgWidth = 2560.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float SubImgHeight = 1440.0f;

	// === Shader Parameters ===

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float OutputSizeX = 5120.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float OutputSizeY = 2880.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float RowNum = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float ColNum = 6.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float X0 = 18.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float Interval = 7.53800f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Config")
	float Slope = -0.133632f;
};

/**
 * Manages device data and parses local JSON configurations
 */
UCLASS(Blueprintable, BlueprintType)
class CUBESWIZZLE_API UDeviceDataManager : public UObject
{
	GENERATED_BODY()

public:
	// Parse current_device.json based on language environment
	UFUNCTION(BlueprintCallable, Category = "CubeSwizzle|Data")
	bool InitializeFromEnvironment(const FString& LanguageEnv = TEXT("EN"));

	// Resolved path to eye_tracking_x0.json
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CubeSwizzle|Data")
	FString ResolvedJsonPath;

	// Resolved path to eye_tracking_x0.onnx
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CubeSwizzle|Data")
	FString ResolvedOnnxPath;

	// Load configuration from JSON
	UFUNCTION(BlueprintCallable, Category = "CubeSwizzle|Data")
	bool LoadConfigFromJson(const FString& FilePath);

	// Get current configuration
	UFUNCTION(BlueprintCallable, Category = "CubeSwizzle|Data")
	const FCameraConfigData& GetCurrentConfig() const { return CurrentConfig; }

	// Save configuration to JSON
	UFUNCTION(BlueprintCallable, Category = "CubeSwizzle|Data")
	bool SaveConfigToJson(const FString& FilePath);

private:
	UPROPERTY()
	FCameraConfigData CurrentConfig;
};
