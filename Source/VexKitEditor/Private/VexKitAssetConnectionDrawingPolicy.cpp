#include "VexKitAssetConnectionDrawingPolicy.h"

FVexKitAssetConnectionDrawingPolicy::FVexKitAssetConnectionDrawingPolicy(int32 InBackLayerID, int32 InFrontLayerID, float InZoomFactor, const FSlateRect& InClippingRect, FSlateWindowElementList& InDrawElements, UEdGraph* InGraphObj)
	:FConnectionDrawingPolicy(InBackLayerID, InFrontLayerID, InZoomFactor, InClippingRect,InDrawElements) ,GraphObj(InGraphObj)
{
}

void FVexKitAssetConnectionDrawingPolicy::DrawPinGeometries(TMap<TSharedRef<SWidget>, FArrangedWidget>& InPinGeometries, FArrangedChildren& ArrangedNodes)
{
	for (TMap<TSharedRef<SWidget>, FArrangedWidget>::TIterator ConnectorIt(InPinGeometries); ConnectorIt; ++ConnectorIt)
	{
		TSharedRef<SWidget> SomePinWidget = ConnectorIt.Key();
		SGraphPin& PinWidget = static_cast<SGraphPin&>(SomePinWidget.Get());
		UEdGraphPin* ThePin = PinWidget.GetPinObj();

		if (ThePin->Direction == EGPD_Output)
		{
			for (int32 LinkIndex=0; LinkIndex < ThePin->LinkedTo.Num(); ++LinkIndex)
			{
				FArrangedWidget* LinkStartWidgetGeometry = nullptr;
				FArrangedWidget* LinkEndWidgetGeometry = nullptr;

				UEdGraphPin* TargetPin = ThePin->LinkedTo[LinkIndex];

				DetermineLinkGeometry(ArrangedNodes, SomePinWidget, ThePin, TargetPin, /*out*/ LinkStartWidgetGeometry, /*out*/ LinkEndWidgetGeometry);

				if (( LinkEndWidgetGeometry && LinkStartWidgetGeometry ) && !IsConnectionCulled( *LinkStartWidgetGeometry, *LinkEndWidgetGeometry ))
				{
					FConnectionParams Params;
					DetermineWiringStyle(ThePin, TargetPin, /*inout*/ Params);
					DrawSplineWithArrow(LinkStartWidgetGeometry->Geometry, LinkEndWidgetGeometry->Geometry, Params);
				}
			}
		}
	}
}

FVector2D CenterOf(const FGeometry& SomeGeometry)
{
	const FVector2D GeometryDrawSize = SomeGeometry.GetDrawSize();
	return SomeGeometry.GetAccumulatedRenderTransform().GetTranslation() + (GeometryDrawSize * 0.5f);
}

void FVexKitAssetConnectionDrawingPolicy::DrawSplineWithArrow(const FGeometry& StartGeom, const FGeometry& EndGeom, const FConnectionParams& Params)
{
	const FVector2D StartPoint = CenterOf(StartGeom);
	const FVector2D EndPoint = CenterOf(EndGeom);
	
	FVexKitAssetConnectionDrawingPolicy::DrawSplineWithArrow(StartPoint, EndPoint, Params);
}

void FVexKitAssetConnectionDrawingPolicy::DrawSplineWithArrow(const FVector2D& StartPoint, const FVector2D& EndPoint, const FConnectionParams& Params)
{
	DrawConnection(
		WireLayerID,
		StartPoint,
		EndPoint,
		Params);
}

void FVexKitAssetConnectionDrawingPolicy::DrawConnection(int32 LayerId, const FVector2D& Start, const FVector2D& End, const FConnectionParams& Params)
{
	/*Calculate polyline vertices position*/
	float MaxRadius = 60.0f*ZoomFactor;
	FVector2D Diff = End - Start;
	FVector2D AbsDiff(FMath::Abs(Diff.X),FMath::Abs(Diff.Y));
	float Xadd = AbsDiff.X/4.0f;
	float Yadd = AbsDiff.Y/2.0f;
	
	float radius = FMath::Min(MaxRadius,FMath::Max(FMath::Min(Xadd,30.f*ZoomFactor),Yadd));
	
	bool bMirrorStartCircle = Diff.Y<0 && radius>AbsDiff.X/2;
	bool bMirrorEnd = Diff.X<0;
	
	FVector2D TempEnd = bMirrorEnd?FVector2D(End.X-Diff.X*2,End.Y):End;
	TArray<FVector2D> LineVertexArray;
	
	FVector2D CircleOffset(radius,0.0f); 
	FVector2D EndCircle = TempEnd-CircleOffset;
	FVector2D StartCircle = Start+(bMirrorStartCircle?-1:1) *CircleOffset;

	FVector2D CircleDiff = (EndCircle - StartCircle);
	float CircleDiffLen = FVector2D::Distance(EndCircle,StartCircle);
	
	FVector2D CircleDiffN = CircleDiff.GetSafeNormal(0.01f);
	float Angel = FMath::Acos(-CircleDiffN.X);
	if(Diff.Y<0)
	{
		Angel = 2*PI - Angel;
	}
	Angel -= bMirrorStartCircle?PI/2.0f:FMath::Acos(radius*2/CircleDiffLen);
	float StartAngel = bMirrorStartCircle? 2*PI - Angel : Angel;
	float EndAngel = Angel;
	
	LineVertexArray.Add(Start);
	int StartRadSegments = int(FMath::RadiansToDegrees(StartAngel)/4.0f)+1;
	float StartRadStep = StartAngel/StartRadSegments;
	float curRad = 0.0f;		
	for(int i=1;i<StartRadSegments;i++)
	{
		curRad += StartRadStep;
		FVector2D CurVertex = FVector2D(bMirrorStartCircle?FMath::Cos(curRad):-FMath::Cos(curRad),FMath::Sin(curRad))*radius+StartCircle;
		if(bMirrorEnd)
		{			
			CurVertex.X = 2*Start.X - CurVertex.X;
		}
		LineVertexArray.Add(CurVertex);
	}
	
	int EndRadSegments = int(FMath::RadiansToDegrees(EndAngel)/4.0f)+1;
	float EndRadStep = EndAngel/EndRadSegments;	
	curRad = EndAngel;
	for(int i=1;i<EndRadSegments;i++)
	{
		FVector2D CurVertex = FVector2D(FMath::Cos(curRad),-FMath::Sin(curRad))*radius+EndCircle;
		curRad -= EndRadStep;
		if(bMirrorEnd)
		{
			CurVertex.X = 2*Start.X - CurVertex.X;
		}
		LineVertexArray.Add(CurVertex);
	}
	LineVertexArray.Add(End);

	/*Init vertex color along polyline*/
	TArray<FLinearColor> LineVertexColorArray;
	LineVertexColorArray.Init(FLinearColor::White,LineVertexArray.Num());
	// FLinearColor ConnectionTint = FPMSEditorStyle::Get().GetColor("PMSEditor.ConnectionColor.Normal");
	FLinearColor ConnectionTint = FLinearColor::White;
	
	/*Detect whether cursor overlaps with connection polyline*/
	FVector2D StartCircleEnd = LineVertexArray[StartRadSegments-1];
	FVector2D EndCircleStart = LineVertexArray[StartRadSegments];
	if (Settings->bTreatSplinesLikePins)
	{
		// Distance to consider as an overlap
		const float QueryDistanceTriggerThresholdSquared = FMath::Square(Settings->SplineHoverTolerance + Params.WireThickness * 0.5f);

		// Distance to pass the bounding box cull test. This is used for the bCloseToSpline output that can be used as a
		// dead zone to avoid mistakes caused by missing a double-click on a connection.
		const float QueryDistanceForCloseSquared = FMath::Square(FMath::Sqrt(QueryDistanceTriggerThresholdSquared) + Settings->SplineCloseTolerance);

		bool bCloseToSpline = false;
		{
			FBox2D Bounds(ForceInit);
			auto LambdaMirrorX = [&bMirrorEnd](float X ,FVector2D InVector){return bMirrorEnd?FVector2D(X*2-InVector.X,InVector.Y):InVector;};
			Bounds += LambdaMirrorX(Start.X,EndCircle + CircleDiff.GetSignVector()*radius);
			Bounds += LambdaMirrorX(Start.X,StartCircle - CircleDiff.GetSignVector()*radius);

			bCloseToSpline = Bounds.ComputeSquaredDistanceToPoint(LocalMousePosition) < QueryDistanceForCloseSquared;
		}

		if (bCloseToSpline)
		{
			// Find the closest approach to the spline
			float ClosestDistanceSquared = FLT_MAX;	
			float MidConnectionLength = FVector2D::Distance(StartCircleEnd,EndCircleStart);
			float ConnectionPolyLineLength = radius*(StartAngel + EndAngel) + MidConnectionLength;
			
			FVector2D TempMousePos = bMirrorEnd?FVector2D(2*Start.X - LocalMousePosition.X,LocalMousePosition.Y):LocalMousePosition;

			// UE_LOG(LogTemp,Log,TEXT("Graph Name %s"),*(GraphObj->GetClass()->GetFName().ToString()));
			
			bool bClose = false;
			bool bHovered = false;
			FVector2D MouseDiff(ForceInit),MouseDiffN(ForceInit);
			float MouseDiffLen,MouseAngel;
			float SquaredDistToPin1 = FLT_MAX;
			float SquaredDistToPin2 = FLT_MAX;

			/*check if hover on MidConnection*/
			if(!bHovered && !bClose)
			{
				float ProjectLength = FVector2D::DotProduct(LocalMousePosition-StartCircleEnd,EndCircleStart-StartCircleEnd)/MidConnectionLength;
				if(ProjectLength>0 && ProjectLength<MidConnectionLength)
				{
					float MouseLineDistSquared = FVector2D::DistSquared(LocalMousePosition,StartCircleEnd) - FMath::Square(ProjectLength);
					if(MouseLineDistSquared<QueryDistanceTriggerThresholdSquared)
					{
						bHovered = true;
						ClosestDistanceSquared = MouseLineDistSquared;
						SquaredDistToPin1 = (Params.AssociatedPin1 != nullptr) ? ProjectLength + StartAngel*radius : FLT_MAX;
						SquaredDistToPin2 = (Params.AssociatedPin2 != nullptr) ? ConnectionPolyLineLength - ProjectLength - StartAngel*radius : FLT_MAX;
						// bClose = true;
					}
					else if(MouseLineDistSquared<QueryDistanceForCloseSquared)
					{
						bClose = true;
					}
				}
			}
			/*check if hover on StartCircle*/
			if(!bHovered && !bClose){
				MouseDiff = (TempMousePos - StartCircle);
                MouseDiffLen = FVector2D::Distance(TempMousePos,StartCircle);	
                MouseDiffN = CircleDiff.GetSafeNormal(0.01f);
                MouseAngel = FMath::Acos(bMirrorStartCircle?MouseDiffN.X:-MouseDiffN.X);
                if(MouseDiff.Y<0)
                {
                	MouseAngel = 2*PI - MouseAngel;
                }
                if(MouseAngel<StartAngel)
                {
                	if(FMath::Square(MouseDiffLen-radius)<QueryDistanceTriggerThresholdSquared)
                	{
                		bHovered = true;
                		ClosestDistanceSquared = FMath::Square(MouseDiffLen-radius);
                		SquaredDistToPin1 = (Params.AssociatedPin1 != nullptr) ? MouseAngel*radius : FLT_MAX;
                		SquaredDistToPin2 = (Params.AssociatedPin2 != nullptr) ? ConnectionPolyLineLength - MouseAngel*radius : FLT_MAX;
                		// bClose = true;
                	}
                	else if(FMath::Square(MouseDiffLen-radius)<QueryDistanceForCloseSquared)
                	{
                		bClose = true;
                	}
                }
			}
			/*check if hover on EndCircle*/
			if(!bHovered && !bClose){
				MouseDiff = (TempMousePos - EndCircle);
				MouseDiffLen = FVector2D::Distance(TempMousePos,EndCircle);	
				MouseDiffN = CircleDiff.GetSafeNormal(0.01f);
				MouseAngel = FMath::Acos(MouseDiffN.X);
				if(MouseDiff.Y>0)
				{
					MouseAngel = 2*PI - MouseAngel;
				}
				if(MouseAngel<EndAngel)
				{
					if(FMath::Abs(MouseDiffLen-radius)<QueryDistanceTriggerThresholdSquared)
					{
						bHovered = true;
                		ClosestDistanceSquared = FMath::Square(MouseDiffLen-radius);
						SquaredDistToPin1 = (Params.AssociatedPin1 != nullptr) ? ConnectionPolyLineLength - MouseAngel*radius : FLT_MAX;
						SquaredDistToPin2 = (Params.AssociatedPin2 != nullptr) ? MouseAngel*radius : FLT_MAX;

						// bClose = true;
					}
					else if(FMath::Square(MouseDiffLen-radius)<QueryDistanceForCloseSquared)
					{
						bClose = true;
					}
				}
			}
			/*Set OverlapResult*/
			if (bHovered)
			{
				if (ClosestDistanceSquared < SplineOverlapResult.GetDistanceSquared())
				{
					SplineOverlapResult = FGraphSplineOverlapResult(Params.AssociatedPin1, Params.AssociatedPin2, ClosestDistanceSquared, SquaredDistToPin1, SquaredDistToPin2, true);
					// ConnectionTint = FPMSEditorStyle::Get().GetColor("PMSEditor.ConnectionColor.Hover");
					ConnectionTint = FLinearColor::White;
				}
			}
			else if (bClose)
			{
				SplineOverlapResult.SetCloseToSpline(true);
			}
		}
	}
	/*Make connection*/
	FSlateDrawElement::MakeLines(
		DrawElementsList,
		LayerId,
		FPaintGeometry(),
		LineVertexArray,
		LineVertexColorArray,
		ESlateDrawEffect::None,
		ConnectionTint,
		true,
		//Params.WireThickness
		1.0f
		);
	/*Make Arrow if can and needed*/
	if (ArrowImage != nullptr && Diff.Y<0 )
	{
		FVector2D ArrowPoint = (StartCircleEnd + EndCircleStart)/2 - ArrowRadius;
		FSlateDrawElement::MakeRotatedBox(
			DrawElementsList,
			LayerId,
			FPaintGeometry(ArrowPoint, ArrowImage->ImageSize * ZoomFactor, ZoomFactor),
			ArrowImage,
			ESlateDrawEffect::None,
			(bMirrorEnd==bMirrorStartCircle)?PI/2 - StartAngel:PI/2 + StartAngel,
			TOptional<FVector2D>(),
			FSlateDrawElement::RelativeToElement,
			ConnectionTint
			);
	}
}

void FVexKitAssetConnectionDrawingPolicy::DrawPreviewConnector(const FGeometry& PinGeometry, const FVector2D& StartPoint, const FVector2D& EndPoint, UEdGraphPin* Pin)
{
	FConnectionParams Params;
	DetermineWiringStyle(Pin, nullptr, /*inout*/ Params);
	if(Pin->Direction ==EEdGraphPinDirection::EGPD_Output )
	{
		const FVector2D NewStartPoint = FGeometryHelper::CenterOf(PinGeometry);
		DrawSplineWithArrow(NewStartPoint, EndPoint, Params);
	}
	if(Pin->Direction ==EEdGraphPinDirection::EGPD_Input)
	{
		const FVector2D NewEndPoint = FGeometryHelper::CenterOf(PinGeometry);
		DrawSplineWithArrow(StartPoint, NewEndPoint, Params);
	}
}

void FVexKitAssetConnectionDrawingPolicy::DetermineWiringStyle(UEdGraphPin* OutputPin, UEdGraphPin* InputPin, FConnectionParams& Params)
{
	Params.AssociatedPin1 = OutputPin;
	Params.AssociatedPin2 = InputPin;

	const bool bDeemphasizeUnhoveredPins = HoveredPins.Num() > 0;
	if (bDeemphasizeUnhoveredPins)
	{
		ApplyHoverDeemphasis(OutputPin, InputPin, /*inout*/ Params.WireThickness, /*inout*/ Params.WireColor);
	}
}

TArray<FVector2D> FVexKitAssetConnectionDrawingPolicy::MakeInputToCursorLines(const FVector2D& Start, const FVector2D& End)
{
	TArray<FVector2D> Default;
	return Default;
}

TArray<FVector2D> FVexKitAssetConnectionDrawingPolicy::MakeOutputConnection(const FVector2D& Start, const FVector2D& End)
{
	TArray<FVector2D> Default;
	return Default;
}
