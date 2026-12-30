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

#include "makers.h"

#include <known_schedule.h>

#include <period.h>
#include <schedule.h>
#include <calendar.h>
#include <weekend.h>

#include <utility>
#include <chrono>

using namespace std;
using namespace std::chrono;


namespace fin_calendar
{

	using namespace gregorian;
	using namespace gregorian::util;

	namespace static_data
	{

		using gregorian::static_data::_registry::make_known_schedule;


		namespace Israel
		{

			// the dates are announced by the Bank of Israel and there is no rule beyond them, so there is no generated part (see static_data.h in calendar_static-data)

			const auto _2022 = schedule::dates
			{
				// are we missing any dates for 2022 before SHIR started? (how do we see calendars which not starting on 1st of January?)
				2022y / March / 17d, // Purim (Tel Aviv)
				2022y / March / 18d, // Purim (Jerusalem)
				2022y / April / 15d, // Eve of Passover and Holiday abroad
				2022y / April / 18d, // Holiday abroad
				2022y / April / 22d, // Last day of Passover
				2022y / May / 5d, // Israel Independence Day
				2022y / June / 3d, // Holiday abroad
				2022y / September / 26d, // Rosh Hashanah (New Year) 1st Day
				2022y / September / 27d, // Rosh Hashanah (New Year) 2nd Day
				2022y / October / 4d, // Eve of Day of Atonement (Yom Kippur)
				2022y / October / 5d, // Day of Atonement (Yom Kippur)
				2022y / October / 10d, // First Day of Sukkot (Tabernacles)
				2022y / October / 17d, // Rejoicing of the Law Festival (Simchat Torah)
				2022y / November / 1d, // Election Day
				2022y / December / 26d, // Holiday abroad
			};

			const auto _2023 = schedule::dates
			{
				2023y / January / 2d, // Holiday abroad
				2023y / March / 7d, // Purim (Tel Aviv)
				2023y / March / 8d, // Purim (Jerusalem)
				2023y / April / 5d, // Eve of Passover
				2023y / April / 6d, // Passover
				2023y / April / 7d, // Holiday abroad
				2023y / April / 10d, // Holiday abroad
				2023y / April / 12d, // Last day of Passover
				2023y / April / 26d, // Israel Independence Day
				2023y / May / 26d, // Holiday of Shavout
				2023y / May / 29d, // Holiday abroad
				2023y / July / 27d, // Fast of Ninth of Av
				2023y / September / 15d, // Eve of Rosh Hashanah (New Year)
				2023y / September / 25d, // Day of Atonement (Yom Kippur)
				// 2023y / October / 31d, // Municipals Elections
				2023y / December / 25d, // Holiday abroad
				2023y / December / 26d, // Holiday abroad
			};

			const auto _2024 = schedule::dates
			{
				2024y / January / 1d, // Holiday abroad
				2024y / February / 27d, // Municipals Elections
				2024y / March / 25d, // Purim (Jerusalem)
				2024y / March / 29d, // Holiday abroad
				2024y / April / 22d, // Eve of Passover
				2024y / April / 23d, // Passover 1st day
				2024y / April / 29d, // Last day of Passover
				2024y / May / 14d, // Israel Independence Day
				2024y / May / 27d, // Holiday abroad
				2024y / June / 12d, // Shavout (Pentecost)
				2024y / August / 13d, // Fast of Ninth of Av
				2024y / October / 2d, // Eve of Rosh Hashanah (New Year)
				2024y / October / 3d, // Rosh Hashanah (New Year) 1st Day
				2024y / October / 4d, // Rosh Hashanah (New Year) 2nd Day
				2024y / October / 11d, // Eve of Day of Atonement (Yom Kippur)
				2024y / October / 17d, // First Day of Sukkot (Tabernacles)
				2024y / October / 24d, // Rejoicing of the Law Festival (Simchat Torah)
				2024y / December / 25d, // Holiday abroad
				2024y / December / 26d, // Holiday abroad
			};

			const auto _2025 = schedule::dates
			{
				2025y / January / 1d, // Holiday abroad
				2025y / March / 14d, // Purim
				2025y / April / 18d, // Holiday abroad
				2025y / May / 1d, // Israel Independence Day
				2025y / May / 26d, // Holiday abroad
				2025y / June / 2d, // Shavout (Pentecost)
				2025y / September / 22d, // Eve of Rosh Hashanah (New Year)
				2025y / September / 23d, // Rosh Hashanah (New Year) 1st Day
				2025y / September / 24d, // Rosh Hashanah (New Year) 2nd Day
				2025y / October / 1d, // Eve of Day of Atonement (Yom Kippur)
				2025y / October / 2d, // Day of Atonement (Yom Kippur)
				2025y / October / 7d, // First Day of Sukkot (Tabernacles)
				2025y / October / 14d, // Rejoicing of the Law Festival (Simchat Torah)
				2025y / December / 25d, // Holiday abroad
				2025y / December / 26d, // Holiday abroad
			};

			const auto _2026 = schedule::dates
			{
				2026y / January / 1d, // Holiday abroad
				2026y / March / 3d, // Purim
				2026y / March / 4d, // Purim
				2026y / April / 1d, // Eve of Passover
				2026y / April / 2d, // Passover 1st day
				2026y / April / 3d, // Holiday abroad
				2026y / April / 6d, // Holiday abroad
				2026y / April / 8d, // Last day of Passover
				2026y / April / 22d, // Israel Independence Day
				2026y / May / 22d, // Shavout (Pentecost)
				2026y / May / 25d, // Holiday abroad
				2026y / July / 23d, // Fast of Ninth of Av
				2026y / September / 11d, // Eve of Rosh Hashanah (New Year)
				2026y / September / 21d, // Day of Atonement (Yom Kippur)
				2026y / October / 27d, // General Election day
				2026y / December / 25d, // Holiday abroad
				2026y / December / 28d, // Holiday abroad
			};

			const auto _2027 = schedule::dates
			{
				// from "The dates in 2026-2027, when SHIR will not be published" (Bank of Israel, 2 July 2026)
				// (no "Holiday abroad" dates from 2027, see below)
				2027y / March / 23d, // Purim
				2027y / March / 24d, // Shushan Purim
				2027y / April / 21d, // Eve of Passover
				2027y / April / 22d, // Passover 1st day
				2027y / April / 28d, // Last day of Passover
				2027y / May / 12d, // Israel Independence Day
				2027y / June / 11d, // Shavout (Pentecost)
				2027y / August / 12d, // Fast of Ninth of Av
				2027y / October / 1d, // Eve of Rosh Hashanah (New Year)
				2027y / October / 11d, // Day of Atonement (Yom Kippur)
			};


			static auto _make_known_schedule_0() -> schedule
			{
				return make_known_schedule({
					_2022, _2023, _2024, _2025, _2026, _2027,
				});
			}


			// the days when SHIR is not published are Saturdays, Sundays and the dates which the Bank of Israel announces on its website:
			// the holidays in Israel, the other days when the Bank is closed and, until 2026, some of the holidays abroad
			// (so it is not a calendar of a place, and FpML has a code of its own for it: https://www.fpml.org/ticket/1374/)
			//
			// in July 2026 the Bank decided not to use the holidays abroad from 2027 (https://boi.org.il/en/economic-roles/financial-markets/shir/publications-and-updates),
			// e.g. SHIR is published on 1 January 2027 (the representative exchange rates are not, they still follow the holidays abroad)
			//
			// from https://www.boi.org.il/media/egfjmggc/dates-when-shir-will-not-be-published.pdf (7 August 2025, for 2025 and 2026)
			// and https://www.boi.org.il/media/qvgjjwoh/20260702-%D7%99%D7%9E%D7%99%D7%9D-%D7%91%D7%94%D7%9D-%D7%9C%D7%90-%D7%9E%D7%AA%D7%A4%D7%A8%D7%A1%D7%9D-%D7%A9%D7%99%D7%A8-%D7%90%D7%A0%D7%92%D7%9C%D7%99%D7%AA.pdf (2 July 2026, for 2026 and 2027)
			//
			// ToDo: once there are rules (a generated part), a version for the decision of July 2026, as the rules before and after it are different,
			// and maybe a version for each yearly list as well (as in GB/MPC), as the Bank chose the holidays abroad every year
			auto make_SHIR_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					_make_known_schedule_0()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}