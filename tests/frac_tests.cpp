// frac_tests.cpp
//
// lineq-windows
// Copyright (c) 2026 by David R. Van Wagner
// MIT License

#include <CppUnitTest.h>

#include <cstring>
#include <limits.h>
#include <string>

#include "frac.h"
#include "gcf.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace LineEquationsTests
{
	TEST_CLASS(FractionTests)
	{
	public:
		TEST_METHOD(CommonDenominatorUsesLeastCommonMultiple)
		{
			struct frac a = {1, 6};
			struct frac b = {1, 4};

			frac_common_denominator(&a, &b);

			Assert::AreEqual((short)2, a.n);
			Assert::AreEqual((short)12, a.d);
			Assert::AreEqual((short)3, b.n);
			Assert::AreEqual((short)12, b.d);
		}

		TEST_METHOD(AdditionUsesCommonDenominator)
		{
			struct frac result = frac_add(frac{1, 6}, frac{1, 4});

			Assert::AreEqual((short)5, result.n);
			Assert::AreEqual((short)12, result.d);
		}

		TEST_METHOD(SubtractionUsesCommonDenominator)
		{
			struct frac result = frac_subtract(frac{1, 6}, frac{1, 4});

			Assert::AreEqual((short)-1, result.n);
			Assert::AreEqual((short)12, result.d);
		}

		TEST_METHOD(MultiplicationCancelsFactorsBeforeProducts)
		{
			struct frac result = frac_multiply(frac{30000, 30001}, frac{30001, 30000});

			Assert::AreEqual((short)1, result.n);
			Assert::AreEqual((short)1, result.d);
		}

		TEST_METHOD(DivisionReturnsExpectedReducedFraction)
		{
			struct frac result = frac_divide(frac{2, 3}, frac{4, 5});

			Assert::AreEqual((short)5, result.n);
			Assert::AreEqual((short)6, result.d);
		}

		TEST_METHOD(ReduceKeepsNegativeSignInNumerator)
		{
			struct frac negative = frac_reduce(frac{2, -3});
			struct frac doubleNegative = frac_reduce(frac{-2, -3});

			Assert::AreEqual((short)-2, negative.n);
			Assert::AreEqual((short)3, negative.d);
			Assert::AreEqual((short)2, doubleNegative.n);
			Assert::AreEqual((short)3, doubleNegative.d);
		}

		TEST_METHOD(CompareOrdersFractions)
		{
			Assert::AreEqual((short)1, frac_compare(frac{1, 3}, frac{1, 4}));
			Assert::AreEqual((short)-1, frac_compare(frac{1, 4}, frac{1, 3}));
		}

		TEST_METHOD(CompareRecognizesEquivalentFractions)
		{
			Assert::AreEqual((short)0, frac_compare(frac{2, 6}, frac{1, 3}));
		}

		TEST_METHOD(FromStringParsesFraction)
		{
			struct frac result = {0, 0};

			Assert::AreEqual(1, frac_from_string("-12/35", &result));
			Assert::AreEqual((short)-12, result.n);
			Assert::AreEqual((short)35, result.d);
		}

		TEST_METHOD(FromStringRejectsInvalidInputWithoutChangingOutput)
		{
			struct frac result = {3, 4};
			std::string aboveShortMax = std::to_string((long)SHRT_MAX + 1) + "/1";
			std::string belowShortMin = std::to_string((long)SHRT_MIN - 1) + "/1";

			Assert::AreEqual(0, frac_from_string("3/0", &result));
			Assert::AreEqual((short)3, result.n);
			Assert::AreEqual((short)4, result.d);
			Assert::AreEqual(0, frac_from_string("3/4tail", &result));
			Assert::AreEqual(0, frac_from_string(aboveShortMax.c_str(), &result));
			Assert::AreEqual(0, frac_from_string(belowShortMin.c_str(), &result));
			Assert::AreEqual(0, frac_from_string("not a fraction", &result));
		}

		TEST_METHOD(ToStringFormatsWholeNumber)
		{
			Assert::AreEqual(0, strcmp("-12", frac_to_string(frac{-12, 1})));
		}

		TEST_METHOD(ToStringFormatsZero)
		{
			Assert::AreEqual(0, strcmp("0", frac_to_string(frac{0, 5})));
		}

		TEST_METHOD(ToStringFormatsFraction)
		{
			Assert::AreEqual(0, strcmp("-12/35", frac_to_string(frac{-12, 35})));
		}
	};

	TEST_CLASS(GcfTests)
	{
	public:
		TEST_METHOD(GcfHandlesCommonInputs)
		{
			Assert::AreEqual((short)6, gcf(48, 18));
			Assert::AreEqual((short)6, gcf(18, 48));
			Assert::AreEqual((short)1, gcf(13, 17));
			Assert::AreEqual((short)21, gcf(21, 21));
		}

		TEST_METHOD(GcfHandlesZeroInputs)
		{
			Assert::AreEqual((short)12, gcf(12, 0));
			Assert::AreEqual((short)12, gcf(0, 12));
			Assert::AreEqual((short)0, gcf(0, 0));
		}

		TEST_METHOD(GcfHandlesNegativeInputs)
		{
			Assert::AreEqual((short)6, gcf(-24, 18));
			Assert::AreEqual((short)6, gcf(24, -18));
			Assert::AreEqual((short)6, gcf(-24, -18));
		}
	};
}
