// Fill out your copyright notice in the Description page of Project Settings.


#include "PBG_NNBrain.h"
#include "Math/UnrealMathUtility.h"

void UPBG_NNBrain::CreateNetwork(float LRate, EPBG_NNActivationFunction AFunction, TArray<FString> Inputs, TArray<int> HiddenLayers, TArray<FString> Outputs)
{
    this->learningRate = LRate;
    this->ActivationFunction = AFunction;
    // Clear any existing network data
    Network.Layers.Empty();

    // Step 1: Create the input layer
    FPBG_NNLayer InputLayer;
    for (const FString& InputName : Inputs)
    {
        FPBG_NNNeuron InputNeuron;
        InputNeuron.Name = InputName;
        InputNeuron.Value = 0.0f; // Default value
        InputNeuron.Bias = 0.0f; // Bias not used for input layer
        InputLayer.Neurons.Add(InputNeuron);
    }
    Network.Layers.Add(InputLayer);

    // Step 2: Create the hidden layers
    for (int NumNeurons : HiddenLayers)
    {
        FPBG_NNLayer HiddenLayer;
        for (int i = 0; i < NumNeurons; ++i)
        {
            FPBG_NNNeuron HiddenNeuron;
            HiddenNeuron.Name = FString::Printf(TEXT("HiddenNeuron_%d_%d"), Network.Layers.Num(), i); // Unique name
            HiddenNeuron.Value = 0.0f; // Default value
            HiddenNeuron.Bias = FMath::FRandRange(-0.1f, 0.1f); // Random bias between -1 and 1
            HiddenLayer.Neurons.Add(HiddenNeuron);
        }
        Network.Layers.Add(HiddenLayer);
    }

    // Step 3: Create the output layer
    FPBG_NNLayer OutputLayer;
    for (const FString& OutputName : Outputs)
    {
        FPBG_NNNeuron OutputNeuron;
        OutputNeuron.Name = OutputName;
        OutputNeuron.Value = 0.0f; // Default value
        OutputNeuron.Bias = FMath::FRandRange(-0.1f, 0.1f); // Random bias between -1 and 1
        OutputLayer.Neurons.Add(OutputNeuron);
    }
    Network.Layers.Add(OutputLayer);

    // Step 4: Create connections between layers
    for (int LayerIndex = 0; LayerIndex < Network.Layers.Num() - 1; ++LayerIndex)
    {
        FPBG_NNLayer& CurrentLayer = Network.Layers[LayerIndex];
        FPBG_NNLayer& NextLayer = Network.Layers[LayerIndex + 1];

        for (int NeuronIndex = 0; NeuronIndex < CurrentLayer.Neurons.Num(); ++NeuronIndex)
        {
            FPBG_NNNeuron& CurrentNeuron = CurrentLayer.Neurons[NeuronIndex];

            for (int NextNeuronIndex = 0; NextNeuronIndex < NextLayer.Neurons.Num(); ++NextNeuronIndex)
            {
                FPBG_NNConnection Connection;
                Connection.ID = NeuronIndex; // ID of the current neuron
                Connection.TargetID = NextNeuronIndex; // ID of the next layer neuron
                Connection.Weight = FMath::FRandRange(-1.0f, 1.0f); // Random weight between -1 and 1

                CurrentNeuron.Connections.Add(Connection);
            }
        }
    }
}

void UPBG_NNBrain::FeedInputs(TArray<float> Inputs)
{
    // Ensure the network has at least one layer (input layer)
    if (Network.Layers.Num() == 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("Neural network has no layers. Cannot feed inputs."));
        return;
    }

    // Get the input layer
    FPBG_NNLayer& InputLayer = Network.Layers[0];

    // Check if the number of inputs matches the number of neurons in the input layer
    if (Inputs.Num() != InputLayer.Neurons.Num())
    {
        UE_LOG(LogTemp, Warning, TEXT("Mismatch between the number of inputs (%d) and the number of neurons in the input layer (%d)."), Inputs.Num(), InputLayer.Neurons.Num());
        return;
    }

    // Assign the input values to the input neurons
    for (int32 i = 0; i < Inputs.Num(); ++i)
    {
        InputLayer.Neurons[i].Value = Inputs[i];
    }
}

float UPBG_NNBrain::ApplyActivationFunction(float Input)
{
    switch (ActivationFunction)
    {
    case EPBG_NNActivationFunction::Linear:
        return Input;

    case EPBG_NNActivationFunction::Sigmoid:
        return 1.0f / (1.0f + FMath::Exp(-Input));

    case EPBG_NNActivationFunction::Tanh:
        return FMath::Tanh(Input);

    case EPBG_NNActivationFunction::ReLU:
        return FMath::Max(0.0f, Input);

    case EPBG_NNActivationFunction::LeakyReLU:
        return (Input > 0.0f) ? Input : 0.01f * Input;

    case EPBG_NNActivationFunction::Softmax:
        // Softmax is generally applied across all neurons of a layer,
        // implement it separately if needed for entire layer normalization
        return FMath::Exp(Input);

    case EPBG_NNActivationFunction::ELU:
        return (Input > 0.0f) ? Input : FMath::Exp(Input) - 1.0f;

    case EPBG_NNActivationFunction::Swish:
        return Input / (1.0f + FMath::Exp(-Input)); // Equivalent to Input * sigmoid(Input)

    case EPBG_NNActivationFunction::None:
    default:
        return Input; // No activation applied
    }
}

float UPBG_NNBrain::DerivativeActivationFunction(float Input)
{
    switch (ActivationFunction)
    {
    case EPBG_NNActivationFunction::Linear:
        return 1.0f;

    case EPBG_NNActivationFunction::Sigmoid:
    {
        float Sigmoid = 1.0f / (1.0f + FMath::Exp(-Input));
        return Sigmoid * (1.0f - Sigmoid);
    }

    case EPBG_NNActivationFunction::Tanh:
    {
        float Tanh = FMath::Tanh(Input);
        return 1.0f - (Tanh * Tanh);
    }

    case EPBG_NNActivationFunction::ReLU:
        return (Input > 0.0f) ? 1.0f : 0.0f;

    case EPBG_NNActivationFunction::LeakyReLU:
        return (Input > 0.0f) ? 1.0f : 0.01f;

    case EPBG_NNActivationFunction::ELU:
        return (Input > 0.0f) ? 1.0f : FMath::Exp(Input);

    case EPBG_NNActivationFunction::Swish:
    {
        float Sigmoid = 1.0f / (1.0f + FMath::Exp(-Input));
        return Sigmoid + Input * Sigmoid * (1.0f - Sigmoid);
    }

    default:
        return 1.0f; // Default for unsupported activation functions
    }
}

void UPBG_NNBrain::Propagate()
{
    // Ensure we have a valid network and layers
    if (Network.Layers.Num() < 2) // Need at least input and output layers
    {
        UE_LOG(LogTemp, Error, TEXT("Neural Network does not have enough layers to propagate."));
        return;
    }

    // Start propagation from the first hidden layer
    for (int32 LayerIndex = 1; LayerIndex < Network.Layers.Num(); LayerIndex++) // Skip input layer (index 0)
    {
        FPBG_NNLayer& CurrentLayer = Network.Layers[LayerIndex];       // Reference to current layer
        FPBG_NNLayer& PreviousLayer = Network.Layers[LayerIndex - 1];  // Reference to previous layer

        for (int32 NodeIdx = 0; NodeIdx < CurrentLayer.Neurons.Num(); NodeIdx++)
        {
            FPBG_NNNeuron& CurrentNeuron = CurrentLayer.Neurons[NodeIdx]; // Reference to the current neuron
            float Sum = CurrentNeuron.Bias;

            // Sum up weighted inputs from the previous layer
            for (int32 PNodeIdx = 0; PNodeIdx < PreviousLayer.Neurons.Num(); PNodeIdx++)
            {
                FPBG_NNNeuron& PrevNeuron = PreviousLayer.Neurons[PNodeIdx]; // Reference to the previous neuron
                FPBG_NNConnection& Connection = PrevNeuron.Connections[NodeIdx]; // Reference to the connection
                Sum += PrevNeuron.Value * Connection.Weight;
            }

            // Apply the activation function and update the neuron's value
            CurrentNeuron.Value = ApplyActivationFunction(Sum);
        }
    }
}

void UPBG_NNBrain::BackPropagate(TArray<float> ExpectedOutputs)
{
    // Ensure the network has enough layers (at least input, hidden, and output)
    if (Network.Layers.Num() < 2)
    {
        UE_LOG(LogTemp, Error, TEXT("Neural Network does not have enough layers to perform backpropagation."));
        return;
    }

    // Get the output layer
    FPBG_NNLayer& OutputLayer = Network.Layers.Last();

    // Ensure the number of expected outputs matches the number of output neurons
    if (ExpectedOutputs.Num() != OutputLayer.Neurons.Num())
    {
        UE_LOG(LogTemp, Error, TEXT("Mismatch between expected outputs and output layer neuron count."));
        return;
    }

    // Step 1: Calculate errors for the output layer
    TArray<float> NextLayerErrors;
    NextLayerErrors.SetNum(OutputLayer.Neurons.Num());

    for (int32 NeuronIndex = 0; NeuronIndex < OutputLayer.Neurons.Num(); NeuronIndex++)
    {
        FPBG_NNNeuron& Neuron = OutputLayer.Neurons[NeuronIndex];

        // Calculate error: (y_pred - y_true)
        float Error = Neuron.Value - ExpectedOutputs[NeuronIndex];

        // Scale by activation function derivative
        float Gradient = Error * DerivativeActivationFunction(Neuron.Value);

        // Update bias
        Neuron.Bias -= Gradient * learningRate;

        // Store the error to propagate backward
        NextLayerErrors[NeuronIndex] = Gradient;
    }

    // Step 2: Backpropagate through hidden layers
    for (int32 LayerIndex = Network.Layers.Num() - 2; LayerIndex >= 0; LayerIndex--) // Start from the second-to-last layer
    {
        FPBG_NNLayer& CurrentLayer = Network.Layers[LayerIndex];
        FPBG_NNLayer& NextLayer = Network.Layers[LayerIndex + 1];
        TArray<float> CurrentLayerErrors = NextLayerErrors;
        NextLayerErrors.Empty();
        NextLayerErrors.SetNum(CurrentLayer.Neurons.Num());

        for (int32 NeuronIndex = 0; NeuronIndex < CurrentLayer.Neurons.Num(); NeuronIndex++)
        {
            FPBG_NNNeuron& Neuron = CurrentLayer.Neurons[NeuronIndex];

            float GradientSum = 0.0f;
            for (int32 NextNeuronIndex = 0; NextNeuronIndex < NextLayer.Neurons.Num(); NextNeuronIndex++)
            {
                FPBG_NNConnection& Connection = Neuron.Connections[NextNeuronIndex];

                // Accumulate the error gradient for this neuron
                GradientSum += Connection.Weight * CurrentLayerErrors[NextNeuronIndex];

                // Update the connection weight
                Connection.Weight -= CurrentLayerErrors[NextNeuronIndex] * Neuron.Value * learningRate;
            }

            // Scale accumulated gradient by activation function derivative
            float Gradient = GradientSum * DerivativeActivationFunction(Neuron.Value);

            // Update bias
            Neuron.Bias -= Gradient * learningRate;

            // Store the error to propagate backward
            NextLayerErrors[NeuronIndex] = Gradient;
        }
    }
}

void UPBG_NNBrain::ReadOutputs()
{
    if (Network.Layers.Num() == 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("The network has no layers."));
        return;
    }

    // Access the output layer (last layer in the network)
    const FPBG_NNLayer& OutputLayer = Network.Layers[Network.Layers.Num() - 1];

    for (int32 NeuronIndex = 0; NeuronIndex < OutputLayer.Neurons.Num(); NeuronIndex++)
    {
        const FPBG_NNNeuron& Neuron = OutputLayer.Neurons[NeuronIndex];

        // Correct format specifiers: %s for FString and %f for float
        UE_LOG(LogTemp, Log, TEXT("Output node: %s, Value: %f"), *Neuron.Name, Neuron.Value);
    }
}

TArray<float> UPBG_NNBrain::GetNeuronValues(int layer)
{
    TArray<float> values;
    for (int i = 0; i < Network.Layers[layer].Neurons.Num(); i++)
    {
        values.Add(Network.Layers[layer].Neurons[i].Value);
    }
    return values;
}

int UPBG_NNBrain::GetIndexOfHighestValue(const TArray<float>& Array)
{
    // Ensure the array is not empty
    if (Array.Num() == 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("Array is empty."));
        return -1; // Return an invalid index
    }

    int MaxIndex = 0; // Assume the first element is the highest
    float MaxValue = Array[0];

    // Iterate through the array to find the highest value
    for (int i = 1; i < Array.Num(); i++) // Start from the second element
    {
        if (Array[i] > MaxValue)
        {
            MaxValue = Array[i];
            MaxIndex = i;
        }
    }

    return MaxIndex; // Return the index of the highest value
}

void UPBG_NNBrain::SetFitness(int val)
{
    Network.Fitness = val;
}

int UPBG_NNBrain::Run(TArray<float> Inputs)
{
    FeedInputs(Inputs);
    Propagate();
    return GetIndexOfHighestValue(GetNeuronValues(2));
}


