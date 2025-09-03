#pragma once
#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "PBG_NNStructs.h"
#include "PBG_NNSaveFile.generated.h"
/**
 *
 */
UCLASS()
class PBG_NN_API UPBG_NNSaveFile : public USaveGame
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Save")
	TArray<FPBG_NNNeuralNetwork> Brains;
	
};