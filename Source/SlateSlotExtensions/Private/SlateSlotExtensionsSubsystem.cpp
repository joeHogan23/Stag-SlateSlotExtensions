// Copyright (c) 2024 That Strange Creature & Joseph Sierejko. All rights reserved.


#include "SlateSlotExtensionsSubsystem.h"

#include "Components/Widget.h"
#include "Engine/GameInstance.h"
#include "Widget/ExtensionWidget.h"

bool FSlateSlotExtensionList::Contains(const FGameplayTag& RegisteredTag) const
{
	return SlotExtensions.ContainsByPredicate([RegisteredTag](const FSlateSlotExtensionPair& Pair)
	{
		return Pair == RegisteredTag;
	});
}

UExtensionWidget* FSlateSlotExtensionList::FindExtension(const FGameplayTag& RegisteredTag) const
{
	if(const FSlateSlotExtensionPair* SlotExtensionPair = SlotExtensions.FindByPredicate([RegisteredTag](const FSlateSlotExtensionPair& Pair) { return Pair == RegisteredTag; }))
	{
		return SlotExtensionPair->GetSlotExtension();
	}
	return nullptr;
}

bool FSlateSlotExtensionList::Register(const FGameplayTag& RegistrationTag, UExtensionWidget* SlotExtensionWidget)
{
	if(Contains(RegistrationTag) || !IsValid(SlotExtensionWidget))
	{
		return false;
	}

	SlotExtensions.AddUnique({RegistrationTag, SlotExtensionWidget});
	return true;
}

bool FSlateSlotExtensionList::Unregister(const FGameplayTag& RegisteredTag)
{
	if(const int32 Index = SlotExtensions.IndexOfByPredicate([RegisteredTag](const FSlateSlotExtensionPair& Pair)
	{
		return Pair == RegisteredTag;
	}); Index != INDEX_NONE)
	{
		SlotExtensions.RemoveAt(Index);
		return true;
	}
	return false;
}

USlateSlotExtensionsSubsystem* USlateSlotExtensionsSubsystem::Get(const UObject* WorldContextObject)
{
	if(WorldContextObject)
	{
		if(UWorld* World = WorldContextObject->GetWorld())
		{
			if(World->GetGameInstance())
			{
				return World->GetGameInstance()->GetSubsystem<USlateSlotExtensionsSubsystem>();
			}
		}
	}
	return nullptr;
}

UWidget* USlateSlotExtensionsSubsystem::GetExtensionContent(const FGameplayTag RegisteredTag) const
{
	if(const UExtensionWidget* SlotExtensionWidget = FindExtensionByTag(RegisteredTag); IsValid(SlotExtensionWidget))
	{
		return SlotExtensionWidget->GetExtensionContent();
	}
	return nullptr;
}

bool USlateSlotExtensionsSubsystem::IsOccupied(const FGameplayTag RegisteredTag) const
{
	return IsValid(GetExtensionContent(RegisteredTag));
}

void USlateSlotExtensionsSubsystem::SetExtensionContent(const FGameplayTag RegisteredTag, UWidget* Content)
{
	if(UExtensionWidget* SlotExtensionWidget = FindExtensionByTag(RegisteredTag); IsValid(SlotExtensionWidget))
	{
		SlotExtensionWidget->SetContent(Content);
	}
}

void USlateSlotExtensionsSubsystem::ClearContentFromExtension(const FGameplayTag RegisteredTag)
{
	if(UExtensionWidget* SlotExtensionWidget = FindExtensionByTag(RegisteredTag); IsValid(SlotExtensionWidget))
	{
		SlotExtensionWidget->ClearContent();
	}
}

UExtensionWidget* USlateSlotExtensionsSubsystem::FindExtensionByTag(const FGameplayTag RegisteredTag) const
{
	return ExtensionList.FindExtension(RegisteredTag);
}

void USlateSlotExtensionsSubsystem::RegisterExtension(const FGameplayTag& RegistrationTag, UExtensionWidget* ExtensionWidget)
{
	if(ExtensionList.Register(RegistrationTag, ExtensionWidget))
	{
		OnExtensionRegistered.Broadcast(RegistrationTag, ExtensionWidget);
	}
}

void USlateSlotExtensionsSubsystem::UnregisterExtension(const FGameplayTag& RegisteredTag)
{
	if(ExtensionList.Unregister(RegisteredTag))
	{
		OnExtensionUnregistered.Broadcast(RegisteredTag);
	}
}
