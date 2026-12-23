// linefns_tests.cpp
//
// lineq-windows
// Copyright (c) 2026 by David R. Van Wagner
// MIT License

#include <CppUnitTest.h>

#include "linefns.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace LineEquationsTests
{
	static void AssertFrac(short expectedNumerator, short expectedDenominator, const struct frac& actual)
	{
		Assert::AreEqual(expectedNumerator, actual.n);
		Assert::AreEqual(expectedDenominator, actual.d);
	}

	static void AssertPoint(short expectedXNumerator, short expectedXDenominator,
		short expectedYNumerator, short expectedYDenominator, const struct point& actual)
	{
		AssertFrac(expectedXNumerator, expectedXDenominator, actual.x);
		AssertFrac(expectedYNumerator, expectedYDenominator, actual.y);
	}

	static void AssertLineHasPointAndSlope(const struct line& actual)
	{
		Assert::AreNotEqual((short)0, actual.point.x.d);
		Assert::AreNotEqual((short)0, actual.point.y.d);
		Assert::AreNotEqual((short)0, actual.slope.d);
	}

	TEST_CLASS(LineFunctionTests)
	{
	public:
		TEST_METHOD(ParseLinePopulatesPointAndSlopeForEveryLineForm)
		{
			struct line standardForm = parse_line("2x + 3y = 7");
			struct line slopeInterceptForm = parse_line("y = 2x + 7");
			struct line pointSlopeForm = parse_line("y - 2 = 3(x - 1)");
			struct line pointAndSlope = parse_line("(1, 2), 3");
			struct line twoPoints = parse_line("(1, 2), (4, 8)");
			struct line pointOnly = parse_line("(1, 2)");

			Assert::AreEqual((int)LINE_TYPE_STANDARD_FORM, (int)standardForm.type);
			AssertLineHasPointAndSlope(standardForm);
			Assert::AreEqual((int)LINE_TYPE_SLOPE_INTERCEPT_FORM, (int)slopeInterceptForm.type);
			AssertLineHasPointAndSlope(slopeInterceptForm);
			Assert::AreEqual((int)LINE_TYPE_POINT_SLOPE_FORM, (int)pointSlopeForm.type);
			AssertLineHasPointAndSlope(pointSlopeForm);
			Assert::AreEqual((int)LINE_TYPE_POINT_AND_SLOPE, (int)pointAndSlope.type);
			AssertLineHasPointAndSlope(pointAndSlope);
			Assert::AreEqual((int)LINE_TYPE_TWO_POINTS, (int)twoPoints.type);
			AssertLineHasPointAndSlope(twoPoints);

			Assert::AreEqual((int)LINE_TYPE_POINT, (int)pointOnly.type);
			Assert::AreNotEqual((short)0, pointOnly.point.x.d);
			Assert::AreNotEqual((short)0, pointOnly.point.y.d);
			Assert::AreEqual((short)0, pointOnly.slope.d);
		}

		TEST_METHOD(ParseLineRejectsMissingInput)
		{
			struct line nullResult = parse_line(NULL);
			struct line emptyResult = parse_line("");

			Assert::AreEqual((int)LINE_TYPE_NONE, (int)nullResult.type);
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)emptyResult.type);
		}

		TEST_METHOD(ParseLineRejectsMalformedInput)
		{
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("not a line").type);
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("2x + y").type);
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("2x + 3y = 4 trailing").type);
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("y = 2x / 3").type);
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("(1, 2) (3, 4) trailing").type);
		}

		TEST_METHOD(ParseLineStandardForm)
		{
			struct line result = parse_line(" 2x + 3y = 7 ");

			Assert::AreEqual((int)LINE_TYPE_STANDARD_FORM, (int)result.type);
			AssertFrac(2, 1, result.a);
			AssertFrac(3, 1, result.b);
			AssertFrac(7, 1, result.c);
		}

		TEST_METHOD(ParseLineRejectsDegenerateStandardForm)
		{
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("0x + 0y = 0").type);
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("0x + 0y = 5").type);
		}

		TEST_METHOD(ParseLineStandardFormVerticalLineHasXInterceptPoint)
		{
			struct line result = parse_line("2x + 0y = 6");

			Assert::AreEqual((int)LINE_TYPE_STANDARD_FORM, (int)result.type);
			AssertFrac(2, 1, result.a);
			AssertFrac(0, 1, result.b);
			AssertFrac(6, 1, result.c);
			AssertPoint(3, 1, 0, 1, result.point);
			Assert::AreEqual((short)0, result.slope.d);
			Assert::AreEqual((short)0, result.y_intercept.d);
		}

		TEST_METHOD(ParseLineStandardFormWithNegativeAndFractionalValues)
		{
			struct line result = parse_line("(-2/3)x + (1/2)y = 5");

			Assert::AreEqual((int)LINE_TYPE_STANDARD_FORM, (int)result.type);
			AssertFrac(-2, 3, result.a);
			AssertFrac(1, 2, result.b);
			AssertFrac(5, 1, result.c);
		}

		TEST_METHOD(ParseLineStandardFormWithImpliedCoefficients)
		{
			struct line positiveBoth = parse_line("x + y = 2");
			struct line negativeB = parse_line("x-y=1");
			struct line negativeA = parse_line("-x + y = 2");
			struct line negativeBoth = parse_line("-x-y=2");

			Assert::AreEqual((int)LINE_TYPE_STANDARD_FORM, (int)positiveBoth.type);
			AssertFrac(1, 1, positiveBoth.a);
			AssertFrac(1, 1, positiveBoth.b);
			AssertFrac(-1, 1, positiveBoth.slope);
			AssertFrac(2, 1, positiveBoth.y_intercept);

			Assert::AreEqual((int)LINE_TYPE_STANDARD_FORM, (int)negativeB.type);
			AssertFrac(1, 1, negativeB.a);
			AssertFrac(-1, 1, negativeB.b);
			AssertFrac(1, 1, negativeB.slope);
			AssertFrac(-1, 1, negativeB.y_intercept);

			Assert::AreEqual((int)LINE_TYPE_STANDARD_FORM, (int)negativeA.type);
			AssertFrac(-1, 1, negativeA.a);
			AssertFrac(1, 1, negativeA.b);
			AssertFrac(1, 1, negativeA.slope);
			AssertFrac(2, 1, negativeA.y_intercept);

			Assert::AreEqual((int)LINE_TYPE_STANDARD_FORM, (int)negativeBoth.type);
			AssertFrac(-1, 1, negativeBoth.a);
			AssertFrac(-1, 1, negativeBoth.b);
			AssertFrac(-1, 1, negativeBoth.slope);
			AssertFrac(-2, 1, negativeBoth.y_intercept);
		}

		TEST_METHOD(ParseLineStandardFormWithFractionMultiplierParentheses)
		{
			struct line result = parse_line("(1/2)x + (-3/4)y = 5/6");

			Assert::AreEqual((int)LINE_TYPE_STANDARD_FORM, (int)result.type);
			AssertFrac(1, 2, result.a);
			AssertFrac(-3, 4, result.b);
			AssertFrac(5, 6, result.c);
		}

		TEST_METHOD(ParseLineRejectsStandardFormWithZeroDenominator)
		{
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("(2/0)x + 3y = 7").type);
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("2x + (3/0)y = 7").type);
		}

		TEST_METHOD(ParseLineSlopeInterceptForm)
		{
			struct line result = parse_line(" y = (3/2)x - 4/5 ");

			Assert::AreEqual((int)LINE_TYPE_SLOPE_INTERCEPT_FORM, (int)result.type);
			AssertFrac(3, 2, result.slope);
			AssertFrac(-4, 5, result.y_intercept);
		}

		TEST_METHOD(ParseLineSlopeInterceptFormWithPositiveIntercept)
		{
			struct line result = parse_line("y=2x+7");

			Assert::AreEqual((int)LINE_TYPE_SLOPE_INTERCEPT_FORM, (int)result.type);
			AssertFrac(2, 1, result.slope);
			AssertFrac(7, 1, result.y_intercept);
		}

		TEST_METHOD(ParseLineSlopeInterceptFormWithFractionMultiplierParentheses)
		{
			struct line result = parse_line("y = (-3/4)x + 5/6");

			Assert::AreEqual((int)LINE_TYPE_SLOPE_INTERCEPT_FORM, (int)result.type);
			AssertFrac(-3, 4, result.slope);
			AssertFrac(5, 6, result.y_intercept);
		}

		TEST_METHOD(ParseLinePointSlopeForm)
		{
			struct line result = parse_line("y - 2/3 = (-3/4)(x + 5/2)");

			Assert::AreEqual((int)LINE_TYPE_POINT_SLOPE_FORM, (int)result.type);
			AssertPoint(-5, 2, 2, 3, result.point);
			AssertFrac(-3, 4, result.slope);
			AssertFrac(-29, 24, result.y_intercept);
		}

		TEST_METHOD(ParseLinePointSlopeFormWithOptionalYParen)
		{
			struct line result = parse_line("(y - 2/3) = (-3/4)(x + 5/2)");

			Assert::AreEqual((int)LINE_TYPE_POINT_SLOPE_FORM, (int)result.type);
			AssertPoint(-5, 2, 2, 3, result.point);
			AssertFrac(-3, 4, result.slope);
			AssertFrac(-29, 24, result.y_intercept);
		}

		TEST_METHOD(ParseLinePointSlopeFormWithMinusPoint)
		{
			struct line result = parse_line(" (y + 4) = 2(x - 3) ");

			Assert::AreEqual((int)LINE_TYPE_POINT_SLOPE_FORM, (int)result.type);
			AssertPoint(3, 1, -4, 1, result.point);
			AssertFrac(2, 1, result.slope);
			AssertFrac(-10, 1, result.y_intercept);
		}

		TEST_METHOD(ParseLinePointAndSlope)
		{
			struct line commaResult = parse_line("(1/2, -3), 2/5");
			struct line whitespaceResult = parse_line(" (1/2, -3) 2/5 ");

			Assert::AreEqual((int)LINE_TYPE_POINT_AND_SLOPE, (int)commaResult.type);
			AssertPoint(1, 2, -3, 1, commaResult.point);
			AssertFrac(2, 5, commaResult.slope);
			AssertFrac(-16, 5, commaResult.y_intercept);

			Assert::AreEqual((int)LINE_TYPE_POINT_AND_SLOPE, (int)whitespaceResult.type);
			AssertPoint(1, 2, -3, 1, whitespaceResult.point);
			AssertFrac(2, 5, whitespaceResult.slope);
			AssertFrac(-16, 5, whitespaceResult.y_intercept);
		}

		TEST_METHOD(ParseLineTwoPoints)
		{
			struct line commaResult = parse_line("(1, 2), (4, 6)");
			struct line whitespaceResult = parse_line(" (1/2, -3) (-1/4, 5/2) ");

			Assert::AreEqual((int)LINE_TYPE_TWO_POINTS, (int)commaResult.type);
			AssertPoint(1, 1, 2, 1, commaResult.point);
			AssertPoint(4, 1, 6, 1, commaResult.point2);
			AssertFrac(4, 3, commaResult.slope);
			AssertFrac(2, 3, commaResult.y_intercept);

			Assert::AreEqual((int)LINE_TYPE_TWO_POINTS, (int)whitespaceResult.type);
			AssertPoint(1, 2, -3, 1, whitespaceResult.point);
			AssertPoint(-1, 4, 5, 2, whitespaceResult.point2);
			AssertFrac(-22, 3, whitespaceResult.slope);
			AssertFrac(2, 3, whitespaceResult.y_intercept);
		}

		TEST_METHOD(ParseLineTwoIdenticalPointsNormalizesToPoint)
		{
			struct line result = parse_line("(2, 2) (2, 2)");

			Assert::AreEqual((int)LINE_TYPE_POINT, (int)result.type);
			AssertPoint(2, 1, 2, 1, result.point);
			Assert::AreEqual((short)0, result.slope.d);
			Assert::AreEqual((short)0, result.y_intercept.d);
			Assert::AreEqual((short)0, result.point2.x.d);
			Assert::AreEqual((short)0, result.point2.y.d);
		}

		TEST_METHOD(ParseLineTwoPointsVerticalLineHasUndefinedSlope)
		{
			struct line result = parse_line("(2, 2) (2, 5)");

			Assert::AreEqual((int)LINE_TYPE_TWO_POINTS, (int)result.type);
			AssertPoint(2, 1, 2, 1, result.point);
			AssertPoint(2, 1, 5, 1, result.point2);
			Assert::AreEqual((short)0, result.slope.d);
			Assert::AreEqual((short)0, result.y_intercept.d);
		}

		TEST_METHOD(ParseLineTwoPointsNormalizesNegativeSlopeDenominator)
		{
			struct line result = parse_line("(2, 2) (-1, 4)");

			Assert::AreEqual((int)LINE_TYPE_TWO_POINTS, (int)result.type);
			AssertFrac(-2, 3, result.slope);
			AssertFrac(10, 3, result.y_intercept);
		}

		TEST_METHOD(ParseLineAcceptsReferencePoint)
		{
			struct line integerPoint = parse_line("(2, 3)");
			struct line fractionalPoint = parse_line(" (-3/4, 5/2) ");

			Assert::AreEqual((int)LINE_TYPE_POINT, (int)integerPoint.type);
			AssertPoint(2, 1, 3, 1, integerPoint.point);
			Assert::AreEqual((short)0, integerPoint.slope.d);
			Assert::AreEqual((short)0, integerPoint.y_intercept.d);

			Assert::AreEqual((int)LINE_TYPE_POINT, (int)fractionalPoint.type);
			AssertPoint(-3, 4, 5, 2, fractionalPoint.point);
			Assert::AreEqual((short)0, fractionalPoint.slope.d);
			Assert::AreEqual((short)0, fractionalPoint.y_intercept.d);
		}

		TEST_METHOD(ParseLineRejectsInvalidPoints)
		{
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("(1,)").type);
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("(1 2)").type);
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("(1, 2/0)").type);
			Assert::AreEqual((int)LINE_TYPE_NONE, (int)parse_line("(1, 2").type);
		}
	};
}
