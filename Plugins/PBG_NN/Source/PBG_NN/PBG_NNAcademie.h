// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PBG_NNStructs.h"
#include "PBG_NNAgent.h"
#include "PBG_NNAcademie.generated.h"

UCLASS()
class PBG_NN_API APBG_NNAcademie : public AActor
{
	GENERATED_BODY()

public:
	APBG_NNAcademie();

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Agents")
	float MutationRate = 0.1f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Agents")
	float MutationStrength = 0.05f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Agents")
	TSubclassOf<APBG_NNAgent> AgentBlueprint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Agents")
	FVector SpawnOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Training")
	int AmountOfAgents = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Training")
	TArray<APBG_NNAgent*> Agents;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI Training")
	TArray<FPBG_NNNeuralNetwork> Brains;

	UFUNCTION(BlueprintCallable, Category = "AI Training")
	void CreateAgents(FVector Location);

	UFUNCTION(BlueprintCallable, Category = "AI Training")
	void Training();

	UFUNCTION(BlueprintCallable, Category = "AI Training")
	void StopTraining();

	UFUNCTION(BlueprintCallable, Category = "AI Training")
	void SaveBrains(TArray<FPBG_NNNeuralNetwork> BrainArray, FString SlotName);

	UFUNCTION(BlueprintCallable, Category = "AI Training")
	TArray<FPBG_NNNeuralNetwork> LoadBrains(FString SlotName);
	
	UFUNCTION(BlueprintCallable, Category = "AI Training")
	void CrossBreedBrains(int32 NumWinners);

};