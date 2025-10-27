// Copyright (c) 2024 That Strange Creature & Joseph Sierejko. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/PanelSlot.h"
#include "Layout/Margin.h"
#include "ExtensionWidgetSlot.generated.h"

class SWidget;
struct FGameplayTag;
enum EVerticalAlignment : int;
enum EHorizontalAlignment : int;
struct FMargin;
/**
 * 
 */
UCLASS()
class SLATESLOTEXTENSIONS_API UExtensionWidgetSlot : public UPanelSlot
{
	GENERATED_BODY()

	friend class SExtensionWidget;

public:

	virtual void SynchronizeProperties() override;

	void BuildSlot(const FGameplayTag& InRegistrationTag, const TSharedRef<SExtensionWidget>& InExtensionWidget);
	
	UFUNCTION(BlueprintCallable, Category="Layout|Extension Widget Slot")
	void SetPadding(const FMargin InPadding);

	UFUNCTION(BlueprintCallable, Category="Layout|Extension Widget Slot")
	void SetHorizontalAlignment(const EHorizontalAlignment InHorizontalAlignment);

	UFUNCTION(BlueprintCallable, Category="Layout|Extension Widget Slot")
	void SetVerticalAlignment(const EVerticalAlignment InVerticalAlignment);

private:
	UPROPERTY(EditAnywhere, Category="Layout|Extension Widget Slot")
	FMargin Padding;

	UPROPERTY(EditAnywhere, Category="Layout|Extension Widget Slot")
	TEnumAsByte<EHorizontalAlignment> HorizontalAlignment;

	UPROPERTY(EditAnywhere, Category="Layout|Extension Widget Slot")
	TEnumAsByte<EVerticalAlignment> VerticalAlignment;
	
	TWeakPtr<SExtensionWidget> ExtensionWidget;
};
