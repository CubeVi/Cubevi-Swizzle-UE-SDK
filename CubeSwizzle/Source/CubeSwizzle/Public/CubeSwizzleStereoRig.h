#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CubeSwizzleStereoRig.generated.h"

class USceneCaptureComponent2D;
class UTextureRenderTarget2D;

UCLASS()
class CUBESWIZZLE_API ACubeSwizzleStereoRig : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACubeSwizzleStereoRig();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Root component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CubeSwizzle|Components")
	USceneComponent* RigRoot;

	// Left camera capture component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CubeSwizzle|Components")
	USceneCaptureComponent2D* LeftCamera;

	// Right camera capture component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CubeSwizzle|Components")
	USceneCaptureComponent2D* RightCamera;

	// The convergence distance of the two cameras
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Settings")
	float FocalPlane;

	// Language environment ("EN" or "CN")
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Settings")
	FString LanguageEnv = TEXT("EN");

	// Lock FocalPlane to the distance between Root and FocusTarget
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Settings")
	bool bLockFocalPlaneToTarget;

	// Show/Update the debug plane for FocalPlane
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Settings")
	bool bShowDebugPlane;

	// Debug plane component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CubeSwizzle|Components")
	UStaticMeshComponent* DebugPlane;

	// Device data manager
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "CubeSwizzle|Data")
	class UDeviceDataManager* DeviceData;

	// Dynamic render target for left eye
	UPROPERTY(BlueprintReadOnly, Category = "CubeSwizzle|RenderTargets")
	UTextureRenderTarget2D* LeftRenderTarget;

	// Dynamic render target for right eye
	UPROPERTY(BlueprintReadOnly, Category = "CubeSwizzle|RenderTargets")
	UTextureRenderTarget2D* RightRenderTarget;

	// Target Actor to follow
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Follow")
	AActor* FollowTarget;

	// Offset when following target
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Follow")
	FVector FollowOffset;

	// Target to focus on (calculates FocalPlane if not null)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CubeSwizzle|Settings")
	AActor* FocusTarget;

	// Create dynamic material instance
	UFUNCTION(BlueprintCallable, Category = "CubeSwizzle|Material")
	class UMaterialInstanceDynamic* CreateSplitScreenMaterial(class UMaterialInterface* ParentMaterial);

	// Initialize render targets
	UFUNCTION(BlueprintCallable, Category = "CubeSwizzle|Setup")
	void InitializeRenderTargets(int32 Width = 1920, int32 Height = 1080);

	// Update X0Array texture
	UFUNCTION(BlueprintCallable, Category = "CubeSwizzle|Material")
	class UTexture2D* UpdateX0ArrayTexture(const TArray<float>& InX0Array);

private:
	// Cached MID
	UPROPERTY()
	class UMaterialInstanceDynamic* SplitScreenMID;

	// Texture for passing X0Array
	UPROPERTY()
	class UTexture2D* X0ArrayTexture;
};
