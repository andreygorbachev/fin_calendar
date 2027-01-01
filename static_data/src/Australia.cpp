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


		namespace Australia
		{

			// Sydney (AUSY): the days when banks are closed in Sydney - the public holidays of New South Wales (Australia/Sydney in calendar_static-data) and the NSW Bank Holiday
			// (e.g. the days when SOFIA is not published: "Weekends, NSW public holidays and the NSW Bank Holiday (first Monday in August)",
			// https://www.asx.com.au/connectivity-and-data/information-services/benchmarks/benchmark-data/sofia)
			//
			// the Bank Holiday is not a public holiday in NSW, so it is not in Australia/Sydney:
			// from https://www.nsw.gov.au/about-nsw/public-holidays - "The Bank Holiday is not a declared public holiday",
			// "Only retail bank branches and certain financial institutions are required to remain closed"
			// (Part 3A of the Retail Trading Act 2008, before 2012 Banks and Bank Holidays Act 1912)

			namespace NSW_Bank_Holiday
			{

				// one day a year, so they are in one list
				const auto _bank_holidays = schedule::dates
				{
					// from the same sources as Australia/Sydney in calendar_static-data
					// (each Bank Holiday is also listed, commented out, in the Sydney list for its year)

					2011y / August / 1d, // Bank Holiday
					2012y / August / 6d, // Bank Holiday
					2013y / August / 5d, // Bank Holiday
					2014y / August / 4d, // Bank Holiday
					2015y / August / 3d, // Bank Holiday
					2016y / August / 1d, // Bank Holiday
					2017y / August / 7d, // Bank Holiday
					2018y / August / 6d, // Bank Holiday
					2019y / August / 5d, // Bank Holiday
					2020y / August / 3d, // Bank Holiday
					2021y / August / 2d, // Bank Holiday
					2022y / August / 1d, // Bank Holiday
					2023y / August / 7d, // Bank Holiday
					2024y / August / 5d, // Bank Holiday
					2025y / August / 4d, // Bank Holiday
					2026y / August / 3d, // Bank Holiday
					2027y / August / 2d, // Bank Holiday
				};


				static auto _make_known_schedule_0() -> schedule
				{
					return schedule{ _bank_holidays }; // the period is made from the dates
				}

				static auto _make_generated_schedule_0() -> schedule
				{
					constexpr auto BankHoliday = weekday_indexed_holiday{ August / Monday[1] }; // the first Monday in August

					const auto rules = annual_holiday_storage{
						&BankHoliday,
					};

					return make_holiday_schedule(
						years_period{ 2028y, Epoch.get_until().year() },
						rules
					);
				}

			}


			auto make_AUSY_calendar_versions() -> calendar_versions
			{
				// a single version, as the Bank Holiday was the first Monday in August in all the years covered
				const auto bank_holiday = calendar{
					NoWeekend,
					NSW_Bank_Holiday::_make_known_schedule_0() +
					NSW_Bank_Holiday::_make_generated_schedule_0()
				};

				auto result = calendar_versions{};
				for (const auto& [date, cal] : gregorian::static_data::_locate_calendar_versions("Australia/Sydney"))
					result.emplace(date, cal | bank_holiday);

				return result;
			}



			// Canberra (AUCA): the days when banks are closed in Canberra - the public holidays of the Australian Capital Territory (Australia/Canberra in calendar_static-data)
			// and the ACT bank holiday: "The Holidays Act 1958 includes bank holidays. In the ACT, there is a bank holiday on the first Monday in August."
			// (https://www.act.gov.au/living-in-the-act/public-holidays-school-terms-and-daylight-saving, section 4 of the Act)
			//
			// the bank holiday is not a public holiday in the ACT, so it is not in Australia/Canberra

			namespace ACT_Bank_Holiday
			{

				// the lists do not give the dates, only the rule (e.g. "In addition to the above public holidays, there is a bank holiday on the first Monday in August"
				// in https://www.act.gov.au/__data/assets/pdf_file/0017/3003713/ACT-Public-Holidays-2029.pdf), so all of them are generated for now;
				// if the dates are found published by the ACT Government (or the history of section 4 of the Holidays Act 1958 is checked),
				// a known part could be added here, as for the NSW Bank Holiday above - contributions welcome
				static auto _make_generated_schedule_0() -> schedule
				{
					constexpr auto BankHoliday = weekday_indexed_holiday{ August / Monday[1] }; // the first Monday in August

					const auto rules = annual_holiday_storage{
						&BankHoliday,
					};

					return make_holiday_schedule(
						years_period{ 2012y, Epoch.get_until().year() },
						rules
					);
				}

			}


			auto make_AUCA_calendar_versions() -> calendar_versions
			{
				// a single version, as the bank holiday was the first Monday in August in all the years covered
				const auto bank_holiday = calendar{
					NoWeekend,
					ACT_Bank_Holiday::_make_generated_schedule_0()
				};

				auto result = calendar_versions{};
				for (const auto& [date, cal] : gregorian::static_data::_locate_calendar_versions("Australia/Canberra"))
					result.emplace(date, cal | bank_holiday);

				return result;
			}

		}

	}

}
