// The MIT License (MIT)
//
// Copyright (c) 2026 Andrey Gorbachev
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

#include <gtest/gtest.h>

#include <chrono>
#include <stdexcept>

using namespace std;
using namespace std::chrono;


namespace fin_calendar
{

	namespace static_data
	{

		TEST(locate_calendar, GBLO)
		{
			// before and after the bank holiday for the State Funeral of Queen Elizabeth II was announced
			for (const auto& as_of_date : { 2022y / September / 9d, 2022y / September / 10d })
				EXPECT_EQ(
					&gregorian::static_data::locate_calendar("Europe/London", as_of_date),
					&locate_calendar("GBLO", as_of_date)
				); // the same calendar, not a copy

			EXPECT_TRUE(locate_calendar("GBLO", 2022y / September / 9d).is_business_day(2022y / September / 19d));
			EXPECT_FALSE(locate_calendar("GBLO", 2022y / September / 10d).is_business_day(2022y / September / 19d));
		}

		TEST(locate_calendar, EUTA)
		{
			// the same as Europe/T2 in calendar_static-data, until it is removed there
			const auto as_of_date = 2026y / December / 25d;
			EXPECT_EQ(
				gregorian::static_data::locate_calendar("Europe/T2", as_of_date),
				locate_calendar("EUTA", as_of_date)
			);

			EXPECT_THROW(static_cast<void>(locate_calendar("EUTA", 2006y / December / 31d)), runtime_error); // before its first version
		}

		TEST(locate_calendar, unknown)
		{
			EXPECT_THROW(static_cast<void>(locate_calendar("foo", 2026y / December / 24d)), runtime_error);
			EXPECT_THROW(static_cast<void>(locate_calendar("Europe/London", 2026y / December / 24d)), runtime_error); // does not fall back to calendar_static-data
		}

	}

}
