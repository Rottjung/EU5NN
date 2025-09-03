// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "PBG_NNStructs.h"
#include "PBG_NNBrain.h"
#include "PBG_NNAgent.generated.h"

UCLASS(Blueprintable, BlueprintType)
class PBG_NN_API APBG_NNAgent : public APawn
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APBG_NNAgent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	float LearningRate;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	int32 Epochs;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	float ErrorTreshold;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	EPBG_NNActivationFunction ActivationFunction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	FPBG_NNTrainingData TrainingData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	UPBG_NNBrain* Brain;

	UFUNCTION(BlueprintCallable, Category = "NN Agent")
	void Train();
};
