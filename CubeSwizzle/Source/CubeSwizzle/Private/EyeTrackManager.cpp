#include "EyeTrackManager.h"
#include "IEyeTrackingDll.h" 
#include "Interfaces/IPluginManager.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "HAL/PlatformProcess.h"
#include "HAL/PlatformTime.h"
#include "Serialization/JsonSerializer.h"
#include "JsonObjectConverter.h"
#include "CubeSwizzleStereoRig.h"
#include "DeviceDataManager.h" 

UEyeTrackManager::UEyeTrackManager()
{
	// Unity defines X0ArraySize = 77, must strictly match DLL internal array size
	CachedX0Array.Init(0.0f, 77);
}

UEyeTrackManager::~UEyeTrackManager()
{
	ShutdownEyeTracker();
}

bool UEyeTrackManager::InitializeEyeTracker(UDeviceDataManager* DeviceData)
{
	if (!DeviceData)
	{
		UE_LOG(LogTemp, Error, TEXT("EyeTrackManager: DeviceData is null."));
		return false;
	}

	FString ConfigJsonPath = DeviceData->ResolvedJsonPath;
	FString OnnxPath = DeviceData->ResolvedOnnxPath;

	if (ConfigJsonPath.IsEmpty() || OnnxPath.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("EyeTrackManager: DeviceData paths are empty. Make sure InitializeFromEnvironment was called."));
		return false;
	}

	// === Initialization Sequence ===
	
	// 1. Set IP and Port
	FTCHARToUTF8 Utf8IP(*ServerIP);
	SetServerIpAndPort(Utf8IP.Get(), ServerPort);

	// 2. Set ONNX path
	FTCHARToUTF8 Utf8Onnx(*OnnxPath);
	SetOnnxPath(Utf8Onnx.Get(), Utf8Onnx.Length());

	// 3. Set JSON path
	FTCHARToUTF8 Utf8Json(*ConfigJsonPath);
	SetConfigJsonPath(Utf8Json.Get(), Utf8Json.Length());

	// Clear previous errors
	ClearErrors();

	// 4. Start tracking
	bool bStarted = MyStartEyeTracking();
	if (!bStarted)
	{
		UE_LOG(LogTemp, Error, TEXT("EyeTrackManager: MyStartEyeTracking returned false."));
		CheckAndLogErrors();
		return false;
	}

	UE_LOG(LogTemp, Log, TEXT("EyeTrackManager: Eye tracking process successfully started. Waiting for connection..."));
	bTrackerInitialized = true;
	InitTimeSec = FPlatformTime::Seconds();
	LastUpdateTimeSec = 0.0;
	return true;
}

void UEyeTrackManager::CheckAndLogErrors()
{
	while (HasError())
	{
		char ErrorBuffer[512] = { 0 };
		int32_t CopiedLen = MyGetLastErrorAndPop(ErrorBuffer, 512);
		if (CopiedLen > 0)
		{
			FString ErrorStr(UTF8_TO_TCHAR(ErrorBuffer));
			UE_LOG(LogTemp, Error, TEXT("EyeTrackManager DLL Error: %s"), *ErrorStr);
		}
		else
		{
			break;
		}
	}
}

bool UEyeTrackManager::UpdateEyeTrackingData(ACubeSwizzleStereoRig* StereoRig)
{
	if (!StereoRig)
	{
		UE_LOG(LogTemp, Error, TEXT("EyeTrackManager: StereoRig is null."));
		return false;
	}

	if (!bTrackerInitialized)
	{
		return false;
	}

	const double NowSec = FPlatformTime::Seconds();
	if (NowSec - InitTimeSec < StartupDelaySec)
	{
		return false;
	}

	if (UpdateIntervalSec > 0.0f && LastUpdateTimeSec > 0.0 && (NowSec - LastUpdateTimeSec) < UpdateIntervalSec)
	{
		return false;
	}

	CheckAndLogErrors();

	if (!IsRunning())
	{
		UE_LOG(LogTemp, Error, TEXT("EyeTrackManager: Eye tracking is not running."));
		return false;
	}

	if (!IsConnected())
	{
		return false;
	}

	// First successful connection log
	static bool bHasLoggedConnection = false;
	if (!bHasLoggedConnection)
	{
		UE_LOG(LogTemp, Log, TEXT("EyeTrackManager: Successfully connected to tracking server and receiving data."));
		bHasLoggedConnection = true;
	}

	// Get X0Array
	int32_t ArrayLen = GetX0Array(CachedX0Array.GetData(), CachedX0Array.Num());
	if (ArrayLen > 0)
	{
		TArray<float> ActualData;
		ActualData.Append(CachedX0Array.GetData(), FMath::Min(ArrayLen, CachedX0Array.Num()));
		
		StereoRig->UpdateX0ArrayTexture(ActualData);

		return true;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("EyeTrackManager: GetX0Array failed."));
		return false;
	}
}

void UEyeTrackManager::ShutdownEyeTracker()
{
	StopEyeTracking();
	bTrackerInitialized = false;
	UE_LOG(LogTemp, Log, TEXT("EyeTrackManager: Eye tracking process successfully stopped."));
}
