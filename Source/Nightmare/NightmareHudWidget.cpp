// Copyright Epic Games, Inc. All Rights Reserved.

#include "NightmareHudWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "NightmareHudLayout.h"

UNightmareHudWidget::UNightmareHudWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsFocusable = false;
}

namespace NightmareHudWidgetPrivate
{
	static USizeBox* MakeSizedBox(UWidgetTree* Tree, const FName& Name, float Width, float Height)
	{
		USizeBox* Box = Tree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), Name);
		Box->SetWidthOverride(Width);
		Box->SetHeightOverride(Height);
		return Box;
	}

	static UBorder* MakeColorBorder(UWidgetTree* Tree, const FName& Name, const FLinearColor& Color)
	{
		UBorder* Border = Tree->ConstructWidget<UBorder>(UBorder::StaticClass(), Name);
		Border->SetBrushColor(Color);
		Border->SetPadding(FMargin(0.0f));
		return Border;
	}

	static void AddRowChild(UHorizontalBox* Row, UWidget* Child, const FMargin& Padding, TEnumAsByte<EVerticalAlignment> VAlign)
	{
		if (UHorizontalBoxSlot* Slot = Row->AddChildToHorizontalBox(Child))
		{
			Slot->SetPadding(Padding);
			Slot->SetVerticalAlignment(VAlign);
		}
	}
}

TSharedRef<SWidget> UNightmareHudWidget::RebuildWidget()
{
	using namespace NightmareHudWidgetPrivate;

	if (!WidgetTree)
	{
		WidgetTree = NewObject<UWidgetTree>(this, TEXT("WidgetTree"));
	}

	StaminaBlockBorders.Reset();
	InventoryFillBorders.Reset();
	InventoryFrameBorders.Reset();
	StatusIconBorders.Reset();

	UCanvasPanel* RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	RootCanvas->SetVisibility(ESlateVisibility::HitTestInvisible);
	WidgetTree->RootWidget = RootCanvas;

	UBorder* ClusterBackdrop = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("ClusterBackdrop"));
	ClusterBackdrop->SetBrushColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.42f));
	ClusterBackdrop->SetPadding(FMargin(12.0f, 10.0f));
	ClusterBackdrop->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	if (UCanvasPanelSlot* ClusterSlot = RootCanvas->AddChildToCanvas(ClusterBackdrop))
	{
		ClusterSlot->SetAnchors(FAnchors(0.0f, 0.0f, 0.0f, 0.0f));
		ClusterSlot->SetAlignment(FVector2D(0.0f, 0.0f));
		ClusterSlot->SetPosition(FVector2D(28.0f, 24.0f));
		ClusterSlot->SetAutoSize(true);
	}

	UVerticalBox* Cluster = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("Cluster"));
	ClusterBackdrop->AddChild(Cluster);

	UHorizontalBox* StaminaRow = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("StaminaRow"));
	if (UVerticalBoxSlot* StaminaRowSlot = Cluster->AddChildToVerticalBox(StaminaRow))
	{
		StaminaRowSlot->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 8.0f));
	}

	const int32 TotalStaminaBlocks =
		NightmareHudDefaults::ActiveStaminaBlocks + NightmareHudDefaults::ReservedStaminaBlocks;
	for (int32 Index = 0; Index < TotalStaminaBlocks; ++Index)
	{
		const bool bReserved = Index >= NightmareHudDefaults::ActiveStaminaBlocks;
		const bool bHead = (Index == 0);
		const bool bTail = (Index == NightmareHudDefaults::ActiveStaminaBlocks - 1);
		float Width = 14.0f;
		float Height = 20.0f;
		if (bReserved)
		{
			Width = 10.0f;
			Height = 14.0f;
		}
		else if (bHead || bTail)
		{
			Width = 22.0f;
			Height = 26.0f;
		}

		USizeBox* Box = MakeSizedBox(
			WidgetTree,
			*FString::Printf(TEXT("StaminaBox_%d"), Index),
			Width,
			Height);
		UBorder* Block = MakeColorBorder(
			WidgetTree,
			*FString::Printf(TEXT("StaminaBlock_%d"), Index),
			UNightmareHudLayout::ReservedBlockColor());
		Box->AddChild(Block);
		StaminaBlockBorders.Add(Block);

		const float ExtraPad = (Index == NightmareHudDefaults::ActiveStaminaBlocks) ? 8.0f : 2.0f;
		AddRowChild(StaminaRow, Box, FMargin(ExtraPad, 0.0f, 0.0f, 0.0f), VAlign_Bottom);
	}

	UHorizontalBox* InventoryRow = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("InventoryRow"));
	if (UVerticalBoxSlot* InventoryRowSlot = Cluster->AddChildToVerticalBox(InventoryRow))
	{
		InventoryRowSlot->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 8.0f));
	}

	for (int32 Index = 0; Index < 3; ++Index)
	{
		USizeBox* Box = MakeSizedBox(
			WidgetTree,
			*FString::Printf(TEXT("InvBox_%d"), Index),
			36.0f,
			36.0f);

		UOverlay* Overlay = WidgetTree->ConstructWidget<UOverlay>(
			UOverlay::StaticClass(),
			*FString::Printf(TEXT("InvOverlay_%d"), Index));
		Box->AddChild(Overlay);

		UBorder* Frame = MakeColorBorder(
			WidgetTree,
			*FString::Printf(TEXT("InvFrame_%d"), Index),
			UNightmareHudLayout::InventoryFrameColor(false, Index == 0));
		if (UOverlaySlot* FrameSlot = Overlay->AddChildToOverlay(Frame))
		{
			FrameSlot->SetHorizontalAlignment(HAlign_Fill);
			FrameSlot->SetVerticalAlignment(VAlign_Fill);
		}

		UBorder* Fill = MakeColorBorder(
			WidgetTree,
			*FString::Printf(TEXT("InvFill_%d"), Index),
			UNightmareHudLayout::EmptyInventoryFillColor());
		if (UOverlaySlot* FillSlot = Overlay->AddChildToOverlay(Fill))
		{
			FillSlot->SetPadding(FMargin(3.0f));
			FillSlot->SetHorizontalAlignment(HAlign_Fill);
			FillSlot->SetVerticalAlignment(VAlign_Fill);
		}

		InventoryFrameBorders.Add(Frame);
		InventoryFillBorders.Add(Fill);
		AddRowChild(InventoryRow, Box, FMargin(0.0f, 0.0f, 8.0f, 0.0f), VAlign_Center);
	}

	UHorizontalBox* IconRow = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("IconRow"));
	if (UVerticalBoxSlot* IconRowSlot = Cluster->AddChildToVerticalBox(IconRow))
	{
		IconRowSlot->SetPadding(FMargin(0.0f, 0.0f, 0.0f, 4.0f));
	}

	for (int32 Index = 0; Index < NightmareHudDefaults::StatusIconCount; ++Index)
	{
		USizeBox* Box = MakeSizedBox(
			WidgetTree,
			*FString::Printf(TEXT("IconBox_%d"), Index),
			20.0f,
			20.0f);
		UBorder* Icon = MakeColorBorder(
			WidgetTree,
			*FString::Printf(TEXT("StatusIcon_%d"), Index),
			FLinearColor(0.2f, 0.2f, 0.2f, 0.4f));
		Box->AddChild(Icon);
		StatusIconBorders.Add(Icon);
		AddRowChild(IconRow, Box, FMargin(0.0f, 0.0f, 6.0f, 0.0f), VAlign_Center);
	}

	TestModePanel = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("TestModePanel"));
	TestModePanel->SetVisibility(ESlateVisibility::Collapsed);
	if (UVerticalBoxSlot* TestSlot = Cluster->AddChildToVerticalBox(TestModePanel))
	{
		TestSlot->SetPadding(FMargin(0.0f, 8.0f, 0.0f, 0.0f));
	}

	TestModeText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TestModeText"));
	TestModeText->SetText(FText::GetEmpty());
	TestModeText->SetColorAndOpacity(FSlateColor(FLinearColor(0.82f, 0.82f, 0.82f, 0.9f)));
	FSlateFontInfo TestFont = TestModeText->GetFont();
	TestFont.Size = 13;
	TestModeText->SetFont(TestFont);
	TestModePanel->AddChildToVerticalBox(TestModeText);

	return Super::RebuildWidget();
}

void UNightmareHudWidget::ApplySnapshot(const FNightmareHudSnapshot& Snapshot)
{
	for (int32 Index = 0; Index < StaminaBlockBorders.Num(); ++Index)
	{
		if (!StaminaBlockBorders[Index])
		{
			continue;
		}
		if (Snapshot.StaminaBlocks.IsValidIndex(Index))
		{
			StaminaBlockBorders[Index]->SetBrushColor(Snapshot.StaminaBlocks[Index].Color);
		}
		else
		{
			StaminaBlockBorders[Index]->SetBrushColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.0f));
		}
	}

	for (int32 Index = 0; Index < InventoryFillBorders.Num(); ++Index)
	{
		const bool bHasSlot = Snapshot.InventorySlots.IsValidIndex(Index);
		const FLinearColor Fill = bHasSlot
			? Snapshot.InventorySlots[Index].FillColor
			: UNightmareHudLayout::EmptyInventoryFillColor();
		const FLinearColor Frame = bHasSlot
			? Snapshot.InventorySlots[Index].FrameColor
			: UNightmareHudLayout::InventoryFrameColor(false, false);

		if (InventoryFillBorders[Index])
		{
			InventoryFillBorders[Index]->SetBrushColor(Fill);
		}
		if (InventoryFrameBorders.IsValidIndex(Index) && InventoryFrameBorders[Index])
		{
			InventoryFrameBorders[Index]->SetBrushColor(Frame);
		}
	}

	for (int32 Index = 0; Index < StatusIconBorders.Num(); ++Index)
	{
		if (!StatusIconBorders[Index])
		{
			continue;
		}
		if (Snapshot.StatusIcons.IsValidIndex(Index))
		{
			StatusIconBorders[Index]->SetBrushColor(Snapshot.StatusIcons[Index].Color);
		}
		else
		{
			StatusIconBorders[Index]->SetBrushColor(FLinearColor(0.2f, 0.2f, 0.2f, 0.25f));
		}
	}

	if (TestModePanel)
	{
		TestModePanel->SetVisibility(
			Snapshot.bTestMode ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	}

	if (TestModeText)
	{
		if (Snapshot.bTestMode && Snapshot.TestLines.Num() > 0)
		{
			TestModeText->SetText(FText::FromString(FString::Join(Snapshot.TestLines, TEXT("\n"))));
		}
		else
		{
			TestModeText->SetText(FText::GetEmpty());
		}
	}
}
