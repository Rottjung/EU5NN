// Fill out your copyright notice in the Description page of Project Settings.

#include "PBG_NNAgent.h"

// Sets default values
APBG_NNAgent::APBG_NNAgent()
{

}
// cant use, no decision before BackPropagation
void APBG_NNAgent::Train()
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

