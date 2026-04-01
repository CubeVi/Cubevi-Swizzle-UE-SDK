#include "DeviceDataManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/PlatformMisc.h"
#include "Serialization/JsonSerializer.h"
#include "JsonObjectConverter.h"

bool UDeviceDataManager::InitializeFromEnvironment(const FString& LanguageEnv)
{
	FString AppDataPath = FPlatformMisc::GetEnvironmentVariable(TEXT("APPDATA"));
	FString ConfigBaseDir = (LanguageEnv.Equals(TEXT("CN"), ESearchCase::IgnoreCase)) 
		? FPaths::Combine(*AppDataPath, TEXT("OpenstageAI/configs"))
		: FPaths::Combine(*AppDataPath, TEXT("CubeStage/configs"));

	FString CurrentDeviceJsonPath = FPaths::Combine(*ConfigBaseDir, TEXT("current_device.json"));

	if (!FPaths::FileExists(CurrentDeviceJsonPath))
	{
		UE_LOG(LogTemp, Error, TEXT("DeviceDataManager: current_device.json NOT FOUND at %s"), *CurrentDeviceJsonPath);
		return false;
	}

	FString JsonString;
	if (!FFileHelper::LoadFileToString(JsonString, *CurrentDeviceJsonPath))
	{
		return false;
	}

	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
	{
		FString ConfigPath;
		if (JsonObject->TryGetStringField(TEXT("ConfigPath"), ConfigPath))
		{
			ResolvedJsonPath = FPaths::Combine(*ConfigPath, TEXT("eye_tracking_x0.json"));
			ResolvedOnnxPath = FPaths::Combine(*ConfigPath, TEXT("eye_tracking_x0.onnx"));
			
			FPaths::MakePlatformFilename(ResolvedJsonPath);
			FPaths::MakePlatformFilename(ResolvedOnnxPath);

			UE_LOG(LogTemp, Log, TEXT("DeviceDataManager: Successfully resolved paths. Json: %s"), *ResolvedJsonPath);

			return LoadConfigFromJson(ResolvedJsonPath);
		}
	}

	return false;
}

bool UDeviceDataManager::LoadConfigFromJson(const FString& FilePath)
{
	FString JsonString;
	if (!FFileHelper::LoadFileToString(JsonString, *FilePath))
	{
		UE_LOG(LogTemp, Warning, TEXT("DeviceDataManager: Failed to load config file: %s"), *FilePath);
		return false;
	}

	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	
	if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
	{
		const TSharedPtr<FJsonObject>* GratingParamsObj;
		if (JsonObject->TryGetObjectField(TEXT("grating_params"), GratingParamsObj))
		{
			double TempVal = 0.0;
			
			if ((*GratingParamsObj)->TryGetNumberField(TEXT("x0"), TempVal))
			{
				CurrentConfig.X0 = static_cast<float>(TempVal);
			}
			
			if ((*GratingParamsObj)->TryGetNumberField(TEXT("interval"), TempVal))
			{
				CurrentConfig.Interval = static_cast<float>(TempVal);
			}
			
			if ((*GratingParamsObj)->TryGetNumberField(TEXT("slope"), TempVal))
			{
				CurrentConfig.Slope = static_cast<float>(TempVal);
			}
			
			UE_LOG(LogTemp, Log, TEXT("DeviceDataManager: Successfully loaded grating_params from %s. X0: %f, Interval: %f, Slope: %f"), 
				*FilePath, CurrentConfig.X0, CurrentConfig.Interval, CurrentConfig.Slope);
			
			return true;
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("DeviceDataManager: 'grating_params' object not found in JSON: %s"), *FilePath);
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("DeviceDataManager: Failed to parse JSON string from %s"), *FilePath);
	}

	return false;
}

bool UDeviceDataManager::SaveConfigToJson(const FString& FilePath)
{
	FString JsonString;
	if (FJsonObjectConverter::UStructToJsonObjectString(CurrentConfig, JsonString))
	{
		return FFileHelper::SaveStringToFile(JsonString, *FilePath);
	}
	return false;
}
