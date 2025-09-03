#include "NNAcademie.h"
#include "Kismet/GameplayStatics.h"
#include "NNSaveFile.h"

// Sets default values
ANNAcademie::ANNAcademie()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ANNAcademie::CreateAgents(FVector Location)
{
    if (!GetWorld())
    {
        UE_LOG(LogTemp, Warning, TEXT("World is null, cannot spawn NNAgents."));
        return;
    }

    if (!AgentBlueprint) // Check if a Blueprint is assigned
    {
        UE_LOG(LogTemp, Warning, TEXT("AgentBlueprint is not set. Please assign a Blueprint in the editor."));
        return;
    }

    // Clear the Agents array to avoid duplicate references
    Agents.Empty();

    for (int i = 0; i < AmountOfAgents; i++)
    {
        // Define spawn location and rotation
        FVector SpawnLocation = Location + SpawnOffset; // Spread agents along X-axis for visibility
        FRotator SpawnRotation = FRotator::ZeroRotator;

        // Define spawn parameters
        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = this;
        SpawnParams.Instigator = nullptr;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        // Spawn the agent using the Blueprint
        ANNAgent* SpawnedAgent = GetWorld()->SpawnActor<ANNAgent>(AgentBlueprint, SpawnLocation, SpawnRotation, SpawnParams);

        if (SpawnedAgent)
        {
            Agents.Add(SpawnedAgent); // Add the spawned agent to the Agents array
            UE_LOG(LogTemp, Log, TEXT("Spawned NNAgent %d at location: %s"), i, *SpawnLocation.ToString());
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Failed to spawn NNAgent %d."), i);
        }
    }
}


void ANNAcademie::Training()
{
    for (int i = 0; i < AmountOfAgents; i++)
    {
        Agents[i]->Train();
    }
}

void ANNAcademie::StopTraining()
{
}

void ANNAcademie::SaveBrains(TArray<FNNNeuralNetwork> BrainArray, FString SlotName)
{
    UNNSaveFile* SaveGameInstance = Cast<UNNSaveFile>(UGameplayStatics::CreateSaveGameObject(UNNSaveFile::StaticClass()));

    if (SaveGameInstance)
    {
        // Copy the brain data into the save instance
        SaveGameInstance->Brains = BrainArray;

        // Save the data to a specific slot
        UGameplayStatics::SaveGameToSlot(SaveGameInstance, SlotName, 0);
    }
}

TArray<FNNNeuralNetwork>ANNAcademie::LoadBrains(FString SlotName)
{
    TArray<FNNNeuralNetwork> LoadedBrains;

    // Load the save game object
    UNNSaveFile* LoadedGame = Cast<UNNSaveFile>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));

    if (LoadedGame)
    {
        // Copy the data back to the array
        LoadedBrains = LoadedGame->Brains;
    }

    return LoadedBrains;
}

// Example of a simple CrossBreed function
FNNNeuralNetwork CrossBreed(const FNNNeuralNetwork& Parent1, const FNNNeuralNetwork& Parent2)
{
    FNNNeuralNetwork Offspring;

    // Assuming Parent1 and Parent2 have the same structure (layers, neurons, weights)
    Offspring.InitializeWithSameStructure(Parent1);

    for (int32 LayerIndex = 0; LayerIndex < Parent1.Layers.Num(); LayerIndex++)
    {
        const FNNLayer& Parent1Layer = Parent1.Layers[LayerIndex];
        const FNNLayer& Parent2Layer = Parent2.Layers[LayerIndex];
        FNNLayer& OffspringLayer = Offspring.Layers[LayerIndex];

        for (int32 NeuronIndex = 0; NeuronIndex < Parent1Layer.Neurons.Num(); NeuronIndex++)
        {
            const FNNNeuron& Parent1Neuron = Parent1Layer.Neurons[NeuronIndex];
            const FNNNeuron& Parent2Neuron = Parent2Layer.Neurons[NeuronIndex];
            FNNNeuron& OffspringNeuron = OffspringLayer.Neurons[NeuronIndex];

            // Randomly select weights and bias from parents
            for (int32 WeightIndex = 0; WeightIndex < Parent1Neuron.Connections.Num(); WeightIndex++)
            {
                const FNNConnection& Parent1Connection = Parent1Neuron.Connections[WeightIndex];
                const FNNConnection& Parent2Connection = Parent2Neuron.Connections[WeightIndex];

                OffspringNeuron.Connections[WeightIndex].ID = Parent1Connection.ID;
                OffspringNeuron.Connections[WeightIndex].TargetID = Parent1Connection.TargetID;
                OffspringNeuron.Connections[WeightIndex].Weight =
                    FMath::RandBool() ? Parent1Connection.Weight : Parent2Connection.Weight;
            }

            // Mix the bias as well
            OffspringNeuron.Bias = FMath::RandBool() ? Parent1Neuron.Bias : Parent2Neuron.Bias;
        }
    }
    Offspring.Fitness = 0;
    return Offspring;
}

void ANNAcademie::CrossBreedBrains(int32 NumWinners /* = 2 */)
{
    if (Brains.Num() < NumWinners)
    {
        UE_LOG(LogTemp, Warning, TEXT("Not enough brains to perform crossbreeding. Required: %d, Available: %d"), NumWinners, Brains.Num());
        return;
    }

    // Sort Brains based on some fitness metric (assume you have a GetFitness function for FNNNeuralNetwork)
    Brains.Sort([](const FNNNeuralNetwork& A, const FNNNeuralNetwork& B)
    {
        return A.Fitness > B.Fitness; // Higher fitness first
    });

    // Keep only the top NumWinners
    TArray<FNNNeuralNetwork> Winners;
    for (int32 i = 0; i < NumWinners; i++)
    {
        Winners.Add(Brains[i]);
    }

    TArray<FNNNeuralNetwork> NewBrains;
    while (NewBrains.Num() < AmountOfAgents)
    {
        // Select two random winners for crossbreeding
        const FNNNeuralNetwork& Parent1 = Winners[FMath::RandRange(0, Winners.Num() - 1)];
        const FNNNeuralNetwork& Parent2 = Winners[FMath::RandRange(0, Winners.Num() - 1)];

        // Perform crossbreeding
        FNNNeuralNetwork Offspring = CrossBreed(Parent1, Parent2);

        // Optional: Mutate offspring (you can implement a Mutate function in FNNNeuralNetwork)
        Offspring.Mutate(MutationRate, MutationStrength);

        NewBrains.Add(Offspring);
    }

    // Replace the old brains with the new generation
    Brains = NewBrains;

    UE_LOG(LogTemp, Log, TEXT("Crossbreeding complete. New generation of %d brains created."), NewBrains.Num());
}

