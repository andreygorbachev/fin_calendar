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
#include <business_day_adjusters.h>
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

		namespace Japan
		{

			constexpr auto _NewYearsDay2 = named_holiday{ January / 2d };
			constexpr auto _NewYearsDay3 = named_holiday{ January / 3d };


			// the Bank of Japan's holidays (Statement of Business Procedures, Article 4(1), in force since 1 April 1998, https://www.boj.or.jp/about/boj_law/ghousyo.htm):
			// the holidays of the Act on National Holidays (so the national holidays of Asia/Tokyo in calendar_static-data, with its versions), 31 December to 3 January,
			// and Saturdays and Sundays; the banks' holidays (Banking Act, Article 15, and its Enforcement Order, Article 5) are the same days,
			// so one calendar for both for now (they are in different rules, so they might need separate calendars one day);
			// Article 4(4) lets the Bank close on other days too, announced at its offices - none from 2011, as TONA was published on every other weekday
			auto make_JPTO_calendar_versions() -> _calendar_versions
			{
				const auto year_end = annual_holiday_storage{
					&NewYearsEve,
					&_NewYearsDay2,
					&_NewYearsDay3
				};

				auto result = _calendar_versions{};
				for (const auto& [date, cal] : gregorian::static_data::_locate_calendar_versions("Asia/Tokyo"))
				{
					const auto& s = cal.get_schedule();
					const auto& p = s.get_period();

					result.emplace(
						date,
						calendar{
							SaturdaySundayWeekend,
							s | make_holiday_schedule(years_period{ p.get_from().year(), p.get_until().year() }, year_end)
						}
					);
				}

				return result;
			}

		}

	}

}
