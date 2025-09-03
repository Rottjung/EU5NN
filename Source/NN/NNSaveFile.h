#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "NNStructs.h"
#include "NNSaveFile.generated.h"
/**
 *
 */
UCLASS()
class NN_API UNNSaveFile : public USaveGame
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Save")
	TArray<FNNNeuralNetwork> Brains;
	;
};