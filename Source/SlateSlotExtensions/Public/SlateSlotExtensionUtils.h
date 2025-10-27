// Copyright (c) 2024 That Strange Creature & Joseph Sierejko. All rights reserved.

#pragma once

#include "CoreMinimal.h"
/**
 * 
 */

///@param OutSubsystem Returns the Subsystem
///@param WorldContext Object used to get Subsystem
#define GET_SSE_SUBSYSTEM(OutSubsystem, WorldContext)\
USlateSlotExtensionsSubsystem* OutSubsystem = USlateSlotExtensionsSubsystem::Get(WorldContext)

///@param WorldContext Object used to get Subsystem
///@param A If Subsystem is Valid, execute A
///@param B If Subsystem is Invalid, execute B
///@note The SlateSlotExtensionSubsystem is defined as SSESubsystem
#define IF_GET_SSE_SUBSYSTEM(WorldContext, A, B) \
if(GET_SSE_SUBSYSTEM(SSESubsystem, WorldContext)) \
{ A } else { B }