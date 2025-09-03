#include "PBG_NNAcademie.h"
#include "Kismet/GameplayStatics.h"
#include "PBG_NNSaveFile.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"

APBG_NNAcademie::APBG_NNAcademie()
{
	PrimaryActorTick.bCanEverTick = true;

}

void APBG_NNAcademie::CreateAgents(FVector Location)
{
    if (!GetWorld())
    {
        UE_LOG(LogTemp, Warning, TEXT("World is null, cannot spawn NNAgents."));
        return;
    }

    if (!AgentBlueprint) 
    {
        UE_LOG(LogTemp, Warning, TEXT("AgentBlueprint is not set. Please assign a Blueprint in the editor."));
        return;
    }

    Agents.Empty();

    for (int i = 0; i < AmountOfAgents; i++)
    {
        FVector SpawnLocation = Location + SpawnOffset;
        FRotator SpawnRotation = FRotator::ZeroRotator;

        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = this;
        SpawnParams.Instigator = nullptr;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        APBG_NNAgent* SpawnedAgent = GetWorld()->SpawnActor<APBG_NNAgent>(AgentBlueprint, SpawnLocation, SpawnRotation, SpawnParams);

        if (SpawnedAgent)
        {
            Agents.Add(SpawnedAgent); 
            UE_LOG(LogTemp, Log, TEXT("Spawned NNAgent %d at location: %s"), i, *SpawnLocation.ToString());
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Failed to spawn NNAgent %d."), i);
        }
    }
}


void APBG_NNAcademie::Training()
{
    for (int i = 0; i < AmountOfAgents; i++)
    {
        Agents[i]->Train();
    }
}

void APBG_NNAcademie::StopTraining()
{
}

void APBG_NNAcademie::SaveBrains(TArray<FPBG_NNNeuralNetwork> BrainArray, FString SlotName)
{
    UPBG_NNSaveFile* SaveGameInstance = Cast<UPBG_NNSaveFile>(UGameplayStatics::CreateSaveGameObject(UPBG_NNSaveFile::StaticClass()));

    if (SaveGameInstance)
    {
        SaveGameInstance->Brains = BrainArray;

        UGameplayStatics::SaveGameToSlot(SaveGameInstance, SlotName, 0);
    }
}

TArray<FPBG_NNNeuralNetwork>APBG_NNAcademie::LoadBrains(FString SlotName)
{
    TArray<FPBG_NNNeuralNetwork> LoadedBrains;

    UPBG_NNSaveFile* LoadedGame = Cast<UPBG_NNSaveFile>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));

    if (LoadedGame)
    {
        LoadedBrains = LoadedGame->Brains;
    }

    return LoadedBrains;
}

FPBG_NNNeuralNetwork CrossBreed(const FPBG_NNNeuralNetwork& Parent1, const FPBG_NNNeuralNetwork& Parent2)
{
    FPBG_NNNeuralNetwork Offspring;

    Offspring.InitializeWithSameStructure(Parent1);

    for (int32 LayerIndex = 0; LayerIndex < Parent1.Layers.Num(); LayerIndex++)
    {
        const FPBG_NNLayer& Parent1Layer = Parent1.Layers[LayerIndex];
        const FPBG_NNLayer& Parent2Layer = Parent2.Layers[LayerIndex];
        FPBG_NNLayer& OffspringLayer = Offspring.Layers[LayerIndex];

        for (int32 NeuronIndex = 0; NeuronIndex < Parent1Layer.Neurons.Num(); NeuronIndex++)
        {
            const FPBG_NNNeuron& Parent1Neuron = Parent1Layer.Neurons[NeuronIndex];
            const FPBG_NNNeuron& Parent2Neuron = Parent2Layer.Neurons[NeuronIndex];
            FPBG_NNNeuron& OffspringNeuron = OffspringLayer.Neurons[NeuronIndex];

            for (int32 WeightIndex = 0; WeightIndex < Parent1Neuron.Connections.Num(); WeightIndex++)
            {
                const FPBG_NNConnection& Parent1Connection = Parent1Neuron.Connections[WeightIndex];
                const FPBG_NNConnection& Parent2Connection = Parent2Neuron.Connections[WeightIndex];

                OffspringNeuron.Connections[WeightIndex].ID = Parent1Connection.ID;
                OffspringNeuron.Connections[WeightIndex].TargetID = Parent1Connection.TargetID;
                OffspringNeuron.Connections[WeightIndex].Weight =
                    FMath::RandBool() ? Parent1Connection.Weight : Parent2Connection.Weight;
            }

            OffspringNeuron.Bias = FMath::RandBool() ? Parent1Neuron.Bias : Parent2Neuron.Bias;
        }
    }
    Offspring.Fitness = 0;
    return Offspring;
}

void APBG_NNAcademie::CrossBreedBrains(int32 NumWinners /* = 2 */)
{
    if (Brains.Num() < NumWinners)
    {
        UE_LOG(LogTemp, Warning, TEXT("Not enough brains to perform crossbreeding. Required: %d, Available: %d"), NumWinners, Brains.Num());
        return;
    }

    Brains.Sort([](const FPBG_NNNeuralNetwork& A, const FPBG_NNNeuralNetwork& B)
    {
        return A.Fitness > B.Fitness; 
    });

    TArray<FPBG_NNNeuralNetwork> Winners;
    for (int32 i = 0; i < NumWinners; i++)
    {
        Winners.Add(Brains[i]);
    }

    TArray<FPBG_NNNeuralNetwork> NewBrains;
    while (NewBrains.Num() < AmountOfAgents)
    {
        const FPBG_NNNeuralNetwork& Parent1 = Winners[FMath::RandRange(0, Winners.Num() - 1)];
        const FPBG_NNNeuralNetwork& Parent2 = Winners[FMath::RandRange(0, Winners.Num() - 1)];

        FPBG_NNNeuralNetwork Offspring = CrossBreed(Parent1, Parent2);

        Offspring.Mutate(MutationRate, MutationStrength);

        NewBrains.Add(Offspring);
    }

    Brains = NewBrains;

    UE_LOG(LogTemp, Log, TEXT("Crossbreeding complete. New generation of %d brains created."), NewBrains.Num());
}

