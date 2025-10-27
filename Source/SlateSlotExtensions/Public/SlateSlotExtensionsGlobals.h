// Copyright (c) 2024 That Strange Creature & Joseph Sierejko. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "SlateSlotExtensionTypes.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SlateSlotExtensionsGlobals.generated.h"

class UExtensionWidgetSlot;
class UWidget;
/**
 * 
 */
UCLASS()
class SLATESLOTEXTENSIONS_API USlateSlotExtensionsGlobals : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

	friend class UExtensionWidget;
protected:

	static void RegisterExtension(const FGameplayTag& RegistrationTag, UExtensionWidget* ExtensionWidget);
	static void UnregisterExtension(const FGameplayTag& RegistrationTag, const UObject* WorldContextObject);

public:
	UFUNCTION(BlueprintCallable, DisplayName="Get Extension Content As", Category=SlateSlotExtensions, meta=(WorldContext="WorldContextObject", ExpandEnumAsExecs="ReturnValue", DeterminesOutputType="WidgetClass", DynamicOutputParam="Content"))
	static ESSEValidationExecs BP_GetExtensionContentAs(const UObject* WorldContextObject, const FGameplayTag RegisteredTag, TSubclassOf<UWidget> WidgetClass, UWidget*& Content);
	
	UFUNCTION(BlueprintPure, Category=SlateSlotExtensions, meta=(WorldContext="WorldContextObject"))
	static UWidget* GetExtensionContent(const UObject* WorldContextObject, const FGameplayTag RegisteredTag);

	template<typename WidgetT = UWidget>
	static WidgetT* NativeGetExtensionContentAs(const UObject* WorldContextObject, const FGameplayTag& RegisteredTag);
	
	UFUNCTION(BlueprintCallable, Category=SlateSlotExtensions, meta=(WorldContext="WorldContextObject"))
	static void SetExtensionContent(const UObject* WorldContextObject, const FGameplayTag RegisteredTag, UWidget* Content);

	UFUNCTION(BlueprintCallable, Category=SlateSlotExtensions, meta=(WorldContext="WorldContextObject"))
	static void ClearExtensionContent(const UObject* WorldContextObject, const FGameplayTag RegisteredTag);

	UFUNCTION(BlueprintPure, Category=SlateSlotExtensions, meta=(WorldContext="WorldContextObject"))
	static bool IsExtensionOccupied(const UObject* WorldContextObject, const FGameplayTag RegisteredTag);
	
	UFUNCTION(BlueprintPure, Category=SlateSlotExtensions)
	static UExtensionWidgetSlot* SlotAsExtensionSlot(const UWidget* Widget);
};

template <typename WidgetT>
WidgetT* USlateSlotExtensionsGlobals::NativeGetExtensionContentAs(const UObject* WorldContextObject, const FGameplayTag& RegisteredTag)
{
	return Cast<WidgetT>(GetExtensionContent(WorldContextObject, RegisteredTag));
}
