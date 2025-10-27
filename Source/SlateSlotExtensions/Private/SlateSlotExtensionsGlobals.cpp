// Copyright (c) 2024 That Strange Creature & Joseph Sierejko. All rights reserved.


#include "SlateSlotExtensionsGlobals.h"

#include "SlateSlotExtensionsSubsystem.h"
#include "SlateSlotExtensionUtils.h"
#include "Widget/ExtensionWidget.h"
#include "Widget/ExtensionWidgetSlot.h"

void USlateSlotExtensionsGlobals::RegisterExtension(const FGameplayTag& RegistrationTag, UExtensionWidget* ExtensionWidget)
{
	IF_GET_SSE_SUBSYSTEM(ExtensionWidget,
		SSESubsystem->RegisterExtension(RegistrationTag, ExtensionWidget);, )
}

void USlateSlotExtensionsGlobals::UnregisterExtension(const FGameplayTag& RegistrationTag, const UObject* WorldContextObject)
{
	IF_GET_SSE_SUBSYSTEM(WorldContextObject,
		SSESubsystem->UnregisterExtension(RegistrationTag);, )
}

ESSEValidationExecs USlateSlotExtensionsGlobals::BP_GetExtensionContentAs(const UObject* WorldContextObject, const FGameplayTag RegisteredTag, TSubclassOf<UWidget> WidgetClass, UWidget*& Content)
{
	if(IsValid(WidgetClass))
	{
		if(Content = GetExtensionContent(WorldContextObject, RegisteredTag); IsValid(Content) && Content->GetClass() == WidgetClass)
		{
			return ESSEValidationExecs::Valid;
		}
	}
	return ESSEValidationExecs::Invalid;
}


UWidget* USlateSlotExtensionsGlobals::GetExtensionContent(const UObject* WorldContextObject, const FGameplayTag RegisteredTag)
{
	IF_GET_SSE_SUBSYSTEM(WorldContextObject,
		return SSESubsystem->GetExtensionContent(RegisteredTag);, return nullptr;)
}

void USlateSlotExtensionsGlobals::SetExtensionContent(const UObject* WorldContextObject, const FGameplayTag RegisteredTag, UWidget* Content)
{
	IF_GET_SSE_SUBSYSTEM(WorldContextObject,
		SSESubsystem->SetExtensionContent(RegisteredTag, Content);, )
}

void USlateSlotExtensionsGlobals::ClearExtensionContent(const UObject* WorldContextObject, const FGameplayTag RegisteredTag)
{
	IF_GET_SSE_SUBSYSTEM(WorldContextObject,
		SSESubsystem->ClearContentFromExtension(RegisteredTag);, )
}

bool USlateSlotExtensionsGlobals::IsExtensionOccupied(const UObject* WorldContextObject, const FGameplayTag RegisteredTag)
{
	IF_GET_SSE_SUBSYSTEM(WorldContextObject,
		return SSESubsystem->IsOccupied(RegisteredTag);
		,
		return false; );
}

UExtensionWidgetSlot* USlateSlotExtensionsGlobals::SlotAsExtensionSlot(const UWidget* Widget)
{
	return IsValid(Widget) ? Cast<UExtensionWidgetSlot>(Widget->Slot) : nullptr;
}
