// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "NNStructs.h"
#include "NNBrain.h"
#include "NNAgent.generated.h"

UCLASS(Blueprintable, BlueprintType)
class NN_API ANNAgent : public APawn
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ANNAgent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	float LearningRate;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	int32 Epochs;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	float ErrorTreshold;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	ENNActivationFunction ActivationFunction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	FNNTrainingData TrainingData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	UNNBrain* Brain;

	UFUNCTION(BlueprintCallable, Category = "NN Agent")
	void Train();
};
