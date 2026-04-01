#include "CubeSwizzleStereoRig.h"
#include "Components/SceneComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/Texture2D.h"
#include "Engine/Texture.h"
#include "Engine/TextureDefines.h"
#include "TextureResource.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "DeviceDataManager.h"
#include "Engine/StaticMesh.h"
#include "Misc/Paths.h"
#include "Misc/FileHelper.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "JsonObjectConverter.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
ACubeSwizzleStereoRig::ACubeSwizzleStereoRig()
{
	// Set this actor to call Tick() every frame.
	PrimaryActorTick.bCanEverTick = true;

	FocalPlane = 1000.0f;
	bLockFocalPlaneToTarget = false;
	bShowDebugPlane = false;
	LanguageEnv = TEXT("EN");

	RigRoot = CreateDefaultSubobject<USceneComponent>(TEXT("RigRoot"));
	RootComponent = RigRoot;

	LeftCamera = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("LeftCamera"));
	LeftCamera->SetupAttachment(RigRoot);
	LeftCamera->bCaptureEveryFrame = true;
	LeftCamera->bCaptureOnMovement = false;

	RightCamera = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("RightCamera"));
	RightCamera->SetupAttachment(RigRoot);
	RightCamera->bCaptureEveryFrame = true;
	RightCamera->bCaptureOnMovement = false;

	DebugPlane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DebugPlane"));
	DebugPlane->SetupAttachment(RigRoot);
	DebugPlane->SetCollisionEnabled(ECollisionEnabled::NoCollision); 
	DebugPlane->SetCastShadow(false);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneMesh(TEXT("/Engine/BasicShapes/Plane.Plane"));
	if (PlaneMesh.Succeeded())
	{
		DebugPlane->SetStaticMesh(PlaneMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterial> PlaneMat(TEXT("/Engine/EngineDebugMaterials/M_SimpleTranslucent"));
	if (PlaneMat.Succeeded())
	{
		DebugPlane->SetMaterial(0, PlaneMat.Object);
	}

	DeviceData = CreateDefaultSubobject<UDeviceDataManager>(TEXT("DeviceData"));

	FollowTarget = nullptr;
	FocusTarget = nullptr;
	FollowOffset = FVector::ZeroVector;

	SplitScreenMID = nullptr;
	X0ArrayTexture = nullptr;
}

// Called when the game starts or when spawned
void ACubeSwizzleStereoRig::BeginPlay()
{
	Super::BeginPlay();
	
	if (DeviceData)
	{
		DeviceData->InitializeFromEnvironment(LanguageEnv);
	}

	InitializeRenderTargets(2560, 2880);
}

// Called every frame
void ACubeSwizzleStereoRig::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (FollowTarget)
	{
		FVector TargetLocation = FollowTarget->GetActorLocation() + FollowOffset;
		FRotator TargetRotation = FollowTarget->GetActorRotation();

		SetActorLocationAndRotation(TargetLocation, TargetRotation);
	}

	if (bLockFocalPlaneToTarget && FocusTarget)
	{
		FVector RootToTarget = FocusTarget->GetActorLocation() - RigRoot->GetComponentLocation();
		float DistanceAlongForwardAxis = FVector::DotProduct(RootToTarget, RigRoot->GetForwardVector());
		
		FocalPlane = FMath::Max(10.0f, DistanceAlongForwardAxis);
	}

	if (DeviceData)
	{
		const FCameraConfigData& Config = DeviceData->GetCurrentConfig();
		int32 ViewNum = FMath::Max(2, Config.ViewNum); 

		float fl = 1.0f / (2.0f * Config.TanAlpha2);
		
		float XFov = FocalPlane * FMath::Tan(FMath::DegreesToRadians(Config.TotalFov / 2.0f));

		FVector UpDir = RigRoot->GetUpVector();
		FVector CurCamDir = RigRoot->GetForwardVector();
		FVector XPositiveDir = FVector::CrossProduct(CurCamDir, UpDir).GetSafeNormal();

		float HalfFOV = FMath::Atan((Config.SubImgWidth / 2.0f) / Config.FocalCam);
		float FOVDegrees = FMath::RadiansToDegrees(HalfFOV * 2.0f);

		// 更新 DebugPlane 的位置和大小
		if (DebugPlane)
		{
			if (DebugPlane->IsVisible() != bShowDebugPlane)
			{
				DebugPlane->SetVisibility(bShowDebugPlane);
			}

			if (bShowDebugPlane)
			{
				DebugPlane->SetRelativeLocation(FVector(FocalPlane, 0.0f, 0.0f));
				DebugPlane->SetRelativeRotation(FRotator(0.0f, 90.0f, 90.0f)); 

				float FullScreenWidthAtFocalPlane = 2.0f * FocalPlane * FMath::Tan(HalfFOV);
				
				float TargetPlaneWidth = FullScreenWidthAtFocalPlane / 3.0f;
				float TargetPlaneHeight = TargetPlaneWidth / (16.0f / 9.0f);

				DebugPlane->SetWorldScale3D(FVector(TargetPlaneWidth / 100.0f, TargetPlaneHeight / 100.0f, 1.0f));
			}
		}

		for (int32 i = 0; i < ViewNum && i < 2; i++)
		{
			float X_i = XFov - (i * 2.0f * XFov) / (ViewNum - 1);
			float A_i = X_i / (FocalPlane * FMath::Tan(HalfFOV));

			FVector CamPos = RigRoot->GetComponentLocation() + XPositiveDir * X_i;
			
			USceneCaptureComponent2D* Cam = (i == 0) ? LeftCamera : RightCamera;

			if (Cam)
			{
				Cam->SetWorldLocation(CamPos);
				Cam->SetWorldRotation(RigRoot->GetComponentRotation());
				Cam->FOVAngle = FOVDegrees;

				Cam->bUseCustomProjectionMatrix = true;
				
				float AspectRatio = Config.SubImgWidth / Config.SubImgHeight;
				FMatrix ProjMatrix = FReversedZPerspectiveMatrix(
					HalfFOV,
					Config.SubImgWidth,
					Config.SubImgHeight,
					10.0f 
				);

				ProjMatrix.M[2][0] = - A_i ;

				Cam->CustomProjectionMatrix = ProjMatrix;
			}
		}
	}
}

void ACubeSwizzleStereoRig::InitializeRenderTargets(int32 Width, int32 Height)
{
	if (!LeftRenderTarget)
	{
		LeftRenderTarget = NewObject<UTextureRenderTarget2D>(this);
		LeftRenderTarget->InitAutoFormat(Width, Height);
		LeftCamera->TextureTarget = LeftRenderTarget;
	}
	else
	{
		LeftRenderTarget->ResizeTarget(Width, Height);
	}
	
	if (!RightRenderTarget)
	{
		RightRenderTarget = NewObject<UTextureRenderTarget2D>(this);
		RightRenderTarget->InitAutoFormat(Width, Height);
		RightCamera->TextureTarget = RightRenderTarget;
	}
	else
	{
		RightRenderTarget->ResizeTarget(Width, Height);
	}
}

UMaterialInstanceDynamic* ACubeSwizzleStereoRig::CreateSplitScreenMaterial(UMaterialInterface* ParentMaterial)
{
	if (!ParentMaterial)
	{
		return nullptr;
	}

	// 基于传入的父材质创建动态材质实例 (MID)
	SplitScreenMID = UMaterialInstanceDynamic::Create(ParentMaterial, this);
	
	// 将我们生成的 RenderTarget 和配置参数注入到材质中
	if (SplitScreenMID)
	{
		if (LeftRenderTarget)
		{
			SplitScreenMID->SetTextureParameterValue(FName("LeftEyeTex"), LeftRenderTarget);
		}
		if (RightRenderTarget)
		{
			SplitScreenMID->SetTextureParameterValue(FName("RightEyeTex"), RightRenderTarget);
		}

		if (DeviceData)
		{
			const FCameraConfigData& Config = DeviceData->GetCurrentConfig();
			SplitScreenMID->SetScalarParameterValue(FName("OutputSizeX"), Config.OutputSizeX);
			SplitScreenMID->SetScalarParameterValue(FName("OutputSizeY"), Config.OutputSizeY);
			SplitScreenMID->SetScalarParameterValue(FName("RowNum"), Config.RowNum);
			SplitScreenMID->SetScalarParameterValue(FName("ColNum"), Config.ColNum);
			SplitScreenMID->SetScalarParameterValue(FName("X0"), Config.X0);
			SplitScreenMID->SetScalarParameterValue(FName("Interval"), Config.Interval);
			SplitScreenMID->SetScalarParameterValue(FName("Slope"), Config.Slope);

			UE_LOG(LogTemp, Log, TEXT("CubeSwizzleStereoRig: Applied Material Params - X0: %f, Interval: %f, Slope: %f"), Config.X0, Config.Interval, Config.Slope);
		}
	}
	
	return SplitScreenMID;
}

UTexture2D* ACubeSwizzleStereoRig::UpdateX0ArrayTexture(const TArray<float>& InX0Array)
{
	if (InX0Array.Num() == 0)
	{
		return nullptr;
	}

	int32 Width = InX0Array.Num();
	int32 Height = 1;

	// 如果纹理不存在或尺寸不匹配，重新创建
	if (!X0ArrayTexture || X0ArrayTexture->GetSizeX() != Width)
	{
		// 使用 R32F 格式，支持浮点数存储
		X0ArrayTexture = UTexture2D::CreateTransient(Width, Height, PF_R32_FLOAT);
		if (!X0ArrayTexture) return nullptr;

		// 禁用 mipmaps 和压缩
		X0ArrayTexture->SRGB = 0;
		X0ArrayTexture->CompressionSettings = TC_HDR;
		X0ArrayTexture->Filter = TF_Nearest; // 关闭插值，保证取值精确
		X0ArrayTexture->AddressX = TA_Clamp;
		X0ArrayTexture->AddressY = TA_Clamp;
	}

	// 锁定并填充数据
	if (X0ArrayTexture)
	{
		void* TextureData = X0ArrayTexture->GetPlatformData()->Mips[0].BulkData.Lock(LOCK_READ_WRITE);
		if (TextureData)
		{
			FMemory::Memcpy(TextureData, InX0Array.GetData(), Width * sizeof(float));
			X0ArrayTexture->GetPlatformData()->Mips[0].BulkData.Unlock();
			X0ArrayTexture->UpdateResource();
		}

		// 将纹理传递给材质
		if (SplitScreenMID)
		{
			SplitScreenMID->SetTextureParameterValue(FName("X0Tex"), X0ArrayTexture);
			
			// 确保每次 Update 也能将最新的参数刷新给 Shader
			if (DeviceData)
			{
				const FCameraConfigData& Config = DeviceData->GetCurrentConfig();
				SplitScreenMID->SetScalarParameterValue(FName("OutputSizeX"), Config.OutputSizeX);
				SplitScreenMID->SetScalarParameterValue(FName("OutputSizeY"), Config.OutputSizeY);
				SplitScreenMID->SetScalarParameterValue(FName("RowNum"), Config.RowNum);
				SplitScreenMID->SetScalarParameterValue(FName("ColNum"), Config.ColNum);
				SplitScreenMID->SetScalarParameterValue(FName("X0"), Config.X0);
				SplitScreenMID->SetScalarParameterValue(FName("Interval"), Config.Interval);
				SplitScreenMID->SetScalarParameterValue(FName("Slope"), Config.Slope);
			}
		}
	}

	return X0ArrayTexture;
}
