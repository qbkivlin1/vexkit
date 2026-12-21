#pragma once

#include "CoreMinimal.h"
#include "IPropertyTypeCustomization.h"
#include "PropertyHandle.h"

class FVexKit_ChannelVariablesCustomization : public IPropertyTypeCustomization
{
public:
	static TSharedRef<IPropertyTypeCustomization> MakeInstance();
    
	virtual void CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils) override;
	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils) override;

	virtual bool ShouldInlineKey() const override;

private:
	TSharedPtr<IPropertyHandle> VariablesHandle;
	TArray<TSharedPtr<IPropertyHandle>> VariableHandles;
    
	void GenerateVariableRow(IDetailChildrenBuilder& ChildBuilder, TSharedRef<IPropertyHandle> VariableHandle, int32 Index);
};

class FVexKit_DrawSettingsCustomization : public IPropertyTypeCustomization
{
public:
	static TSharedRef<IPropertyTypeCustomization> MakeInstance();
    
	virtual void CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils) override;
	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils) override;

private:
	TSharedRef<SWidget> MakeToggleButton(TSharedPtr<IPropertyHandle> Handle, const FSlateBrush* Icon, const FText& Tooltip);
	TSharedRef<SWidget> MakeSliderRow(TSharedPtr<IPropertyHandle> Handle, const FText& Label, int32 Min, int32 Max);
};

// Customization for FVexKitDataNode - optimizes Log display for long text
class FVexKit_DataNodeCustomization : public IPropertyTypeCustomization
{
public:
	static TSharedRef<IPropertyTypeCustomization> MakeInstance();
    
	virtual void CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils) override;
	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils) override;

private:
	TSharedRef<SWidget> MakeLogWidget(TSharedPtr<IPropertyHandle> LogHandle, const FText& Label);
	TSharedPtr<IPropertyHandle> LogHandle;
	TSharedPtr<IPropertyHandle> LogParameterChangedHandle;
};
