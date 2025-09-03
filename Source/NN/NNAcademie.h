// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NNStructs.h"
#include "NNAgent.h"
#include "NNAcademie.generated.h"

UCLASS()
class NN_API ANNAcademie : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ANNAcademie();

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Agents")
	float MutationRate = 0.1f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Agents")
	float MutationStrength = 0.05f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Agents")
	TSubclassOf<ANNAgent> AgentBlueprint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Agents")
	FVector SpawnOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Training")
	int AmountOfAgents = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Training")
	TArray<ANNAgent*> Agents;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Training")
	TArray<FNNNeuralNetwork> Brains;

	UFUNCTION(BlueprintCallable, Category = "AI Training")
	void CreateAgents(FVector Location);

	UFUNCTION(BlueprintCallable, Category = "AI Training")
	void Training();

	UFUNCTION(BlueprintCallable, Category = "AI Training")
	void StopTraining();

	UFUNCTION(BlueprintCallable, Category = "AI Training")
	void SaveBrains(TArray<FNNNeuralNetwork> BrainArray, FString SlotName);

	UFUNCTION(BlueprintCallable, Category = "AI Training")
	TArray<FNNNeuralNetwork> LoadBrains(FString SlotName);
	
	UFUNCTION(BlueprintCallable, Category = "AI Training")
	void CrossBreedBrains(int32 NumWinners);

};