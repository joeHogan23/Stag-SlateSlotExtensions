// Copyright (c) 2024 That Strange Creature & Joseph Sierejko. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ContentWidget.h"
#include "Slate/SExtensionWidget.h"
#include "ExtensionWidget.generated.h"

class UExtensionWidgetSlot;
/**
 * 
 */
UCLASS()
class SLATESLOTEXTENSIONS_API UExtensionWidget : public UContentWidget
{
	GENERATED_BODY()

protected:

	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void OnWidgetRebuilt() override;

	// UPanelWidget
	
	virtual UClass* GetSlotClass() const override;
	
	virtual void OnSlotAdded(UPanelSlot* InSlot) override;
	virtual void OnSlotRemoved(UPanelSlot* InSlot) override;
	
	// ~UPanelWidget
	
	void RebuildExtensionWidgetContent() const;

public:
	virtual void SynchronizeProperties() override;
	virtual void ReleaseSlateResources(bool bReleaseChildren) override;
	
	UFUNCTION(BlueprintCallable, Category=SlateSlotExtensions)
	UExtensionWidgetSlot* GetExtensionWidgetSlot() const;

	UFUNCTION(BlueprintCallable, Category=SlateSlotExtensions)
	UExtensionWidgetSlot* SetExtensionContent(UWidget* Content);

	UFUNCTION(BlueprintCallable, Category=SlateSlotExtensions)
	UWidget* GetExtensionContent() const;

	UFUNCTION(BlueprintCallable, Category=SlateSlotExtensions)
	void ClearContent();

#if WITH_EDITOR
	virtual const FText GetPaletteCategory() override;
#endif
	
	//This is the tag used to look-up this widget from the @SlotExtensionsSubsystem
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Layout, meta=(DisplayPriority=1))
	FGameplayTag RegistrationTag;

protected:
	TSharedPtr<SExtensionWidget> MyExtensionWidget;
};
