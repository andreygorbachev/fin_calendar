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
#include <known_schedule.h>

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

		using gregorian::static_data::_registry::make_known_schedule;
		using gregorian::static_data::Epoch;


		namespace Canada
		{

			// Victoria Day - the Holidays Act, section 4 (https://laws-lois.justice.gc.ca/eng/acts/H-5/FullText.html): "The first Monday immediately preceding May 25",
			// so when May 25 is a Monday the holiday is May 18 (e.g. 2020 and 2026 - also the CORRA publication days and the Bank of Canada holiday schedule),
			// not May 25 (as GitHub Copilot's first version of the earlier _victoria_day_holiday class had it); so the last Monday on or before May 24
			constexpr auto _May24 = named_holiday{ May / 24d };
			constexpr auto _VictoriaDay = weekday_on_or_before_holiday{ &_May24, Monday };

			// from Wikipedia
			constexpr auto _CanadaDay = named_holiday{ July / 1d }; // celebrates the anniversary of Canadian Confederation which occurred on July 1, 1867
			constexpr auto _LabourDay = weekday_indexed_holiday{ September / Monday[1] }; // occurs on the first Monday in September
			constexpr auto _NDTR = named_holiday{ September / 30d }; // National Day for Truth and Reconciliation // day of memorial to recognize the atrocities and multi-generational effects of the Canadian Indian residential school system
			constexpr auto _ThanksgivingDay = weekday_indexed_holiday{ October / Monday[2] }; // held on the second Monday in October
			constexpr auto _RemembranceDay = named_holiday{ November / 11d }; // is observed on 11 November to recall the end of First World War hostilities



			// CATO (IIAC below): the domestic bond and money market closures recommended each year by the Debt Markets Committee of the
			// Investment Industry Association of Canada (IIAC), the "Schedule of Recommended Closings of the Domestic Bond and Money Markets"
			// (the Canadian counterpart of the SIFMA recommendations, see USGS in USA.cpp); from 2026 it is published by the Canadian Forum for Financial Markets (CFFiM),
			// which took over the IIAC website (https://iiac.ca/market-closure-schedule/ now shows the CFFiM page, https://cffim-fcmfi.ca/market-closure-schedule/)
			// these are the Toronto banking days: CORRA is published each day that "Schedule I banks under the Bank Act (Canada) are open for business in Toronto"
			// (https://www.bankofcanada.ca/rates/interest-rates/corra/), and the Bank of Canada notices of its holiday schedule refer to the IIAC recommendations
			// (and to Payments Canada); the weekdays without CORRA since June 12, 2020 (when the Bank of Canada took over CORRA) are exactly the days below
			// unlike the Ontario law (America/Toronto in calendar_static-data) there is no Easter Monday, there is a Civic Holiday (the first Monday in August) and
			// the National Day for Truth and Reconciliation (from 2021), and a holiday on a weekend moves to the following business day
			// (so Christmas Day and Boxing Day on a weekend move to the Monday and the Tuesday)
			// CATO is the FpML business center code for Toronto: FpML only names the city, that these are its days is our choice (for the reasons above)
			// early closes (1:00 pm ET, from 2025 1:30 pm ET) are not holidays and are not kept here

			namespace CATO
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - National Day for Truth and Reconciliation, a new rule from 2021 (_2021b and the later years) - announced on 25 June 2021 (see make_CATO_calendar_versions for the source)

				// Holiday Schedule 2012 member advisory (http://www.iiac.ca/welcome-to-iiac/resources/holiday-schedule/ as captured by the Wayback Machine on
				// August 31, 2012, https://web.archive.org/web/20120831113118/http://www.iiac.ca/welcome-to-iiac/resources/holiday-schedule/;
				// the page captured on December 22, 2011 already links to the 2012 advisory)
				const auto _2012 = schedule::dates
				{
					2012y / January / 2d, // New Year's Day (in lieu of January 1st)
					2012y / February / 20d, // Family Day
					2012y / April / 6d, // Good Friday
					2012y / May / 21d, // Victoria Day
					2012y / July / 2d, // Canada Day (in lieu of July 1st)
					2012y / August / 6d, // Civic Holiday
					2012y / September / 3d, // Labour Day
					2012y / October / 8d, // Thanksgiving Day
					2012y / November / 12d, // Remembrance Day (in lieu of November 11th)
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20130508103014/http://www.iiac.ca/welcome-to-iiac/resources/holiday-schedule/
				// (also https://web.archive.org/web/20131221052045/http://iiac.ca/market-closure-schedule/)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / February / 18d, // Family Day
					2013y / March / 29d, // Good Friday
					2013y / May / 20d, // Victoria Day
					2013y / July / 1d, // Canada Day
					2013y / August / 5d, // Civic Holiday
					2013y / September / 2d, // Labour Day
					2013y / October / 14d, // Thanksgiving Day
					2013y / November / 11d, // Remembrance Day
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20141029175840/http://iiac.ca/market-closure-schedule/
				// (member advisory http://iiac.ca/wp-content/uploads/Holiday-Schedule-for-2014.pdf)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / February / 17d, // Family Day
					2014y / April / 18d, // Good Friday
					2014y / May / 19d, // Victoria Day
					2014y / July / 1d, // Canada Day
					2014y / August / 4d, // Civic Holiday
					2014y / September / 1d, // Labour Day
					2014y / October / 13d, // Thanksgiving Day
					2014y / November / 11d, // Remembrance Day
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20150615034156/http://iiac.ca/market-closure-schedule/
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / February / 16d, // Family Day
					2015y / April / 3d, // Good Friday
					2015y / May / 18d, // Victoria Day
					2015y / July / 1d, // Canada Day
					2015y / August / 3d, // Civic Holiday
					2015y / September / 7d, // Labour Day
					2015y / October / 12d, // Thanksgiving Day
					2015y / November / 11d, // Remembrance Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 28d, // Boxing Day (in lieu of Saturday, December 26)
				};

				// https://web.archive.org/web/20161020075040/http://iiac.ca/market-closure-schedule/
				// (member advisory http://iiac.ca/wp-content/uploads/IIAC-Debt-Market-Holiday-Schedule-for-2016.pdf)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / February / 15d, // Family Day
					2016y / March / 25d, // Good Friday
					2016y / May / 23d, // Victoria Day
					2016y / July / 1d, // Canada Day
					2016y / August / 1d, // Civic Holiday
					2016y / September / 5d, // Labour Day
					2016y / October / 10d, // Thanksgiving Day
					2016y / November / 11d, // Remembrance Day
					2016y / December / 26d, // Christmas Day (in lieu of Sunday, December 25)
					2016y / December / 27d, // Boxing Day (in lieu of Monday, December 26)
				};

				// https://web.archive.org/web/20170617163909/http://iiac.ca/market-closure-schedule/
				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // New Year's Day (in lieu of Sunday, January 1)
					2017y / February / 20d, // Family Day
					2017y / April / 14d, // Good Friday
					2017y / May / 22d, // Victoria Day
					2017y / July / 3d, // Canada Day (in lieu of Saturday, July 1)
					2017y / August / 7d, // Civic Holiday
					2017y / September / 4d, // Labour Day
					2017y / October / 9d, // Thanksgiving Day
					2017y / November / 13d, // Remembrance Day (in lieu of Saturday, November 11)
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20180905060025/https://iiac.ca/market-closure-schedule/
				// (member advisory https://iiac.ca/wp-content/uploads/IIAC-Debt-Markets-Holiday-Schedule-for-2018.pdf)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / February / 19d, // Family Day
					2018y / March / 30d, // Good Friday
					2018y / May / 21d, // Victoria Day
					2018y / July / 2d, // Canada Day (in lieu of Sunday, July 1)
					2018y / August / 6d, // Civic Holiday
					2018y / September / 3d, // Labour Day
					2018y / October / 8d, // Thanksgiving Day
					2018y / November / 12d, // Remembrance Day (in lieu of Sunday, November 11)
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20190823010627/https://iiac.ca/market-closure-schedule/
				// (member advisory https://iiac.ca/wp-content/uploads/Debt-Holiday-Schedule-for-2019-Final.pdf)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / February / 18d, // Family Day
					2019y / April / 19d, // Good Friday
					2019y / May / 20d, // Victoria Day
					2019y / July / 1d, // Canada Day
					2019y / August / 5d, // Civic Holiday
					2019y / September / 2d, // Labour Day
					2019y / October / 14d, // Thanksgiving Day
					2019y / November / 11d, // Remembrance Day
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				// https://web.archive.org/web/20201024180011/https://iiac.ca/market-closure-schedule/
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / February / 17d, // Family Day
					2020y / April / 10d, // Good Friday
					2020y / May / 18d, // Victoria Day
					2020y / July / 1d, // Canada Day
					2020y / August / 3d, // Civic Holiday
					2020y / September / 7d, // Labour Day
					2020y / October / 12d, // Thanksgiving Day
					2020y / November / 11d, // Remembrance Day
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Boxing Day (in lieu of the 26th of December)
				};

				// the 2021 schedule before the National Day for Truth and Reconciliation was added
				// (member advisory https://iiac.ca/wp-content/uploads/Debt-Holiday-Schedule-for-2021-docx.pdf)
				const auto _2021a = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / February / 15d, // Family Day
					2021y / April / 2d, // Good Friday
					2021y / May / 24d, // Victoria Day
					2021y / July / 1d, // Canada Day
					2021y / August / 2d, // Civic Holiday
					2021y / September / 6d, // Labour Day
					2021y / October / 11d, // Thanksgiving Day
					2021y / November / 11d, // Remembrance Day
					2021y / December / 27d, // Christmas Day (in lieu of Saturday, December 25)
					2021y / December / 28d, // Boxing Day (in lieu of Sunday, December 26)
				};

				// the revised 2021 schedule (https://web.archive.org/web/20211027103332/https://iiac.ca/market-closure-schedule/)
				const auto _2021b = schedule::dates
				{
					2021y / January / 1d, // New Year's Day
					2021y / February / 15d, // Family Day
					2021y / April / 2d, // Good Friday
					2021y / May / 24d, // Victoria Day
					2021y / July / 1d, // Canada Day
					2021y / August / 2d, // Civic Holiday
					2021y / September / 6d, // Labour Day
					2021y / September / 30d, // National Day for Truth and Reconciliation
					2021y / October / 11d, // Thanksgiving Day
					2021y / November / 11d, // Remembrance Day
					2021y / December / 27d, // Christmas Day (in lieu of Saturday, December 25)
					2021y / December / 28d, // Boxing Day (in lieu of Sunday, December 26)
				};

				// https://web.archive.org/web/20220927051818/https://iiac.ca/market-closure-schedule/
				// (member advisory https://iiac.ca/wp-content/uploads/IIAC-Debt-Holiday-Schedule-for-2022.pdf)
				const auto _2022 = schedule::dates
				{
					2022y / January / 3d, // New Year's Day (in lieu of Saturday, January 1)
					2022y / February / 21d, // Family Day
					2022y / April / 15d, // Good Friday
					2022y / May / 23d, // Victoria Day
					2022y / July / 1d, // Canada Day
					2022y / August / 1d, // Civic Holiday
					2022y / September / 5d, // Labour Day
					2022y / September / 30d, // National Day for Truth and Reconciliation
					2022y / October / 10d, // Thanksgiving Day
					2022y / November / 11d, // Remembrance Day
					2022y / December / 26d, // Christmas Day (in lieu of Sunday, December 25)
					2022y / December / 27d, // Boxing Day (in lieu of Monday, December 26)
				};

				// member advisory https://iiac.ca/wp-content/uploads/Debt-Holiday-Schedule-for-2023.pdf
				// (https://web.archive.org/web/20221109173423/https://iiac.ca/wp-content/uploads/Debt-Holiday-Schedule-for-2023.pdf)
				const auto _2023 = schedule::dates
				{
					2023y / January / 2d, // New Year's Day (in lieu of January 1st)
					2023y / February / 20d, // Family Day
					2023y / April / 7d, // Good Friday
					2023y / May / 22d, // Victoria Day
					2023y / July / 3d, // Canada Day (Saturday, July 1)
					2023y / August / 7d, // Civic Holiday
					2023y / September / 4d, // Labour Day
					2023y / October / 2d, // National Day for Truth and Reconciliation (Saturday, September 30)
					2023y / October / 9d, // Thanksgiving Day
					2023y / November / 13d, // Remembrance Day (Saturday, November 11)
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				// member advisory https://api.tmxwebstore.com/commerce/product/docs/view/649/debt-holiday-schedule-for-2024.pdf
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Year's Day
					2024y / February / 19d, // Family Day
					2024y / March / 29d, // Good Friday
					2024y / May / 20d, // Victoria Day
					2024y / July / 1d, // Canada Day
					2024y / August / 5d, // Civic Holiday
					2024y / September / 2d, // Labour Day
					2024y / September / 30d, // National Day for Truth and Reconciliation
					2024y / October / 14d, // Thanksgiving Day
					2024y / November / 11d, // Remembrance Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				// https://iiac.ca/wp-content/uploads/2024/11/Debt-Holiday-Schedule-for-2025.pdf
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Year's Day
					2025y / February / 17d, // Family Day
					2025y / April / 18d, // Good Friday
					2025y / May / 19d, // Victoria Day
					2025y / July / 1d, // Canada Day
					2025y / August / 4d, // Civic Holiday
					2025y / September / 1d, // Labour Day
					2025y / September / 30d, // National Day for Truth and Reconciliation
					2025y / October / 13d, // Thanksgiving Day
					2025y / November / 11d, // Remembrance Day
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				// published by CFFiM: https://cffim-fcmfi.ca/wp-content/uploads/2025/11/2026-Schedule-of-Recommended-Domestic-Bond-and-Money-Market-Closures.pdf
				// (also https://api.tmxwebstore.com/commerce/product/docs/view/738/debt-holiday-schedule-for-2026.pdf, retrieved on December 20, 2026)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // New Year's Day
					2026y / February / 16d, // Family Day
					2026y / April / 3d, // Good Friday
					2026y / May / 18d, // Victoria Day
					2026y / July / 1d, // Canada Day
					2026y / August / 3d, // Civic Holiday
					2026y / September / 7d, // Labour Day
					2026y / September / 30d, // National Day for Truth and Reconciliation
					2026y / October / 12d, // Thanksgiving Day
					2026y / November / 11d, // Remembrance Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (Saturday, December 26)
				};

				// no 2027 schedule has been published yet (checked on December 20, 2026)


				static auto _make_known_schedule_0() -> schedule // before National Day for Truth and Reconciliation
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021a,
					}); // 2022 to 2026 are not here, as their lists are by the new rule
				}

				static auto _make_known_schedule_1() -> schedule // after National Day for Truth and Reconciliation
				{
					return make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021b, _2022, _2023, _2024, _2025, _2026,
					});
				}

				// the same rule gives every published year from 2012 to 2026
				static auto _make_generated_schedule(util::years_period period, bool with_NDTR) -> schedule
				{
					constexpr auto FamilyDay = weekday_indexed_holiday{ February / Monday[3] }; // as in Ontario
					constexpr auto CivicHoliday = weekday_indexed_holiday{ August / Monday[1] }; // not a holiday by law in Ontario

					auto rules = annual_holiday_storage{
						&NewYearsDay,
						&FamilyDay,
						&GoodFriday,
						&_VictoriaDay,
						&_CanadaDay,
						&CivicHoliday,
						&_LabourDay,
						&_ThanksgivingDay,
						&_RemembranceDay,
						&ChristmasDay,
						&BoxingDay
					}; // no Easter Monday
					if (with_NDTR)
						rules.push_back(&_NDTR);

					const auto s = make_holiday_schedule(period, rules);

					// a holiday on a weekend moves to the following business day
					// (e.g. Remembrance Day on Monday, November 13, 2017, Christmas Day and Boxing Day on December 27 and 28, 2021)
					auto cal = calendar{
						SaturdaySundayWeekend,
						s
					};
					cal.substitute(Following);

					return cal.get_schedule();
				}

				static auto _make_generated_schedule_0() -> schedule // before National Day for Truth and Reconciliation
				{
					return _make_generated_schedule(util::years_period{ 2022y, Epoch.get_until().year() }, false);
				}

				static auto _make_generated_schedule_1() -> schedule // after National Day for Truth and Reconciliation
				{
					return _make_generated_schedule(util::years_period{ 2027y, Epoch.get_until().year() }, true);
				}

			}



			// the IIAC (from 2026 CFFiM) recommended closings of the domestic bond and money markets (see CATO above), from 2012
			auto make_CATO_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					CATO::_make_known_schedule_0() +
					CATO::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					CATO::_make_known_schedule_1() +
					CATO::_make_generated_schedule_1()
				};

				// we do not know when each annual schedule was first published (each one seems to come out in November of the year before),
				// but as long as it is the same as the generated one this does not need a separate version
				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },

					{ 2021y / June / 25d, std::move(cal1) },
					// IIAC member advisory "Recommended Close of the Domestic Bond & Money Markets September 30, 2021 - 'National Day for Truth and Reconciliation'", June 25, 2021
					// (https://iiac.ca/wp-content/uploads/IIAC-Member-Advisory-September-30th-Holiday-Final.pdf,
					// https://web.archive.org/web/20210703142756/https://iiac.ca/wp-content/uploads/IIAC-Member-Advisory-September-30th-Holiday-Final.pdf)
				};
			}

		}

	}

}
