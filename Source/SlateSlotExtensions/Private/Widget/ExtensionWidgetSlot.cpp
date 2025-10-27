// Copyright (c) 2024 That Strange Creature & Joseph Sierejko. All rights reserved.


#include "Widget/ExtensionWidgetSlot.h"

#include "Components/Widget.h"
#include "Slate/SExtensionWidget.h"

void UExtensionWidgetSlot::SynchronizeProperties()
{
	Super::SynchronizeProperties();

	SetPadding(Padding);
	SetHorizontalAlignment(HorizontalAlignment);
	SetVerticalAlignment(VerticalAlignment);
}

void UExtensionWidgetSlot::BuildSlot(const FGameplayTag& InRegistrationTag, const TSharedRef<SExtensionWidget>& InExtensionWidget)
{
	ExtensionWidget = InExtensionWidget;

	SynchronizeProperties();

	ExtensionWidget.Pin()->SetContent(InRegistrationTag, Content ? Content->TakeWidget() : SNullWidget::NullWidget);
}

void UExtensionWidgetSlot::SetPadding(const FMargin InPadding)
{
	Padding = InPadding;
	if(ExtensionWidget.IsValid())
	{
		ExtensionWidget.Pin()->SetPadding(Padding);
	}
}

void UExtensionWidgetSlot::SetHorizontalAlignment(const EHorizontalAlignment InHorizontalAlignment)
{
	HorizontalAlignment = InHorizontalAlignment;
	if(ExtensionWidget.IsValid())
	{
		ExtensionWidget.Pin()->SetHorizontalAlignment(HorizontalAlignment);
	}
}

void UExtensionWidgetSlot::SetVerticalAlignment(const EVerticalAlignment InVerticalAlignment)
{
	VerticalAlignment = InVerticalAlignment;
	if(ExtensionWidget.IsValid())
	{
		ExtensionWidget.Pin()->SetVerticalAlignment(VerticalAlignment);
	}
}
