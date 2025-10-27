// Copyright (c) 2024 That Strange Creature & Joseph Sierejko. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/SPanel.h"

struct FGameplayTag;
/**
 * 
 */
class SLATESLOTEXTENSIONS_API SExtensionWidget : public SPanel
{
public:

	SLATE_DECLARE_WIDGET(SExtensionWidget, SPanel)
	
	SLATE_BEGIN_ARGS(SExtensionWidget) :
			_HAlign(HAlign_Fill)
		,	_VAlign(VAlign_Fill)
		,	_Padding()
		,	_Content()
		{	}

		SLATE_ARGUMENT(EHorizontalAlignment, HAlign)
		SLATE_ARGUMENT(EVerticalAlignment, VAlign)
		SLATE_ATTRIBUTE(FMargin, Padding)
		SLATE_DEFAULT_SLOT(FArguments, Content)
		
	SLATE_END_ARGS()

	SExtensionWidget();
	
	void Construct(const FArguments& InArgs);

	virtual void SetContent(const FGameplayTag& SlotTag, const TSharedRef<SWidget>& Content);
	virtual void ClearContent();

	void SetHorizontalAlignment(const EHorizontalAlignment& HorizontalAlignment);
	void SetVerticalAlignment(const EVerticalAlignment& VerticalAlignment);

	void SetPadding(const FMargin& Padding);
	
	EHorizontalAlignment GetHorizontalAlignment() const { return ChildSlot.GetHorizontalAlignment(); }
	EVerticalAlignment GetVerticalAlignment() const { return ChildSlot.GetVerticalAlignment(); }
	FMargin GetPadding() const { return ChildSlot.GetPadding(); }

	virtual FVector2D ComputeDesiredSize(float) const override;

	virtual void OnArrangeChildren(const FGeometry& AllottedGeometry, FArrangedChildren& ArrangedChildren) const override;

	virtual FChildren* GetChildren() override;
	
protected:
	struct FSlotExtensionWidgetOneChildSlot final : ::TSingleWidgetChildrenWithBasicLayoutSlot<EInvalidateWidgetReason::None>
	{
		friend SExtensionWidget;
		using ::TSingleWidgetChildrenWithBasicLayoutSlot<EInvalidateWidgetReason::None>::TSingleWidgetChildrenWithBasicLayoutSlot;
	};

	FSlotExtensionWidgetOneChildSlot ChildSlot;
};
