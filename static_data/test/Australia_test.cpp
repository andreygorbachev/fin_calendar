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

using namespace std;
using namespace std::chrono;


namespace fin_calendar
{

	using namespace gregorian;
	using namespace gregorian::util;

	namespace static_data
	{

		TEST(static, AUSY)
		{
			const auto as_of_date = 2026y / December / 13d;
			const auto& cal = locate_calendar("AUSY", as_of_date);

			// the Bank Holiday in the known part (2011 to 2027) and in the generated part (from 2028) are both the first Monday in August
			for (auto y = 2011y; y <= 2040y; ++y)
			{
				const auto bank_holiday = year_month_day{ sys_days{ y / August / Monday[1] } };
				EXPECT_FALSE(cal.is_business_day(bank_holiday)) << bank_holiday;
				EXPECT_TRUE(cal.is_business_day(sys_days{ bank_holiday } + days{ 7 })) << bank_holiday;

				// it is not a public holiday, and it is only in New South Wales
				EXPECT_TRUE(gregorian::static_data::locate_calendar("Australia/Sydney", as_of_date).is_business_day(bank_holiday)) << bank_holiday;
				EXPECT_TRUE(locate_calendar("AUME", as_of_date).is_business_day(bank_holiday)) << bank_holiday;
			}

			EXPECT_FALSE(cal.is_business_day(2022y / August / 6d)); // Saturday
			EXPECT_FALSE(cal.is_business_day(2026y / January / 26d)); // Australia Day
		}

		TEST(static, AUSY_versions)
		{
			// the versions are the ones of Australia/Sydney, e.g. the National Day of Mourning for Queen Elizabeth II
			EXPECT_TRUE(locate_calendar("AUSY", 2022y / September / 10d).is_business_day(2022y / September / 22d));
			EXPECT_FALSE(locate_calendar("AUSY", 2022y / September / 11d).is_business_day(2022y / September / 22d));
		}

	}

}
