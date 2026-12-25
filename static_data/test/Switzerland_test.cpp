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
#include <algorithm>
#include <iterator>

using namespace std;
using namespace std::chrono;


namespace fin_calendar
{

	using namespace gregorian;
	using namespace gregorian::util;

	namespace static_data
	{

		using gregorian::static_data::Epoch;


		TEST(static, CHZU)
		{
			// the banks in Zurich are also closed on Berchtold's Day (January 2), which is not a public holiday
			const auto as_of_date = 2026y / December / 25d;

			auto expected_diffs = schedule::dates{};
			for (auto y = Epoch.get_from().year(); y <= Epoch.get_until().year(); ++y)
				if (const auto wd = weekday{ sys_days{ y / January / 2d } }; wd != Saturday && wd != Sunday)
					expected_diffs.insert(y / January / 2d);

			auto diffs = schedule::dates{};
			ranges::set_symmetric_difference(
				locate_calendar("CHZU", as_of_date).make_business_days_schedule(Epoch).get_dates(),
				gregorian::static_data::locate_calendar("Europe/Zurich", as_of_date).make_business_days_schedule(Epoch).get_dates(),
				inserter(diffs, diffs.begin())
			);

			EXPECT_EQ(expected_diffs, diffs);
			EXPECT_FALSE(locate_calendar("CHZU", as_of_date).is_business_day(2026y / January / 2d));
			EXPECT_TRUE(locate_calendar("CHZU", as_of_date).is_business_day(2026y / December / 24d));
		}

	}

}
