#include "Camera/SystemCameraController.h"
#include "Camera/Eventer/CameraEventerComponent.h"
#include "Camera/Eventer/CameraPathComponent.h"
#include "Camera/SystemCamera.h"
#include "EngineUtils.h"

ASystemCameraController::ASystemCameraController()
{
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Root->SetupAttachment(RootComponent);

	PrimaryActorTick.bCanEverTick = true;
	CameraEventerComponent = CreateDefaultSubobject<UCameraEventerComponent>(
		TEXT("CameraEventerComponent"));

	CameraPathComponent = CreateDefaultSubobject<UCameraPathComponent>(
		TEXT("CameraPathComponent"));
}

void ASystemCameraController::BeginPlay()
{
	Super::BeginPlay();

	if (CameraEventerComponent)
	{
		CameraEventerComponent->InitializeCamera();
	}
}

void ASystemCameraController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

AActor* ASystemCameraController::FindActorByName(
	const FName& ActorName) const
{
	if (ActorName.IsNone() || !GetWorld())
	{
		return nullptr;
	}

	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		if (It->GetFName() == ActorName)
		{
			return *It;
		}
	}

	return nullptr;
}

void ASystemCameraController::LoadPreset(const FName& PresetName)
{
	if (!PresetData || PresetName.IsNone())
	{
		return;
	}

	FGlobalCameraEventerPreset Preset;

	if (!PresetData->FindPreset(PresetName, Preset))
	{
		return;
	}

	Settings.CameraState = Preset.Activation.CameraState;
	Settings.TransitionMode = Preset.Activation.TransitionMode;
	Settings.PathSettings = Preset.Activation.PathSettings;
	Settings.ConnectTarget =
		FindActorByName(Preset.Activation.ConnectTargetName);
	Settings.CameraPathActor =
		FindActorByName(Preset.Activation.CameraPathActorName);
	OnSettingsChanged();
}

void ASystemCameraController::SetSettings(const FCameraEventerActionSettings& NewSettings)
{
	Settings = NewSettings;
	OnSettingsChanged();
}

void ASystemCameraController::OnSettingsChanged()
{
	ASystemCamera* Camera = GetConnectedCamera();
	if (IsValid(Camera) && bEnableFastChange)
	{
		ApplyCameraSettings(Camera);
	}
}

void ASystemCameraController::CheckConnectedCamera()
{
	ASystemCamera* Camera = GetConnectedCamera();
	if (IsValid(Camera) && bEnableFastChange)
	{
		FGlobalCameraState State = Camera->GetState();
		Settings.CameraState = State;
	}
}

void ASystemCameraController::SetCameraState(const FGlobalCameraState& NewState)
{
	Settings.CameraState = NewState;
	OnSettingsChanged();
}

void ASystemCameraController::SetConnectTarget(AActor* TargetActor)
{
	if (!TargetActor)
	{
		Settings.ConnectTarget = nullptr;
	}
	else
	{
		Settings.ConnectTarget = TargetActor;
	}
}


void ASystemCameraController::ApplyCameraSettings(ASystemCamera* Camera)
{
    if (!IsValid(Camera))
    {
        Camera = GetConnectedCamera();

        if (!IsValid(Camera))
        {
            return;
        }
    }

    ConnectCamera(Camera);
    Camera->SetConnectTarget(Settings.ConnectTarget);
    Camera->SetCameraState(Settings.CameraState, Settings.TransitionMode);
	UpdateShake();
    UpdateCameraPath(Camera);
}

void ASystemCameraController::UpdateShake()
{
	if (!IsValid(GetConnectedCamera()))
	{
		return;
	}

	if (Settings.bStartShake && IsValid(Settings.ShakeClass))
	{
		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		if (IsValid(PlayerController))
		{
			APlayerCameraManager* CameraManager = PlayerController->PlayerCameraManager;
			if (IsValid(CameraManager))
			{
				CameraManager->StartCameraShake(Settings.ShakeClass);
			}
		}
	}

	if (Settings.bStopShake)
	{
		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		if (IsValid(PlayerController))
		{
			APlayerCameraManager* CameraManager = PlayerController->PlayerCameraManager;
			if (IsValid(CameraManager))
			{
				CameraManager->StopAllCameraShakes(true);
			}
		}
	}
}

void ASystemCameraController::UpdateCameraPath(ASystemCamera* Camera)
{
	if (!IsValid(Camera))
	{
		Camera = GetConnectedCamera();
	}

	if (!IsValid(CameraPathComponent))
	{
		return;
	}

	const bool bShouldBeActive = IsValid(Settings.CameraPathActor);

	if (bIsPathActive == bShouldBeActive)
	{
		return;
	}

	if (bShouldBeActive)
	{
		if (!IsValid(Camera))
		{
			return;
		}

		CameraPathComponent->StartPath(Camera, Settings);
		bIsPathActive = true;
	}
	else
	{
		CameraPathComponent->StopPath();
		bIsPathActive = false;
	}
}

void ASystemCameraController::SetCameraShake(TSubclassOf<UCameraShakeBase> ShakeClass, bool bStartShake, bool bStopShake)
{
	Settings.ShakeClass = ShakeClass;
	Settings.bStartShake = bStartShake;
	Settings.bStopShake = bStopShake;
	OnSettingsChanged();
}

void ASystemCameraController::SetCameraPosition(FCameraPositionSettings NewPositionSettings)
{
	CheckConnectedCamera();
	Settings.CameraState.Position = NewPositionSettings;
	OnSettingsChanged();
}

void ASystemCameraController::SetCameraTarget(FCameraTargetSettings NewTargetSettings)
{
	CheckConnectedCamera();
	Settings.CameraState.Target = NewTargetSettings;
	OnSettingsChanged();
}

void ASystemCameraController::SetCameraRotation(FCameraRotationSettings NewRotationSettings)
{
	CheckConnectedCamera();
	Settings.CameraState.Rotation = NewRotationSettings;
	OnSettingsChanged();
}

void ASystemCameraController::SetCameraMovement(FCameraMovementSettings NewMovementSettings)
{
	CheckConnectedCamera();
	Settings.CameraState.Movement = NewMovementSettings;
	OnSettingsChanged();
}

void ASystemCameraController::SetCameraLens(FGlobalCameraLensSettings NewLensSettings)
{
	CheckConnectedCamera();
	Settings.CameraState.Lens = NewLensSettings;
	OnSettingsChanged();
}

void ASystemCameraController::SetCameraAim(FCameraAimSettings NewAimSettings)
{
	CheckConnectedCamera();
	Settings.CameraState.Aim = NewAimSettings;
	OnSettingsChanged();
}

void ASystemCameraController::SetCameraOrbit(FCameraOrbitSettings NewOrbitSettings)
{
	CheckConnectedCamera();
	Settings.CameraState.Orbit = NewOrbitSettings;
	OnSettingsChanged();
}

void ASystemCameraController::SetCameraControl(FCameraControlSettings NewControlSettings)
{
	CheckConnectedCamera();
	Settings.CameraState.Control = NewControlSettings;
	OnSettingsChanged();
}

void ASystemCameraController::SetCameraTransitionMode(EGlobalCameraTransitionMode NewTransitionMode)
{
	Settings.TransitionMode = NewTransitionMode;
	OnSettingsChanged();
}