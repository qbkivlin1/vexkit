#include "VexKitCustomization.h"

#include "DetailLayoutBuilder.h"
#include "DetailWidgetRow.h"
#include "IDetailChildrenBuilder.h"
#include "StructView.h"
#include "InstancedStruct.h"
#include "VexKitType.h"
#include "VexKitDrawSettings.h"
#include "VexKitNode/VexKitNodeBase.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Input/SSpinBox.h"
#include "Widgets/Input/SMultiLineEditableTextBox.h"
#include "Widgets/Layout/SWrapBox.h"
#include "Widgets/Layout/SSeparator.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SExpandableArea.h"
#include "HAL/PlatformApplicationMisc.h"

#define LOCTEXT_NAMESPACE "FVexKit_ChannelVariablesCustomization"
#pragma optimize("",off)
TSharedRef<IPropertyTypeCustomization> FVexKit_ChannelVariablesCustomization::MakeInstance()
{
    return MakeShareable(new FVexKit_ChannelVariablesCustomization());
}

void FVexKit_ChannelVariablesCustomization::CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
    HeaderRow
    .NameContent()
    [
        PropertyHandle->CreatePropertyNameWidget()
    ]
    .ValueContent()
    [
        PropertyHandle->CreatePropertyValueWidget()
    ];
}

void FVexKit_ChannelVariablesCustomization::CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
    VariablesHandle = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKit_ChannelVariables, Variables));
    if (!VariablesHandle.IsValid())
    {
        return;
    }

    uint32 NumVariables = 0;
    VariablesHandle->GetNumChildren(NumVariables);
    VariableHandles.Empty(NumVariables);

    for (uint32 I = 0; I < NumVariables; ++I)
    {
        TSharedRef<IPropertyHandle> VariableHandle = VariablesHandle->GetChildHandle(I).ToSharedRef();
        VariableHandles.Add(VariableHandle);
        
        GenerateVariableRow(ChildBuilder, VariableHandle, I);
    }
}

bool FVexKit_ChannelVariablesCustomization::ShouldInlineKey() const
{
    return true;
}

void FVexKit_ChannelVariablesCustomization::GenerateVariableRow(IDetailChildrenBuilder& ChildBuilder, TSharedRef<IPropertyHandle> VariableHandle, int32 Index)
{
    TSharedPtr<IPropertyHandle> TypeTermHandle = VariableHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKit_Variable, TypeTerm));
    TSharedPtr<IPropertyHandle> IdentifierHandle = TypeTermHandle.IsValid() ? TypeTermHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKit_TypeTerm, Identifier)) : nullptr;
    TSharedPtr<IPropertyHandle> InstancedStructHandle = VariableHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKit_Variable, InstancedStruct));

    FString IdentifierValue;
    if (IdentifierHandle.IsValid())
    {
        IdentifierHandle->GetValue(IdentifierValue);
    }
    FText DisplayName = IdentifierValue.IsEmpty() 
        ? FText::Format(LOCTEXT("VariableDisplayName", "Variable {0}"), FText::AsNumber(Index))
        : FText::FromString(IdentifierValue);
    
    void* InstancedStructRawPtr = nullptr;
    if(InstancedStructHandle.IsValid())
    {
        InstancedStructHandle->GetValueData(InstancedStructRawPtr);
    }

    if(InstancedStructRawPtr)
    {
        FInstancedStruct* InstancedStructPtr = reinterpret_cast<FInstancedStruct*>(InstancedStructRawPtr);
        const UScriptStruct* ScriptStruct = InstancedStructPtr->GetScriptStruct();
        static FName Name_Value = FName(TEXT("Value"));
        static FString String_FVC = TEXT("FVexKit_");
        FName ChildPropertyName = ScriptStruct->GetStructCPPName().StartsWith(String_FVC) ? Name_Value : NAME_None;
        TSharedRef<FStructOnScope> StructOnScope = MakeShared<FStructOnScope>(InstancedStructPtr->GetScriptStruct(), InstancedStructPtr->GetMutableMemory());
        IDetailPropertyRow* DetailPropertyRow = ChildBuilder.AddExternalStructureProperty(StructOnScope, ChildPropertyName);
        DetailPropertyRow->DisplayName(DisplayName);
    }
}
#pragma optimize("",on)
#undef LOCTEXT_NAMESPACE

// ===================== FVexKit_DrawSettingsCustomization =====================
#define LOCTEXT_NAMESPACE "FVexKit_DrawSettingsCustomization"

TSharedRef<IPropertyTypeCustomization> FVexKit_DrawSettingsCustomization::MakeInstance()
{
    return MakeShareable(new FVexKit_DrawSettingsCustomization());
}

void FVexKit_DrawSettingsCustomization::CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
    HeaderRow.NameContent()
    [
        SNew(STextBlock)
        .Text(LOCTEXT("DrawSettings", "Display Options"))
        .Font(IDetailLayoutBuilder::GetDetailFontBold())
    ];
}

void FVexKit_DrawSettingsCustomization::CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
    // Get handles
    auto H_DrawPrim = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawPrim));
    auto H_DrawEdge = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawEdge));
    auto H_DrawPoint = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawPoint));
    auto H_DrawPrimHitProxy = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawPrimHitProxy));
    auto H_DrawEdgeHitProxy = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawEdgeHitProxy));
    auto H_DrawPointHitProxy = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawPointHitProxy));
    auto H_PointSize = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, PointSize));
    auto H_EdgeSize = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, EdgeSize));
    auto H_DrawVertexNormal = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawVertexNormal));
    auto H_DrawPointNormal = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawPointNormal));
    auto H_DrawPrimNormal = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawPrimNormal));
    auto H_DrawPtNum = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawPtNum));
    auto H_DrawVtxNum = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawVtxNum));
    auto H_DrawPrimNum = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDrawSettings, bDrawPrimNum));

    // Geometry Section
    ChildBuilder.AddCustomRow(LOCTEXT("GeometryRow", "Geometry"))
    .NameContent()
    [
        SNew(STextBlock)
        .Text(LOCTEXT("Geometry", "Geometry"))
        .Font(IDetailLayoutBuilder::GetDetailFontBold())
    ]
    .ValueContent()
    .MaxDesiredWidth(200.f)
    [
        SNew(SHorizontalBox)
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawPrim, FAppStyle::GetBrush("Icons.Cube"), LOCTEXT("DrawPrim", "Draw Primitives")) ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawEdge, FAppStyle::GetBrush("Icons.Visible"), LOCTEXT("DrawEdge", "Draw Edges")) ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawPoint, FAppStyle::GetBrush("Icons.CircleFilled"), LOCTEXT("DrawPoint", "Draw Points")) ]
    ];

    // HitProxy Section
    ChildBuilder.AddCustomRow(LOCTEXT("HitProxyRow", "HitProxy"))
    .NameContent()
    [
        SNew(STextBlock)
        .Text(LOCTEXT("HitProxy", "Selectable"))
        .Font(IDetailLayoutBuilder::GetDetailFont())
    ]
    .ValueContent()
    .MaxDesiredWidth(200.f)
    [
        SNew(SHorizontalBox)
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawPrimHitProxy, FAppStyle::GetBrush("Icons.Cube"), LOCTEXT("PrimHitProxy", "Prim Selectable")) ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawEdgeHitProxy, FAppStyle::GetBrush("Icons.Visible"), LOCTEXT("EdgeHitProxy", "Edge Selectable")) ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawPointHitProxy, FAppStyle::GetBrush("Icons.CircleFilled"), LOCTEXT("PointHitProxy", "Point Selectable")) ]
    ];

    // Size Section
    ChildBuilder.AddCustomRow(LOCTEXT("SizeRow", "Size"))
    .NameContent()
    [
        SNew(STextBlock)
        .Text(LOCTEXT("Sizes", "Sizes"))
        .Font(IDetailLayoutBuilder::GetDetailFont())
    ]
    .ValueContent()
    .MaxDesiredWidth(300.f)
    [
        SNew(SHorizontalBox)
        + SHorizontalBox::Slot().FillWidth(1.f).Padding(2, 0)
        [ MakeSliderRow(H_PointSize, LOCTEXT("PointSize", "Pt"), 1, 10) ]
        + SHorizontalBox::Slot().FillWidth(1.f).Padding(2, 0)
        [ MakeSliderRow(H_EdgeSize, LOCTEXT("EdgeSize", "Edge"), 1, 10) ]
    ];

    // Separator
    ChildBuilder.AddCustomRow(LOCTEXT("Sep1", "Separator"))
    [
        SNew(SSeparator).Orientation(Orient_Horizontal)
    ];

    // Normals Section
    ChildBuilder.AddCustomRow(LOCTEXT("NormalsRow", "Normals"))
    .NameContent()
    [
        SNew(STextBlock)
        .Text(LOCTEXT("Normals", "Normals"))
        .Font(IDetailLayoutBuilder::GetDetailFontBold())
    ]
    .ValueContent()
    .MaxDesiredWidth(200.f)
    [
        SNew(SHorizontalBox)
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawPointNormal, FAppStyle::GetBrush("Icons.ArrowUp"), LOCTEXT("PointNormal", "Point Normal")) ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawVertexNormal, FAppStyle::GetBrush("Icons.ArrowUp"), LOCTEXT("VertexNormal", "Vertex Normal")) ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawPrimNormal, FAppStyle::GetBrush("Icons.ArrowUp"), LOCTEXT("PrimNormal", "Prim Normal")) ]
    ];

    // Separator
    ChildBuilder.AddCustomRow(LOCTEXT("Sep2", "Separator"))
    [
        SNew(SSeparator).Orientation(Orient_Horizontal)
    ];

    // Numbers Section
    ChildBuilder.AddCustomRow(LOCTEXT("NumbersRow", "Numbers"))
    .NameContent()
    [
        SNew(STextBlock)
        .Text(LOCTEXT("Numbers", "Numbers"))
        .Font(IDetailLayoutBuilder::GetDetailFontBold())
    ]
    .ValueContent()
    .MaxDesiredWidth(200.f)
    [
        SNew(SHorizontalBox)
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawPtNum, FAppStyle::GetBrush("Icons.Info"), LOCTEXT("PtNum", "Point Numbers")) ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawVtxNum, FAppStyle::GetBrush("Icons.Info"), LOCTEXT("VtxNum", "Vertex Numbers")) ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
        [ MakeToggleButton(H_DrawPrimNum, FAppStyle::GetBrush("Icons.Info"), LOCTEXT("PrimNum", "Prim Numbers")) ]
    ];
}

TSharedRef<SWidget> FVexKit_DrawSettingsCustomization::MakeToggleButton(TSharedPtr<IPropertyHandle> Handle, const FSlateBrush* Icon, const FText& Tooltip)
{
    return SNew(SCheckBox)
        .Style(FAppStyle::Get(), "ToggleButtonCheckbox")
        .ToolTipText(Tooltip)
        .Padding(FMargin(4.f, 2.f))
        .IsChecked_Lambda([Handle]()
        {
            bool bValue = false;
            if (Handle.IsValid()) Handle->GetValue(bValue);
            return bValue ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
        })
        .OnCheckStateChanged_Lambda([Handle](ECheckBoxState NewState)
        {
            if (Handle.IsValid()) Handle->SetValue(NewState == ECheckBoxState::Checked);
        })
        [
            SNew(SImage).Image(Icon).DesiredSizeOverride(FVector2D(16.f, 16.f))
        ];
}

TSharedRef<SWidget> FVexKit_DrawSettingsCustomization::MakeSliderRow(TSharedPtr<IPropertyHandle> Handle, const FText& Label, int32 Min, int32 Max)
{
    return SNew(SHorizontalBox)
        + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 4, 0)
        [
            SNew(STextBlock).Text(Label).Font(IDetailLayoutBuilder::GetDetailFont())
        ]
        + SHorizontalBox::Slot().FillWidth(1.f).VAlign(VAlign_Center)
        [
            SNew(SSpinBox<int32>)
            .MinValue(Min)
            .MaxValue(Max)
            .MinSliderValue(Min)
            .MaxSliderValue(Max)
            .Value_Lambda([Handle]()
            {
                int32 Value = 1;
                if (Handle.IsValid())
                {
                    uint32 UValue = 1;
                    Handle->GetValue(UValue);
                    Value = static_cast<int32>(UValue);
                }
                return Value;
            })
            .OnValueChanged_Lambda([Handle](int32 NewValue)
            {
                if (Handle.IsValid()) Handle->SetValue(static_cast<uint32>(NewValue));
            })
        ];
}

#undef LOCTEXT_NAMESPACE

// ===================== FVexKit_DataNodeCustomization =====================
#define LOCTEXT_NAMESPACE "FVexKit_DataNodeCustomization"

TSharedRef<IPropertyTypeCustomization> FVexKit_DataNodeCustomization::MakeInstance()
{
    return MakeShareable(new FVexKit_DataNodeCustomization());
}

void FVexKit_DataNodeCustomization::CustomizeHeader(TSharedRef<IPropertyHandle> PropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
    // No header - we customize children only
}

void FVexKit_DataNodeCustomization::CustomizeChildren(TSharedRef<IPropertyHandle> PropertyHandle, IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& CustomizationUtils)
{
    LogHandle = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDataNode, Log));
    LogParameterChangedHandle = PropertyHandle->GetChildHandle(GET_MEMBER_NAME_CHECKED(FVexKitDataNode, LogParameterChanged));

    // Add Log with custom widget
    if (LogHandle.IsValid())
    {
        ChildBuilder.AddCustomRow(LOCTEXT("LogRow", "Log"))
        .NameContent()
        [
            SNew(STextBlock)
            .Text(LOCTEXT("Log", "Log"))
            .Font(IDetailLayoutBuilder::GetDetailFontBold())
        ]
        .ValueContent()
        .MaxDesiredWidth(400.f)
        [
            MakeLogWidget(LogHandle, LOCTEXT("Log", "Log"))
        ];
    }

    // Add LogParameterChanged with custom widget
    if (LogParameterChangedHandle.IsValid())
    {
        FString ParamLogValue;
        LogParameterChangedHandle->GetValue(ParamLogValue);
        if (!ParamLogValue.IsEmpty())
        {
            ChildBuilder.AddCustomRow(LOCTEXT("ParamLogRow", "Parameter Log"))
            .NameContent()
            [
                SNew(STextBlock)
                .Text(LOCTEXT("ParamLog", "Param Log"))
                .Font(IDetailLayoutBuilder::GetDetailFont())
            ]
            .ValueContent()
            .MaxDesiredWidth(400.f)
            [
                MakeLogWidget(LogParameterChangedHandle, LOCTEXT("ParamLog", "Parameter Log"))
            ];
        }
    }
}

TSharedRef<SWidget> FVexKit_DataNodeCustomization::MakeLogWidget(TSharedPtr<IPropertyHandle> Handle, const FText& Label)
{
    TWeakPtr<IPropertyHandle> WeakHandle = Handle;
    
    return SNew(SVerticalBox)
        + SVerticalBox::Slot()
        .AutoHeight()
        .MaxHeight(150.f)
        [
            SNew(SScrollBox)
            .Orientation(Orient_Vertical)
            + SScrollBox::Slot()
            [
                SNew(SMultiLineEditableTextBox)
                .IsReadOnly(true)
                .AutoWrapText(true)
                .Font(FCoreStyle::GetDefaultFontStyle("Mono", 8))
                .ForegroundColor(FSlateColor(FLinearColor(0.8f, 0.8f, 0.8f)))
                .BackgroundColor(FLinearColor(0.02f, 0.02f, 0.02f))
                .Text_Lambda([WeakHandle]()
                {
                    FString Value;
                    if (WeakHandle.IsValid())
                    {
                        WeakHandle.Pin()->GetValue(Value);
                    }
                    return FText::FromString(Value);
                })
            ]
        ]
        + SVerticalBox::Slot()
        .AutoHeight()
        .Padding(0, 2, 0, 0)
        [
            SNew(SHorizontalBox)
            + SHorizontalBox::Slot()
            .AutoWidth()
            [
                SNew(SButton)
                .Text(LOCTEXT("Copy", "Copy"))
                .ToolTipText(LOCTEXT("CopyTooltip", "Copy log to clipboard"))
                .OnClicked_Lambda([WeakHandle]()
                {
                    FString Value;
                    if (WeakHandle.IsValid())
                    {
                        WeakHandle.Pin()->GetValue(Value);
                        FPlatformApplicationMisc::ClipboardCopy(*Value);
                    }
                    return FReply::Handled();
                })
            ]
            + SHorizontalBox::Slot()
            .AutoWidth()
            .Padding(4, 0, 0, 0)
            [
                SNew(STextBlock)
                .Font(IDetailLayoutBuilder::GetDetailFont())
                .ColorAndOpacity(FSlateColor(FLinearColor(0.5f, 0.5f, 0.5f)))
                .Text_Lambda([WeakHandle]()
                {
                    FString Value;
                    if (WeakHandle.IsValid())
                    {
                        WeakHandle.Pin()->GetValue(Value);
                    }
                    int32 LineCount = 1;
                    for (const TCHAR& C : Value)
                    {
                        if (C == '\n') LineCount++;
                    }
                    return FText::Format(LOCTEXT("LineCount", "{0} lines, {1} chars"), LineCount, Value.Len());
                })
            ]
        ];
}

#undef LOCTEXT_NAMESPACE
