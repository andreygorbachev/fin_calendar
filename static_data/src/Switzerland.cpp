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

#include <static_data.h>

#include <period.h>
#include <schedule.h>
#include <calendar.h>
#include <annual_holiday_interface.h>
#include <annual_holidays.h>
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

		using gregorian::static_data::Epoch;


		namespace Switzerland
		{

			constexpr auto _BerchtoldsDay = named_holiday{ January / 2d };
			constexpr auto _LabourDay = named_holiday{ May / 1d };
			constexpr auto _SwissNationalDay = named_holiday{ August / 1d };


			// Zurich (CHZU): the days when SIC (Swiss Interbank Clearing, the payment system for the Swiss franc) does not clear, from SIX, "Schedule of clearing days"
			// (https://www.six-group.com/dam/download/banking-services/interbank-clearing/en/payment_services/sic/banking-holidays.pdf, retrieved on December 25, 2026,
			// with the dates from December 24, 2026 to January 2, 2028): the public holidays of the canton of Zurich (Europe/Zurich in calendar_static-data) and Berchtold's Day
			//
			// - a holiday on a Saturday or a Sunday is in the schedule as well, and it is not moved
			// - December 24 and 31 are clearing days (the SIX Swiss Exchange is closed on them, so its trading calendar is a different one)
			//
			// the calendar is made by the rule from 1999, as no earlier edition of the schedule has been used: SARON (in the reset project) tests it, as its history
			// (from June 30, 1999) has a fixing on each business day of this calendar and on no other day
			auto make_CHZU_calendar_versions() -> _calendar_versions
			{
				const auto rules = annual_holiday_storage{
					&NewYearsDay,
					&_BerchtoldsDay,
					&GoodFriday,
					&EasterMonday,
					&_LabourDay,
					&AscensionDay,
					&WhitMonday,
					&_SwissNationalDay,
					&ChristmasDay,
					&BoxingDay // St. Stephen's Day
				};

				auto cal0 = calendar{
					SaturdaySundayWeekend,
					make_holiday_schedule(years_period{ 1999y, Epoch.get_until().year() }, rules)
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
				};
			}

		}

	}

}
