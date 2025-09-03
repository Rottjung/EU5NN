// Fill out your copyright notice in the Description page of Project Settings.

#include "NNAgent.h"

// Sets default values
ANNAgent::ANNAgent()
{

}
// cant use, no decision before BackPropagation
void ANNAgent::Train()
{
    for (int32 Epoch = 0; Epoch < Epochs; Epoch++)
    {
        //Feed Input data
        Brain->FeedInputs(TrainingData.Inputs);
        
        // Forward pass
        Brain->Propagate();

        // Backward pass
        Brain->BackPropagate(TrainingData.ExpectedOutputs);
    }
}

