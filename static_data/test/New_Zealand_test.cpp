// The MIT License (MIT)
//
// Copyright (c) 2023 Andrey Gorbachev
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

#include <fin_calendar/static_data.h>

#include <static_data.h>

#include <period.h>
#include <schedule.h>
#include <calendar.h>

#include <gtest/gtest.h>

#include <chrono>
#include <stdexcept>

using namespace std;
using namespace std::chrono;


namespace fin_calendar
{

	using namespace gregorian;
	using namespace gregorian::util;

	namespace static_data
	{

		TEST(static, NZBD)
		{
			EXPECT_THROW(static_cast<void>(locate_calendar("NZBD", 2025y / April / 27d)), runtime_error); // before it was adopted
			EXPECT_NO_THROW(static_cast<void>(locate_calendar("NZBD", 2025y / April / 28d)));

			// the anniversary days are business days
			const auto as_of_date = 2026y / December / 25d;
			EXPECT_TRUE(locate_calendar("NZBD", as_of_date).is_business_day(2026y / January / 19d)); // Wellington
			EXPECT_FALSE(locate_calendar("NZWE", as_of_date).is_business_day(2026y / January / 19d));
			EXPECT_TRUE(locate_calendar("NZBD", as_of_date).is_business_day(2026y / January / 26d)); // Auckland
			EXPECT_FALSE(locate_calendar("NZAU", as_of_date).is_business_day(2026y / January / 26d));
		}

		TEST(static, OCR)
		{
			// the OCR Compound Index is published when banks are open in both Auckland and Wellington from 2021 to 2025 (its earlier history is different), and on the New Zealand Business Days from 2026
			const auto as_of_date = 2026y / December / 25d;
			const auto& OCR = gregorian::static_data::locate_calendar("Pacific/OCR", as_of_date);

			const auto before = days_period{ 2021y / FirstDayOfJanuary, 2025y / LastDayOfDecember };
			EXPECT_EQ(
				OCR.make_business_days_schedule(before),
				(locate_calendar("NZAU", as_of_date) | locate_calendar("NZWE", as_of_date)).make_business_days_schedule(before)
			);

			const auto after = days_period{ 2026y / FirstDayOfJanuary, gregorian::static_data::Epoch.get_until() };
			EXPECT_EQ(
				OCR.make_business_days_schedule(after),
				locate_calendar("NZBD", as_of_date).make_business_days_schedule(after)
			);
		}

	}

}
