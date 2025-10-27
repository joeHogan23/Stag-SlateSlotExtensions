// Copyright (c) 2024 That Strange Creature & Joseph Sierejko. All rights reserved.


#include "Slate/SExtensionWidget.h"

#include "GameplayTagContainer.h"
#include "SlateOptMacros.h"
#include "Layout/ArrangedChildren.h"
#include "Layout/LayoutUtils.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

SLATE_IMPLEMENT_WIDGET(SExtensionWidget)

void SExtensionWidget::PrivateRegisterAttributes(FSlateAttributeInitializer& Initializer)
{
	SLATE_ADD_MEMBER_ATTRIBUTE_DEFINITION_WITH_NAME(Initializer, "SlotPadding", ChildSlot.SlotPaddingAttribute, EInvalidateWidgetReason::Layout);
}

SExtensionWidget::SExtensionWidget() : ChildSlot(this){}

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION
void SExtensionWidget::Construct(const FArguments& InArgs)
{
	SetHorizontalAlignment(InArgs._HAlign);
	SetVerticalAlignment(InArgs._VAlign);
	SetPadding(InArgs._Padding.Get());
	
	ChildSlot
	.HAlign(InArgs._HAlign)
	.VAlign(InArgs._VAlign)
	.Padding(InArgs._Padding)
	[
		InArgs._Content.Widget
	]; 
}

void SExtensionWidget::SetContent(const FGameplayTag& SlotTag, const TSharedRef<SWidget>& Content)
{
	ChildSlot
	[
		Content != SNullWidget::NullWidget ?
		Content :
		SNew(SOverlay)
		+ SOverlay::Slot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			SNew(STextBlock)
			.Justification(ETextJustify::Center)
			.TextStyle(&FCoreStyle::Get().GetWidgetStyle<FTextBlockStyle>("NormalText"))
			.Text(FText::FromString(SlotTag.IsValid() ? SlotTag.ToString() : "Invalid Tag"))
			.AutoWrapText(true)
		]
	];
}

void SExtensionWidget::ClearContent()
{
	ChildSlot
	[
		SNullWidget::NullWidget
	];
}

END_SLATE_FUNCTION_BUILD_OPTIMIZATION

void SExtensionWidget::SetHorizontalAlignment(const EHorizontalAlignment& HorizontalAlignment)
{
	ChildSlot.SetHorizontalAlignment(HorizontalAlignment);
}

void SExtensionWidget::SetVerticalAlignment(const EVerticalAlignment& VerticalAlignment)
{
	ChildSlot.SetVerticalAlignment(VerticalAlignment);
}

void SExtensionWidget::SetPadding(const FMargin& Padding)
{
	ChildSlot.SetPadding(Padding);
}

FVector2D SExtensionWidget::ComputeDesiredSize(float) const
{
	return ChildSlot.GetWidget()->GetVisibility() != EVisibility::Collapsed ?
		ChildSlot.GetWidget()->GetDesiredSize() : FVector2D::Zero();
}

void SExtensionWidget::OnArrangeChildren(const FGeometry& AllottedGeometry, FArrangedChildren& ArrangedChildren) const
{
	if(ArrangedChildren.Accepts(ChildSlot.GetWidget()->GetVisibility()))
	{
		AlignmentArrangeResult XAlignment = AlignChild<Orient_Horizontal>(AllottedGeometry.GetLocalSize().X, ChildSlot, ChildSlot.GetPadding());
		AlignmentArrangeResult YAlignment = AlignChild<Orient_Vertical>(AllottedGeometry.GetLocalSize().Y, ChildSlot, ChildSlot.GetPadding());

		ArrangedChildren.AddWidget(
			AllottedGeometry.MakeChild(
				ChildSlot.GetWidget(),
				{ XAlignment.Offset, YAlignment.Offset },
				{ XAlignment.Size, YAlignment.Size}
				));
	}
}

FChildren* SExtensionWidget::GetChildren()
{
	return &ChildSlot;
}
