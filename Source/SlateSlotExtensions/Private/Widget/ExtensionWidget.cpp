// Copyright (c) 2024 That Strange Creature & Joseph Sierejko. All rights reserved.


#include "Widget/ExtensionWidget.h"

#include "SlateSlotExtensionsGlobals.h"
#include "SlateSlotExtensionsPaletteCategories.h"
#include "Widget/ExtensionWidgetSlot.h"
#include "Widgets/Layout/SSpacer.h"

TSharedRef<SWidget> UExtensionWidget::RebuildWidget()
{
	MyExtensionWidget = SNew(SExtensionWidget);
	RebuildExtensionWidgetContent();

	return MyExtensionWidget.ToSharedRef();
}

void UExtensionWidget::OnWidgetRebuilt()
{
	USlateSlotExtensionsGlobals::RegisterExtension(RegistrationTag, this);
}

UClass* UExtensionWidget::GetSlotClass() const
{
	return UExtensionWidgetSlot::StaticClass();
}

void UExtensionWidget::OnSlotAdded(UPanelSlot* InSlot)
{
	if(MyExtensionWidget.IsValid())
	{
		CastChecked<UExtensionWidgetSlot>(InSlot)->BuildSlot(RegistrationTag, MyExtensionWidget.ToSharedRef());
	}
}

void UExtensionWidget::OnSlotRemoved(UPanelSlot* InSlot)
{
	if(MyExtensionWidget.IsValid())
	{
#if WITH_EDITOR
		if(IsDesignTime())
		{
			MyExtensionWidget->SetContent(RegistrationTag, SNullWidget::NullWidget);
			return;
		}
#endif

		MyExtensionWidget->SetContent(RegistrationTag, SNew(SSpacer));
	}
}

void UExtensionWidget::RebuildExtensionWidgetContent() const
{
	if(GetChildrenCount() > 0)
	{
		CastChecked<UExtensionWidgetSlot>(GetContentSlot())->BuildSlot(RegistrationTag, MyExtensionWidget.ToSharedRef());
		return;
	}

#if WITH_EDITOR
	if(IsDesignTime())
	{
		MyExtensionWidget->SetContent(RegistrationTag, SNullWidget::NullWidget);
		return;
	}
#endif

	MyExtensionWidget->SetContent(RegistrationTag, SNew(SSpacer));
}

void UExtensionWidget::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	RebuildExtensionWidgetContent();
}

void UExtensionWidget::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren);
	USlateSlotExtensionsGlobals::UnregisterExtension(RegistrationTag, this);
	MyExtensionWidget.Reset();
}

UExtensionWidgetSlot* UExtensionWidget::GetExtensionWidgetSlot() const
{
	return Cast<UExtensionWidgetSlot>(GetContentSlot());
}

UExtensionWidgetSlot* UExtensionWidget::SetExtensionContent(UWidget* Content)
{
	return Cast<UExtensionWidgetSlot>(SetContent(Content));
}

UWidget* UExtensionWidget::GetExtensionContent() const
{
	return GetContent();
}

void UExtensionWidget::ClearContent()
{
	if(MyExtensionWidget.IsValid())
	{
		ClearChildren();
		MyExtensionWidget->ClearContent();
	}
}

#if WITH_EDITOR
const FText UExtensionWidget::GetPaletteCategory()
{
	return SSEPaletteCategories::Default;
}
#endif
