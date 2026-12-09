#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "CameraUserSettings.generated.h"

UCLASS(Config = GameUserSettings)
class RUSTANDROCKETS_API UCameraUserSettings : public UObject
{
    GENERATED_BODY()

public:
    UPROPERTY(Config)
    float CameraSensitivity = 1.0f;

    UPROPERTY(Config)
    bool bInvertCameraY = false;

    static const UCameraUserSettings* Get()
    {
        return GetDefault<UCameraUserSettings>();
    }

    static void Save(float Sensitivity, bool bInvertY)
    {
        UCameraUserSettings* Settings = GetMutableDefault<UCameraUserSettings>();
        Settings->CameraSensitivity = FMath::Clamp(Sensitivity, 0.1f, 3.0f);
        Settings->bInvertCameraY = bInvertY;
        Settings->SaveConfig();
    }
};