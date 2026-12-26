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


		TEST(static, SIFMA)
		{
			const auto& cal0 = locate_calendar("USGS", Epoch.get_from());
			EXPECT_FALSE(cal0.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_FALSE(cal0.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal0.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal1a = locate_calendar("USGS", 2012y / October / 28d);
			EXPECT_FALSE(cal1a.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_FALSE(cal1a.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal1a.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal1b = locate_calendar("USGS", 2012y / October / 29d);
			EXPECT_TRUE(cal1b.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_FALSE(cal1b.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal1b.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal2a = locate_calendar("USGS", 2018y / November / 30d);
			EXPECT_TRUE(cal2a.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_FALSE(cal2a.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal2a.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal2b = locate_calendar("USGS", 2018y / December / 1d);
			EXPECT_TRUE(cal2b.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_TRUE(cal2b.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal2b.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal3a = locate_calendar("USGS", 2021y / July / 13d);
			EXPECT_TRUE(cal3a.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_TRUE(cal3a.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_FALSE(cal3a.is_non_business_day(2022y / June / 20d)); // Juneteenth

			const auto& cal3b = locate_calendar("USGS", 2021y / July / 14d);
			EXPECT_TRUE(cal3b.is_non_business_day(2012y / October / 30d)); // Hurricane Sandy
			EXPECT_TRUE(cal3b.is_non_business_day(2018y / December / 5d)); // In Honor of Former President George H.W.Bush
			EXPECT_TRUE(cal3b.is_non_business_day(2022y / June / 20d)); // Juneteenth
		}

		TEST(static, SOFR)
		{
			// SOFR differ from SIFMA only on some Good Friday days
			const auto expected_diffs = schedule::dates
			{
				2021y / April / 2d,
				2023y / April / 7d,
				2026y / April / 3d,
			};

			const auto as_of_date = 2026y / April / 9d;
			const auto& SOFR_calendar = locate_calendar("US/SOFR", as_of_date);
			const auto& SIFMA_calendar = locate_calendar("USGS", as_of_date);

			const auto SOFR_start_date = 2018y / April / 2d;
			const auto comparison_period = days_period{ SOFR_start_date, as_of_date }; // should we do it over the Epoch?

			auto diffs = schedule::dates{};
			ranges::set_symmetric_difference(
				SOFR_calendar.make_business_days_schedule(comparison_period).get_dates(),
				SIFMA_calendar.make_business_days_schedule(comparison_period).get_dates(),
				inserter(diffs, diffs.begin())
			);

			EXPECT_EQ(expected_diffs, diffs);
		}

		TEST(static, NFP)
		{
			const auto& cal0 = locate_calendar("US/NFP", 2026y / February / 1d);
			EXPECT_TRUE(cal0.is_business_day(2026y / February / 6d)); // scheduled
			EXPECT_FALSE(cal0.is_business_day(2026y / February / 11d)); // adjusted due to government shutdown

			const auto& cal1 = locate_calendar("US/NFP", 2026y / February / 2d); // government shutdown starts
			EXPECT_FALSE(cal1.is_business_day(2026y / February / 6d)); // scheduled
			EXPECT_FALSE(cal1.is_business_day(2026y / February / 11d)); // adjusted due to government shutdown

			const auto& cal2 = locate_calendar("US/NFP", 2026y / February / 4d); // government shutdown ends
			EXPECT_FALSE(cal2.is_business_day(2026y / February / 6d)); // scheduled
			EXPECT_TRUE(cal2.is_business_day(2026y / February / 11d)); // adjusted due to government shutdown
		}

		TEST(static, FRBNY)
		{
			// FRBNY business days differ from federal ones only on the Friday before a Saturday holiday
			// (the Federal Reserve Banks are open, federal employees are not)
			const auto expected_diffs = schedule::dates
			{
				2010y / December / 31d, // New Year's Day 2011
				2015y / July / 3d, // Independence Day
				2017y / November / 10d, // Veterans Day
				2020y / July / 3d, // Independence Day
				2021y / June / 18d, // Juneteenth National Independence Day (the first one)
				2021y / December / 24d, // Christmas Day
				2021y / December / 31d, // New Year's Day 2022
				2023y / November / 10d, // Veterans Day
				2026y / July / 3d, // Independence Day
				2027y / June / 18d, // Juneteenth National Independence Day
				2027y / December / 24d, // Christmas Day
				2027y / December / 31d, // New Year's Day 2028
				2028y / November / 10d, // Veterans Day
			};

			const auto as_of_date = 2026y / December / 19d;
			const auto& FRBNY_calendar = locate_calendar("NYFD", as_of_date);
			const auto& Federal_calendar = gregorian::static_data::locate_calendar("America/USA", as_of_date);

			const auto comparison_period = days_period{ 2010y / December / 31d, 2030y / LastDayOfDecember }; // America/USA starts on 2010y / December / 31d

			auto diffs = schedule::dates{};
			ranges::set_symmetric_difference(
				FRBNY_calendar.make_business_days_schedule(comparison_period).get_dates(),
				Federal_calendar.make_business_days_schedule(comparison_period).get_dates(),
				inserter(diffs, diffs.begin())
			);

			EXPECT_EQ(expected_diffs, diffs);

			for (const auto& d : diffs)
				EXPECT_TRUE(FRBNY_calendar.is_business_day(d));

			// the generated part: in every diff FRBNY is open and the federal calendar is closed, on a Friday
			const auto generated_period = days_period{ 2031y / FirstDayOfJanuary, Epoch.get_until() };

			auto generated_diffs = schedule::dates{};
			ranges::set_symmetric_difference(
				FRBNY_calendar.make_business_days_schedule(generated_period).get_dates(),
				Federal_calendar.make_business_days_schedule(generated_period).get_dates(),
				inserter(generated_diffs, generated_diffs.begin())
			);

			EXPECT_FALSE(generated_diffs.empty());
			for (const auto& d : generated_diffs)
			{
				EXPECT_TRUE(FRBNY_calendar.is_business_day(d));
				EXPECT_EQ(Friday, weekday{ sys_days{ d } });
			}
		}

		TEST(static, FRBNY_Sunday)
		{
			const auto& cal = locate_calendar("NYFD", 2026y / December / 19d);

			// Sunday holidays move to Monday, in the known and in the generated parts
			EXPECT_FALSE(cal.is_business_day(2006y / January / 2d)); // New Year's Day
			EXPECT_FALSE(cal.is_business_day(2027y / July / 5d)); // Independence Day
			EXPECT_FALSE(cal.is_business_day(2029y / November / 12d)); // Veterans Day
			EXPECT_FALSE(cal.is_business_day(2034y / January / 2d)); // New Year's Day
			EXPECT_FALSE(cal.is_business_day(2032y / July / 5d)); // Independence Day

			// Saturday holidays do not move, in the known and in the generated parts
			EXPECT_TRUE(cal.is_business_day(2004y / December / 24d)); // Christmas Day
			EXPECT_TRUE(cal.is_business_day(2004y / December / 27d));
			EXPECT_TRUE(cal.is_business_day(2032y / December / 24d)); // Christmas Day
			EXPECT_TRUE(cal.is_business_day(2032y / December / 27d));
		}

		TEST(static, FRBNY_Juneteenth)
		{
			const auto& cal0 = locate_calendar("NYFD", 2021y / June / 16d);
			EXPECT_TRUE(cal0.is_business_day(2022y / June / 20d));
			EXPECT_TRUE(cal0.is_business_day(2033y / June / 20d));

			const auto& cal1 = locate_calendar("NYFD", 2021y / June / 17d);
			EXPECT_TRUE(cal1.is_business_day(2021y / June / 18d)); // Juneteenth fell on a Saturday, the Banks were open
			EXPECT_FALSE(cal1.is_business_day(2022y / June / 20d)); // Juneteenth fell on a Sunday
			EXPECT_FALSE(cal1.is_business_day(2033y / June / 20d)); // from the generated part
		}

		TEST(static, FRBNY_start)
		{
			// covers the EFFR history published by the New York Fed (from July 3, 2000)
			const auto& cal = locate_calendar("NYFD", 2026y / December / 19d);
			EXPECT_EQ(2000y / January / 1d, cal.get_schedule().get_period().get_from());
			EXPECT_TRUE(cal.is_business_day(2000y / July / 3d));
			EXPECT_FALSE(cal.is_business_day(2000y / July / 4d));
		}

		TEST(static, New_York)
		{
			// America/New_York (General Construction Law section 24) and NYFD have different business days
			// only on Lincoln's Birthday (or the next day, if it is a Sunday) and on Election Day, when they fall on a weekday
			const auto as_of_date = 2026y / December / 19d;
			const auto& New_York_calendar = gregorian::static_data::locate_calendar("America/New_York", as_of_date);
			const auto& FRBNY_calendar = locate_calendar("NYFD", as_of_date);

			const auto period = days_period{ 2000y / FirstDayOfJanuary, Epoch.get_until() };

			auto expected_diffs = schedule::dates{};
			for (auto y = period.get_from().year(); y <= period.get_until().year(); ++y)
			{
				const auto lincoln = sys_days{ y / February / 12d };
				const auto lincoln_wd = weekday{ lincoln };
				if (lincoln_wd == Sunday)
					expected_diffs.insert(year_month_day{ lincoln + days{ 1 } });
				else if (lincoln_wd != Saturday)
					expected_diffs.insert(year_month_day{ lincoln });

				expected_diffs.insert(year_month_day{ sys_days{ y / November / Monday[1] } + days{ 1 } }); // Election Day, always a Tuesday
			}

			auto diffs = schedule::dates{};
			ranges::set_symmetric_difference(
				New_York_calendar.make_business_days_schedule(period).get_dates(),
				FRBNY_calendar.make_business_days_schedule(period).get_dates(),
				inserter(diffs, diffs.begin())
			);

			EXPECT_EQ(expected_diffs, diffs);

			for (const auto& d : diffs)
			{
				EXPECT_TRUE(New_York_calendar.is_non_business_day(d));
				EXPECT_TRUE(FRBNY_calendar.is_business_day(d));
			}
		}

	}

}
