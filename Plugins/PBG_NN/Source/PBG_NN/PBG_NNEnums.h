
#pragma once

#include "CoreMinimal.h"
#include "PBG_NNEnums.generated.h"

UENUM(BlueprintType)
enum class EPBG_NNActivationFunction : uint8
{
    Linear      UMETA(DisplayName = "Linear"),
    Sigmoid     UMETA(DisplayName = "Sigmoid"),
    Tanh        UMETA(DisplayName = "Tanh"),
    ReLU        UMETA(DisplayName = "ReLU"),
    LeakyReLU   UMETA(DisplayName = "Leaky ReLU"),
    Softmax     UMETA(DisplayName = "Softmax"),
    ELU         UMETA(DisplayName = "Exponential Linear Unit"),
    Swish       UMETA(DisplayName = "Swish"),
    None        UMETA(DisplayName = "None") // For cases where no activation is applied
};
