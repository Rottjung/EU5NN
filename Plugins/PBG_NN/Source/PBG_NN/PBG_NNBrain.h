// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PBG_NNStructs.h"
#include "PBG_NNEnums.h"
#include "PBG_NNBrain.generated.h"

UCLASS(Blueprintable, BlueprintType)
class PBG_NN_API UPBG_NNBrain : public UObject
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	float learningRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	EPBG_NNActivationFunction ActivationFunction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "NN Brain")
	FPBG_NNNeuralNetwork Network;

	UFUNCTION(BlueprintCallable, Category = "NN Brain")
	void CreateNetwork(float LRate, EPBG_NNActivationFunction AFunction, TArray<FString> Inputs, TArray<int> HiddenLayers, TArray<FString> Outputs);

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

