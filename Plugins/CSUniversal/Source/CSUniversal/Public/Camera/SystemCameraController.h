#pragma once

#include "Camera/Eventer/CameraEventerComponent.h"
#include "Camera/Eventer/CameraEventerSettings.h"
#include "Camera/Eventer/CameraPathComponent.h"
#include "Camera/Eventer/CameraEventerSettings.h"
#include "Camera/Eventer/GlobalCameraPresetData.h"
#include "Camera/SystemCamera.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "SystemCameraController.generated.h"

class USceneComponent;
UCLASS(Blueprintable)
class CSUNIVERSAL_API ASystemCameraController : public AActor
{
	GENERATED_BODY()

public:
	ASystemCameraController();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Presets")
	TObjectPtr<UGlobalCameraPresetData> PresetData = nullptr;

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetFastChangeMode(bool bNewEnableFastChange) { bEnableFastChange = bNewEnableFastChange; }

	UFUNCTION(BlueprintCallable, Category = "Presets")
	bool GetFastChangeMode() { return bEnableFastChange; }

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void LoadPreset(const FName& PresetName);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetSettings(const FCameraEventerActionSettings& Settings);
	
	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetCameraState(const FGlobalCameraState& NewState);
	
	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetConnectTarget(AActor* TargetActor);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void ApplyCameraSettings(ASystemCamera* Camera);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void UpdateCameraPath(ASystemCamera* Camera);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetCameraPosition(FCameraPositionSettings NewPositionSettings);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetCameraTarget(FCameraTargetSettings NewTargetSettings);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetCameraRotation(FCameraRotationSettings NewRotationSettings);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetCameraMovement(FCameraMovementSettings NewMovementSettings);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetCameraLens(FGlobalCameraLensSettings NewLensSettings);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetCameraAim(FCameraAimSettings NewAimSettings);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetCameraOrbit(FCameraOrbitSettings NewOrbitSettings);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetCameraControl(FCameraControlSettings NewControlSettings);

	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetCameraTransitionMode(EGlobalCameraTransitionMode NewTransitionMode);
	
	UFUNCTION(BlueprintCallable, Category = "Presets")
	void SetCameraShake(TSubclassOf<UCameraShakeBase> ShakeClass, bool bStartShake, bool bStopShake);
	
	UFUNCTION(BlueprintCallable, Category = "Presets")
	void ConnectCamera(ASystemCamera* NewCamera) { ConnectedCamera = (!NewCamera) ? nullptr : NewCamera; }

	UFUNCTION(BlueprintCallable, Category = "Presets")
	ASystemCamera* GetConnectedCamera() { return ConnectedCamera; }

protected:
	virtual void BeginPlay() override;

	AActor* FindActorByName(const FName& ActorName) const;
	
	TObjectPtr<USceneComponent> Root;
	// Settings
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera Eventer",
		meta = (ShowOnlyInnerProperties))
	FCameraEventerActionSettings Settings;

	// Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraEventerComponent> CameraEventerComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraPathComponent> CameraPathComponent;

	// Runtime
	UPROPERTY(Transient)
	TWeakObjectPtr<AActor> PendingActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	ASystemCamera* ConnectedCamera = nullptr;

	UPROPERTY(Transient)
	bool bIsPathActive = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	bool bEnableFastChange = false;
	
	void CheckConnectedCamera();
	
	void UpdateShake();
	
	void OnSettingsChanged();
	
public:
	virtual void Tick(float DeltaTime) override;
};
