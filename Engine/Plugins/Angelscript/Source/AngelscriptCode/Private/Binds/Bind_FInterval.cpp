#include "AngelscriptBinds.h"
#include "Math/Interval.h"
// Jimmy: RandRange overloads that take an interval
#include "AngelscriptSettings.h"
#include "Math/RandomStream.h"
// End Jimmy

AS_FORCE_LINK const FAngelscriptBinds::FBind Bind_FInterval(FAngelscriptBinds::EOrder::Normal, []
{
	auto FFloatInterval_ = FAngelscriptBinds::ExistingClass("FFloatInterval");

	FFloatInterval_.Constructor("void f(float32 InMin, float32 InMax)",
	[](FFloatInterval* Address, float InMin, float InMax)
	{
		new(Address) FFloatInterval(InMin, InMax);
	});
	FAngelscriptBinds::SetPreviousBindNoDiscard(true);
	SCRIPT_TRIVIAL_NATIVE_CONSTRUCTOR(FFloatInterval_, "FFloatInterval");

	FFloatInterval_.Method("bool Contains(float32 Element) const", [](const FFloatInterval& Interval, float Element) -> bool
	{
		return Interval.Contains(Element);
	});

	FFloatInterval_.Method("float32 Interpolate(float32 Alpha) const", [](const FFloatInterval& Interval, float Alpha) -> float
	{
		return Interval.Interpolate(Alpha);
	});

	auto FInt32Interval_ = FAngelscriptBinds::ExistingClass("FInt32Interval");

	FInt32Interval_.Constructor("void f(int32 InMin, int32 InMax)",
	[](FInt32Interval* Address, int32 InMin, int32 InMax)
	{
		new(Address) FInt32Interval(InMin, InMax);
	});
	FAngelscriptBinds::SetPreviousBindNoDiscard(true);
	SCRIPT_TRIVIAL_NATIVE_CONSTRUCTOR(FInt32Interval_, "FInt32Interval");

	// Jimmy: RandRange overloads that take an interval
	auto FRandomStream_ = FAngelscriptBinds::ExistingClass("FRandomStream");

	FRandomStream_.Method("float32 RandRange(const FFloatInterval& Range) const", [](const FRandomStream& Stream, const FFloatInterval& Range) -> float
	{
		return float(Stream.FRandRange(Range.Min, Range.Max));
	});
	FAngelscriptBinds::SetPreviousBindNoDiscard(true);

	FRandomStream_.Method("int32 RandRange(const FInt32Interval& Range) const", [](const FRandomStream& Stream, const FInt32Interval& Range) -> int32
	{
		return Stream.RandRange(Range.Min, Range.Max);
	});
	FAngelscriptBinds::SetPreviousBindNoDiscard(true);

	FAngelscriptBinds::FNamespace ns(
		(UAngelscriptSettings::Get().MathNamespace == EAngelscriptMathNamespace::Math)
		? "Math": "FMath"
	);

	FAngelscriptBinds::BindGlobalFunction("float32 RandRange(const FFloatInterval& Range) no_discard", [](const FFloatInterval& Range) -> float
	{
		return FMath::RandRange(Range.Min, Range.Max);
	});

	FAngelscriptBinds::BindGlobalFunction("int32 RandRange(const FInt32Interval& Range) no_discard", [](const FInt32Interval& Range) -> int32
	{
		return FMath::RandRange(Range.Min, Range.Max);
	});
	// End Jimmy
});
