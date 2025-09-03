// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NNStructs.generated.h"

//namespace NN
//{
    USTRUCT(BlueprintType)
    struct FNNConnection
    {
        GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        int ID;

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        int TargetID;

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        float Weight;

        FNNConnection() {}
    };
    // Struct to represent a single neuron
    USTRUCT(BlueprintType)
    struct FNNNeuron
    {
        GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        FString Name;

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        float Value;

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        float Bias;

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        TArray <FNNConnection> Connections;

        FNNNeuron() {}
    };

    USTRUCT(BlueprintType)
    struct FNNLayer
    {
        GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        TArray<FNNNeuron> Neurons;

        FNNLayer() {}
    };

    USTRUCT(BlueprintType)
    struct FNNNeuralNetwork : public FTableRowBase
    {
        GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        int Fitness;

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        TArray<FNNLayer> Layers;

        FNNNeuralNetwork() {}

        void InitializeWithSameStructure(const FNNNeuralNetwork& Parent)
        {
            Layers.Empty();

            for (const FNNLayer& ParentLayer : Parent.Layers)
            {
                FNNLayer NewLayer;

                for (const FNNNeuron& ParentNeuron : ParentLayer.Neurons)
                {
                    FNNNeuron NewNeuron;

                    // Copy the number of connections
                    NewNeuron.Connections.SetNum(ParentNeuron.Connections.Num());

                    // Initialize the bias to 0 or a small random value (optional)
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
            for (FNNLayer& Layer : Layers)
            {
                for (FNNNeuron& Neuron : Layer.Neurons)
                {
                    // Mutate biases
                    if (FMath::FRand() < MutationRate)
                    {
                        Neuron.Bias += FMath::FRandRange(-MutationStrength, MutationStrength);
                    }

                    // Mutate weights
                    for (FNNConnection& Connection : Neuron.Connections)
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
    struct FNNTrainingData
    {
        GENERATED_BODY()

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        TArray<float> Inputs;

        UPROPERTY(EditAnywhere, BlueprintReadWrite)
        TArray<float> ExpectedOutputs;

        FNNTrainingData() {}
    };

   
//}