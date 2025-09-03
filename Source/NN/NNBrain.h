// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "NNStructs.h"
#include "NNEnums.h"
#include "NNBrain.generated.h"

UCLASS(Blueprintable, BlueprintType)
class NN_API UNNBrain : public UObject
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	float learningRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	ENNActivationFunction ActivationFunction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	FNNNeuralNetwork Network;

	UFUNCTION(BlueprintCallable, Category = "NN Brain")
	void CreateNetwork(float LRate, ENNActivationFunction AFunction, TArray<FString> Inputs, TArray<int> HiddenLayers, TArray<FString> Outputs);

	UFUNCTION(BlueprintCallable, Category = "NN Brain")
	void FeedInputs(TArray<float> Inputs);

	UFUNCTION(BlueprintCallable, Category = "NN Brain")
	void Propagate();

	UFUNCTION(BlueprintCallable, Category = "NN Brain")
	void BackPropagate(TArray<float> ExpectedOutputs);

	UFUNCTION(BlueprintCallable, Category = "NN Brain")
	void ReadOutputs();

	UFUNCTION(BlueprintCallable, Category = "NN Brain")
	TArray<float> GetNeuronValues(int layer);

	UFUNCTION(BlueprintCallable, Category = "NN Brain")
	int GetIndexOfHighestValue(const TArray<float>& Array);
	
	UFUNCTION(BlueprintCallable, Category = "NNNetwork")
	void SetFitness(int val);
	
	UFUNCTION(BlueprintCallable, Category = "NNNetwork")
	int Run(TArray<float> Inputs);

	float ApplyActivationFunction(float Input);

	float DerivativeActivationFunction(float Input);
};

