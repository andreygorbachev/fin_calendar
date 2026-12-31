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

		// testing strategy for static_data (all the tests in this folder):
		// ToDo: import the approach to testing static data from the calendar project as soon as it is settled there
		// (for now it is to test only the code and not the data, with a future idea of comparing the realised dates with the applicable rules -
		// see environment.cpp and UK_test.cpp in static_data/test of calendar); until then the tests here stay as they are, including the ones which test the data

		TEST(locate_calendar, GBLO)
		{
			// before and after the bank holiday for the State Funeral of Queen Elizabeth II was announced
			for (const auto& as_of_date : { 2022y / September / 9d, 2022y / September / 10d })
				EXPECT_EQ(
					gregorian::static_data::locate_calendar("Europe/London", as_of_date),
					locate_calendar("GBLO", as_of_date)
				);

			EXPECT_TRUE(locate_calendar("GBLO", 2022y / September / 9d).is_business_day(2022y / September / 19d));
			EXPECT_FALSE(locate_calendar("GBLO", 2022y / September / 10d).is_business_day(2022y / September / 19d));
		}

		TEST(locate_calendar, GBED)
		{
			// before and after the bank holiday for the State Funeral of Queen Elizabeth II was announced
			for (const auto& as_of_date : { 2022y / September / 9d, 2022y / September / 10d })
				EXPECT_EQ(
					gregorian::static_data::locate_calendar("Europe/London", as_of_date),
					locate_calendar("GBED", as_of_date)
				);

			// not the bank holidays in Scotland
			const auto as_of_date = 2026y / December / 27d;
			const auto& GBED = locate_calendar("GBED", as_of_date);
			const auto& Edinburgh = gregorian::static_data::locate_calendar("Europe/Edinburgh", as_of_date);

			EXPECT_TRUE(GBED.is_business_day(2026y / January / 2d)); // 2 January
			EXPECT_FALSE(Edinburgh.is_business_day(2026y / January / 2d));

			EXPECT_FALSE(GBED.is_business_day(2026y / April / 6d)); // Easter Monday
			EXPECT_TRUE(Edinburgh.is_business_day(2026y / April / 6d));
		}

		TEST(locate_calendar, copies)
		{
			const auto as_of_date = 2026y / December / 25d;

			EXPECT_EQ(gregorian::static_data::locate_calendar("Europe/Warsaw", as_of_date), locate_calendar("PLWA", as_of_date));
			EXPECT_EQ(gregorian::static_data::locate_calendar("Europe/Paris", as_of_date), locate_calendar("FRPA", as_of_date));
			EXPECT_EQ(gregorian::static_data::locate_calendar("Europe/Amsterdam", as_of_date), locate_calendar("NLAM", as_of_date));
			EXPECT_EQ(gregorian::static_data::locate_calendar("Europe/Amsterdam", as_of_date), locate_calendar("NLRO", as_of_date));
			EXPECT_EQ(gregorian::static_data::locate_calendar("Africa/Johannesburg", as_of_date), locate_calendar("ZAJO", as_of_date));

			EXPECT_EQ(gregorian::static_data::locate_calendar("Australia/Melbourne", as_of_date), locate_calendar("AUME", as_of_date));
			EXPECT_EQ(gregorian::static_data::locate_calendar("Pacific/Auckland", as_of_date), locate_calendar("NZAU", as_of_date));
			EXPECT_EQ(gregorian::static_data::locate_calendar("Pacific/Wellington", as_of_date), locate_calendar("NZWE", as_of_date));

			EXPECT_EQ(locate_calendar("NYFD", as_of_date), locate_calendar("USNY", as_of_date));
		}

		TEST(locate_calendar, EUTA)
		{
			// TARGET is closed on 1 May, but not on the bank holidays in England
			const auto& cal = locate_calendar("EUTA", 2026y / December / 25d);
			EXPECT_FALSE(cal.is_business_day(2026y / May / 1d));
			EXPECT_TRUE(cal.is_business_day(2026y / May / 4d));

			EXPECT_THROW(static_cast<void>(locate_calendar("EUTA", 2006y / December / 31d)), runtime_error); // before its first version
		}

		TEST(locate_calendar, GB_MPC)
		{
			// before and after the announcement of September 15, 2022 was postponed to September 22, 2022
			const auto& cal0 = locate_calendar("GB/MPC", 2022y / September / 8d);
			EXPECT_TRUE(cal0.is_business_day(2022y / September / 15d));
			EXPECT_FALSE(cal0.is_business_day(2022y / September / 22d));

			const auto& cal1 = locate_calendar("GB/MPC", 2022y / September / 9d);
			EXPECT_FALSE(cal1.is_business_day(2022y / September / 15d));
			EXPECT_TRUE(cal1.is_business_day(2022y / September / 22d));
		}

		TEST(locate_calendar, ILS_SHIR)
		{
			// SHIR is not published on the holidays in Israel and, until 2026, on some of the holidays abroad
			const auto& cal = locate_calendar("ILS-SHIR", 2026y / December / 25d);
			EXPECT_FALSE(cal.is_business_day(2026y / September / 21d)); // Day of Atonement (Yom Kippur)
			EXPECT_FALSE(cal.is_business_day(2026y / December / 25d)); // Holiday abroad
			EXPECT_FALSE(cal.is_business_day(2026y / December / 27d)); // Sunday (a working day in Israel)
			EXPECT_TRUE(cal.is_business_day(2026y / December / 29d));

			// no holidays abroad from 2027
			EXPECT_FALSE(cal.is_business_day(2026y / January / 1d));
			EXPECT_TRUE(cal.is_business_day(2027y / January / 1d));
			EXPECT_TRUE(cal.is_business_day(2027y / March / 26d)); // Good Friday
			EXPECT_TRUE(cal.is_business_day(2027y / May / 31d)); // the bank holiday in London and Memorial Day in the US
		}

		TEST(locate_calendar, unknown)
		{
			EXPECT_THROW(static_cast<void>(locate_calendar("foo", 2026y / December / 24d)), runtime_error);
			EXPECT_THROW(static_cast<void>(locate_calendar("Europe/London", 2026y / December / 24d)), runtime_error); // does not fall back to calendar_static-data
		}

	}

}
