// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "PBG_NNStructs.generated.h"

USTRUCT(BlueprintType)
struct FPBG_NNConnection
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int ID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int TargetID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Weight;

    FPBG_NNConnection() {}
};

USTRUCT(BlueprintType)
struct FPBG_NNNeuron
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FString Name;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Value;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Bias;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray <FPBG_NNConnection> Connections;

    FPBG_NNNeuron() {}
};

USTRUCT(BlueprintType)
struct FPBG_NNLayer
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<FPBG_NNNeuron> Neurons;

    FPBG_NNLayer() {}
};

USTRUCT(BlueprintType)
struct FPBG_NNNeuralNetwork : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int Fitness;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<FPBG_NNLayer> Layers;

    FPBG_NNNeuralNetwork() {}

    void InitializeWithSameStructure(const FPBG_NNNeuralNetwork& Parent)
    {
        Layers.Empty();

        for (const FPBG_NNLayer& ParentLayer : Parent.Layers)
        {
            FPBG_NNLayer NewLayer;

            for (const FPBG_NNNeuron& ParentNeuron : ParentLayer.Neurons)
            {
                FPBG_NNNeuron NewNeuron;

                NewNeuron.Connections.SetNum(ParentNeuron.Connections.Num());

                NewNeuron.Bias = 0.0f;
                NewNeuron.Name = ParentNeuron.Name;

                NewLayer.Neurons.Add(NewNeuron);
            }

            Layers.Add(NewLayer);
        }

        UE_LOG(LogTemp, Log, TEXT("Neural network structure initialized from parent."));
    }

    void Mutate(float MutationRate /* = 0.1f */, float MutationStrength /* = 0.05f */)
    {
        for (FPBG_NNLayer& Layer : Layers)
        {
            for (FPBG_NNNeuron& Neuron : Layer.Neurons)
            {
                if (FMath::FRand() < MutationRate)
                {
                    Neuron.Bias += FMath::FRandRange(-MutationStrength, MutationStrength);
                }

                for (FPBG_NNConnection& Connection : Neuron.Connections)
                {
                    if (FMath::FRand() < MutationRate)
                    {
                        Connection.Weight += FMath::FRandRange(-MutationStrength, MutationStrength);
                    }
                }
            }
        }

        UE_LOG(LogTemp, Log, TEXT("Network mutated with rate: %f and strength: %f"), MutationRate, MutationStrength);
    }
};

USTRUCT(BlueprintType)
struct FPBG_NNTrainingData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<float> Inputs;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<float> ExpectedOutputs;

    FPBG_NNTrainingData() {}
};

   
