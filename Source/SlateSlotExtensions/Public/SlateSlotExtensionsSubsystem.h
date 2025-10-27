// Copyright (c) 2024 That Strange Creature & Joseph Sierejko. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SlateSlotExtensionsSubsystem.generated.h"

class UExtensionWidgetSlot;
class UExtensionWidget;
class UWidget;
/**
 * 
 */

USTRUCT()
struct FSlateSlotExtensionPair
{
	GENERATED_BODY()

	FSlateSlotExtensionPair() = default;
	FSlateSlotExtensionPair(const FGameplayTag& RegistrationTag, UExtensionWidget* SlotExtensionWidget)
	: RegisteredTag(RegistrationTag), SlotExtension(SlotExtensionWidget){}

	const FGameplayTag& GetRegisteredTag() const { return RegisteredTag; }
	UExtensionWidget* GetSlotExtension() const { return SlotExtension; }

	bool operator==(const FGameplayTag& OtherTag) const
	{
		return RegisteredTag.MatchesTagExact(OtherTag);
	}

	bool operator!=(const FGameplayTag& OtherTag) const
	{
		return !RegisteredTag.MatchesTagExact(OtherTag);
	}

	bool operator==(const FSlateSlotExtensionPair& OtherPair) const
	{
		return SlotExtension == OtherPair.GetSlotExtension() && RegisteredTag.MatchesTagExact(OtherPair.GetRegisteredTag());
	}

	bool operator!=(const FSlateSlotExtensionPair& OtherPair) const
	{
		return SlotExtension != OtherPair.GetSlotExtension() || !RegisteredTag.MatchesTagExact(OtherPair.GetRegisteredTag());
	}
	
private:
	UPROPERTY()
	FGameplayTag RegisteredTag = FGameplayTag::EmptyTag;

	UPROPERTY()
	TObjectPtr<UExtensionWidget> SlotExtension = nullptr;
};

USTRUCT()
struct FSlateSlotExtensionList
{
	GENERATED_BODY()

	bool Contains(const FGameplayTag& RegisteredTag) const;

	UExtensionWidget* FindExtension(const FGameplayTag& RegisteredTag) const;

	bool Register(const FGameplayTag& RegistrationTag, UExtensionWidget* SlotExtensionWidget);
	bool Unregister(const FGameplayTag& RegisteredTag);
	
private:
	UPROPERTY()
	TArray<FSlateSlotExtensionPair> SlotExtensions;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FExtensionRegisteredDelegate, FGameplayTag, RegisteredTag, UExtensionWidget*, RegisteredExtension);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FExtensionUnregisteredDelegate, FGameplayTag, UnregisteredTag);

UCLASS()
class SLATESLOTEXTENSIONS_API USlateSlotExtensionsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	friend class USlateSlotExtensionsGlobals;

public:
	static USlateSlotExtensionsSubsystem* Get(const UObject* WorldContextObject);
	
	UFUNCTION(BlueprintCallable, Category=SlateSlotExtensions)
	UWidget* GetExtensionContent(const FGameplayTag RegisteredTag) const;

	UFUNCTION(BlueprintCallable, Category=SlateSlotExtensions)
	bool IsOccupied(FGameplayTag RegisteredTag) const;
	
	UFUNCTION(BlueprintCallable, Category=SlateSlotExtensions)
	void SetExtensionContent(const FGameplayTag RegisteredTag, UWidget* Content);
	
	UFUNCTION(BlueprintCallable, Category=SlateSlotExtensions)
	void ClearContentFromExtension(const FGameplayTag RegisteredTag);
	
	UFUNCTION(BlueprintCallable, Category=SlateSlotExtensions)
	UExtensionWidget* FindExtensionByTag(const FGameplayTag RegisteredTag) const;

	UPROPERTY(BlueprintAssignable)
	FExtensionRegisteredDelegate OnExtensionRegistered;

	UPROPERTY(BlueprintAssignable)
	FExtensionUnregisteredDelegate OnExtensionUnregistered;
	
private:
	void RegisterExtension(const FGameplayTag& RegistrationTag, UExtensionWidget* ExtensionWidget);
	void UnregisterExtension(const FGameplayTag& RegisteredTag);

	UPROPERTY()
	FSlateSlotExtensionList ExtensionList;
};
