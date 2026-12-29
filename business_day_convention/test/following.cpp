// The MIT License (MIT)
//
// Copyright (c) 2025 Andrey Gorbachev
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include <following.h>

#include <gtest/gtest.h>

#include <chrono>
#include <stdexcept>

#include "setup.h"

using namespace std;
using namespace std::chrono;
using namespace gregorian;


namespace fin_calendar
{

	TEST(following, adjust_1)
	{
		const auto bdc = following{};

		const auto& c = make_calendar_england();

		const auto d1 = 2023y / January / 1d;
		const auto r1 = 2023y / January / 3d;
		EXPECT_EQ(r1, bdc.adjust(d1, c));
		const auto d2 = 2023y / January / 3d;
		const auto r2 = 2023y / January / 3d;
		EXPECT_EQ(r2, bdc.adjust(d2, c));
	}

	TEST(following, adjust_2)
	{
		const auto bdc = following{};

		const auto& c = make_calendar_england();

		const auto d1 = sys_days{ 2023y / January / 1d };
		const auto r1 = sys_days{ 2023y / January / 3d };
		EXPECT_EQ(r1, bdc.adjust(d1, c));
		const auto d2= sys_days{ 2023y / January / 3d };
		const auto r2 = sys_days{ 2023y / January / 3d };
		EXPECT_EQ(r2, bdc.adjust(d2, c));
	}

	TEST(following, adjust_3)
	{
		// what if we adjust past the end of the calendar?

		const auto bdc = following{};

		const auto& c = make_calendar_starts_ends_with_holidays();

		EXPECT_THROW(static_cast<void>(bdc.adjust(c.get_schedule().get_period().get_until(), c)), out_of_range);
	}

	TEST(following, adjust_4)
	{
		// what if we have a calendar without any business days?

		const auto bdc = following{};

		const auto& c = make_calendar_all_holidays();

		EXPECT_THROW(static_cast<void>(bdc.adjust(c.get_schedule().get_period().get_until(), c)), out_of_range);
	}

	TEST(following, adjust_5)
	{
		// what if we have a not ok date?

		const auto bdc = following{};

		const auto& c = make_calendar_england();

		EXPECT_THROW(static_cast<void>(bdc.adjust(2026y / June / 31d, c)), domain_error);
		EXPECT_THROW(static_cast<void>(bdc.adjust(2026y / February / 29d, c)), domain_error);
	}

	TEST(following, adjust_6) // the types which convert to year_month_day or sys_days
	{
		const auto bdc = following{};

		const auto& c = make_calendar_england();

		EXPECT_EQ(2023y / May / 2d, bdc.adjust(2023y / April / last, c)); // a Sunday
		EXPECT_EQ(sys_days{ 2023y / May / 2d }, bdc.adjust(2023y / May / Monday[1], c)); // a holiday
	}

}
