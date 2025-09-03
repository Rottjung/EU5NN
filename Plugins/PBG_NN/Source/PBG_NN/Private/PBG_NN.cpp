// Copyright Epic Games, Inc. All Rights Reserved.

#include "PBG_NN.h"

#define LOCTEXT_NAMESPACE "FPBG_NNModule"

void FPBG_NNModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
}

void FPBG_NNModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FPBG_NNModule, PBG_NN)