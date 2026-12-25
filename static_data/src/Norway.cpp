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

		using gregorian::static_data::_make_known_schedule;
		using gregorian::static_data::Epoch;


		namespace Norway
		{

			namespace Norges_Bank // Norges Bank's settlement days
			{

				// from Norges Bank, "Settlement days" (https://www.norges-bank.no/en/topics/Norges-Banks-settlement-system/Settlement-days/, edited on November 18, 2026,
				// retrieved on December 24, 2026; in Norwegian https://www.norges-bank.no/tema/Norges-Banks-oppgjorssystem/Oppgjorsdager/):
				// "NBO is closed on Saturdays and Sundays and on the following public holidays", a list for each year - the public holidays of Norway (Europe/Oslo in calendar_static-data) and Christmas Eve
				// (julaften), but not New Year's Eve (nyttårsaften), on which NBO is open
				// (NBO is Norges Bank's settlement system; the banks' own list of Norwegian banking days, e.g. as used by Nord Pool, has the same days)
				//
				// Nowa is published "on all Norwegian banking days" (Norges Bank, "Principles for calculating and publishing Nowa", in force from January 1, 2020,
				// https://www.norges-bank.no/globalassets/upload/markeder/nowa/nowa_principles_for-_calculating.pdf)
				//
				// the lists name only some of the holidays on a weekend (e.g. 17 May 2026, a Sunday, but not Easter Day or Whit Sunday), so the ones not named
				// are added as generated (no source), as we keep the holidays on weekend days (see substitute and add_substitutes in calendar.h);
				// the page has one or two years at a time, earlier years are in the Wayback Machine (captures from 2019, with pages for 2018, 2019 and 2020 -
				// to read: the Wayback Machine was mostly unavailable on December 24, 2026), so 2012 to 2025 are from the rules, with no currently known source

				const auto _FirstOfMay = named_holiday{ May / 1d }; // 1. mai (offentlig høgtidsdag)
				const auto _ConstitutionDay = named_holiday{ May / 17d }; // 17. mai (offentlig høgtidsdag, grunnlovsdagen)

				// the rules of Europe/Oslo in calendar_static-data (see there for the law, and for the date of Easter in it) and Christmas Eve
				static auto _make_generated_schedule(util::years_period period) -> schedule
				{
					const auto rules = annual_holiday_storage{
						&NewYearsDay, // nyttårsdag
						&MaundyThursday, // skjærtorsdag
						&GoodFriday, // langfredag
						&EasterSunday, // første påskedag
						&EasterMonday, // annen påskedag
						&_FirstOfMay,
						&_ConstitutionDay,
						&AscensionDay, // Kristi Himmelfartsdag
						&WhitSunday, // første pinsedag
						&WhitMonday, // annen pinsedag
						&ChristmasEve, // julaften
						&ChristmasDay, // første juledag
						&BoxingDay // annen juledag
					};

					return make_holiday_schedule(period, rules);
				}


				// 2012: no currently known source - the dates from the rules (the same as generated)
				const auto _2012 = schedule::dates
				{
					2012y / January / 1d, // nyttårsdag
					2012y / April / 5d, // skjærtorsdag
					2012y / April / 6d, // langfredag
					2012y / April / 8d, // første påskedag
					2012y / April / 9d, // annen påskedag
					2012y / May / 1d, // 1. mai
					2012y / May / 17d, // 17. mai and Kristi Himmelfartsdag
					2012y / May / 27d, // første pinsedag
					2012y / May / 28d, // annen pinsedag
					2012y / December / 24d, // julaften
					2012y / December / 25d, // første juledag
					2012y / December / 26d, // annen juledag
				};

				// 2013: no currently known source - the dates from the rules (the same as generated)
				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // nyttårsdag
					2013y / March / 28d, // skjærtorsdag
					2013y / March / 29d, // langfredag
					2013y / March / 31d, // første påskedag
					2013y / April / 1d, // annen påskedag
					2013y / May / 1d, // 1. mai
					2013y / May / 9d, // Kristi Himmelfartsdag
					2013y / May / 17d, // 17. mai
					2013y / May / 19d, // første pinsedag
					2013y / May / 20d, // annen pinsedag
					2013y / December / 24d, // julaften
					2013y / December / 25d, // første juledag
					2013y / December / 26d, // annen juledag
				};

				// 2014: no currently known source - the dates from the rules (the same as generated)
				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // nyttårsdag
					2014y / April / 17d, // skjærtorsdag
					2014y / April / 18d, // langfredag
					2014y / April / 20d, // første påskedag
					2014y / April / 21d, // annen påskedag
					2014y / May / 1d, // 1. mai
					2014y / May / 17d, // 17. mai
					2014y / May / 29d, // Kristi Himmelfartsdag
					2014y / June / 8d, // første pinsedag
					2014y / June / 9d, // annen pinsedag
					2014y / December / 24d, // julaften
					2014y / December / 25d, // første juledag
					2014y / December / 26d, // annen juledag
				};

				// 2015: no currently known source - the dates from the rules (the same as generated)
				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // nyttårsdag
					2015y / April / 2d, // skjærtorsdag
					2015y / April / 3d, // langfredag
					2015y / April / 5d, // første påskedag
					2015y / April / 6d, // annen påskedag
					2015y / May / 1d, // 1. mai
					2015y / May / 14d, // Kristi Himmelfartsdag
					2015y / May / 17d, // 17. mai
					2015y / May / 24d, // første pinsedag
					2015y / May / 25d, // annen pinsedag
					2015y / December / 24d, // julaften
					2015y / December / 25d, // første juledag
					2015y / December / 26d, // annen juledag
				};

				// 2016: no currently known source - the dates from the rules (the same as generated)
				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // nyttårsdag
					2016y / March / 24d, // skjærtorsdag
					2016y / March / 25d, // langfredag
					2016y / March / 27d, // første påskedag
					2016y / March / 28d, // annen påskedag
					2016y / May / 1d, // 1. mai
					2016y / May / 5d, // Kristi Himmelfartsdag
					2016y / May / 15d, // første pinsedag
					2016y / May / 16d, // annen pinsedag
					2016y / May / 17d, // 17. mai
					2016y / December / 24d, // julaften
					2016y / December / 25d, // første juledag
					2016y / December / 26d, // annen juledag
				};

				// 2017: no currently known source - the dates from the rules (the same as generated)
				const auto _2017 = schedule::dates
				{
					2017y / January / 1d, // nyttårsdag
					2017y / April / 13d, // skjærtorsdag
					2017y / April / 14d, // langfredag
					2017y / April / 16d, // første påskedag
					2017y / April / 17d, // annen påskedag
					2017y / May / 1d, // 1. mai
					2017y / May / 17d, // 17. mai
					2017y / May / 25d, // Kristi Himmelfartsdag
					2017y / June / 4d, // første pinsedag
					2017y / June / 5d, // annen pinsedag
					2017y / December / 24d, // julaften
					2017y / December / 25d, // første juledag
					2017y / December / 26d, // annen juledag
				};

				// 2018: no currently known source - the dates from the rules (the same as generated)
				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // nyttårsdag
					2018y / March / 29d, // skjærtorsdag
					2018y / March / 30d, // langfredag
					2018y / April / 1d, // første påskedag
					2018y / April / 2d, // annen påskedag
					2018y / May / 1d, // 1. mai
					2018y / May / 10d, // Kristi Himmelfartsdag
					2018y / May / 17d, // 17. mai
					2018y / May / 20d, // første pinsedag
					2018y / May / 21d, // annen pinsedag
					2018y / December / 24d, // julaften
					2018y / December / 25d, // første juledag
					2018y / December / 26d, // annen juledag
				};

				// 2019: no currently known source - the dates from the rules (the same as generated)
				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // nyttårsdag
					2019y / April / 18d, // skjærtorsdag
					2019y / April / 19d, // langfredag
					2019y / April / 21d, // første påskedag
					2019y / April / 22d, // annen påskedag
					2019y / May / 1d, // 1. mai
					2019y / May / 17d, // 17. mai
					2019y / May / 30d, // Kristi Himmelfartsdag
					2019y / June / 9d, // første pinsedag
					2019y / June / 10d, // annen pinsedag
					2019y / December / 24d, // julaften
					2019y / December / 25d, // første juledag
					2019y / December / 26d, // annen juledag
				};

				// 2020: no currently known source - the dates from the rules (the same as generated)
				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // nyttårsdag
					2020y / April / 9d, // skjærtorsdag
					2020y / April / 10d, // langfredag
					2020y / April / 12d, // første påskedag
					2020y / April / 13d, // annen påskedag
					2020y / May / 1d, // 1. mai
					2020y / May / 17d, // 17. mai
					2020y / May / 21d, // Kristi Himmelfartsdag
					2020y / May / 31d, // første pinsedag
					2020y / June / 1d, // annen pinsedag
					2020y / December / 24d, // julaften
					2020y / December / 25d, // første juledag
					2020y / December / 26d, // annen juledag
				};

				// 2021: no currently known source - the dates from the rules (the same as generated)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // nyttårsdag
					2021y / April / 1d, // skjærtorsdag
					2021y / April / 2d, // langfredag
					2021y / April / 4d, // første påskedag
					2021y / April / 5d, // annen påskedag
					2021y / May / 1d, // 1. mai
					2021y / May / 13d, // Kristi Himmelfartsdag
					2021y / May / 17d, // 17. mai
					2021y / May / 23d, // første pinsedag
					2021y / May / 24d, // annen pinsedag
					2021y / December / 24d, // julaften
					2021y / December / 25d, // første juledag
					2021y / December / 26d, // annen juledag
				};

				// 2022: no currently known source - the dates from the rules (the same as generated)
				const auto _2022 = schedule::dates
				{
					2022y / January / 1d, // nyttårsdag
					2022y / April / 14d, // skjærtorsdag
					2022y / April / 15d, // langfredag
					2022y / April / 17d, // første påskedag
					2022y / April / 18d, // annen påskedag
					2022y / May / 1d, // 1. mai
					2022y / May / 17d, // 17. mai
					2022y / May / 26d, // Kristi Himmelfartsdag
					2022y / June / 5d, // første pinsedag
					2022y / June / 6d, // annen pinsedag
					2022y / December / 24d, // julaften
					2022y / December / 25d, // første juledag
					2022y / December / 26d, // annen juledag
				};

				// 2023: no currently known source - the dates from the rules (the same as generated)
				const auto _2023 = schedule::dates
				{
					2023y / January / 1d, // nyttårsdag
					2023y / April / 6d, // skjærtorsdag
					2023y / April / 7d, // langfredag
					2023y / April / 9d, // første påskedag
					2023y / April / 10d, // annen påskedag
					2023y / May / 1d, // 1. mai
					2023y / May / 17d, // 17. mai
					2023y / May / 18d, // Kristi Himmelfartsdag
					2023y / May / 28d, // første pinsedag
					2023y / May / 29d, // annen pinsedag
					2023y / December / 24d, // julaften
					2023y / December / 25d, // første juledag
					2023y / December / 26d, // annen juledag
				};

				// 2024: no currently known source - the dates from the rules (the same as generated)
				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // nyttårsdag
					2024y / March / 28d, // skjærtorsdag
					2024y / March / 29d, // langfredag
					2024y / March / 31d, // første påskedag
					2024y / April / 1d, // annen påskedag
					2024y / May / 1d, // 1. mai
					2024y / May / 9d, // Kristi Himmelfartsdag
					2024y / May / 17d, // 17. mai
					2024y / May / 19d, // første pinsedag
					2024y / May / 20d, // annen pinsedag
					2024y / December / 24d, // julaften
					2024y / December / 25d, // første juledag
					2024y / December / 26d, // annen juledag
				};

				// 2025: no currently known source - the dates from the rules (the same as generated)
				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // nyttårsdag
					2025y / April / 17d, // skjærtorsdag
					2025y / April / 18d, // langfredag
					2025y / April / 20d, // første påskedag
					2025y / April / 21d, // annen påskedag
					2025y / May / 1d, // 1. mai
					2025y / May / 17d, // 17. mai
					2025y / May / 29d, // Kristi Himmelfartsdag
					2025y / June / 8d, // første pinsedag
					2025y / June / 9d, // annen pinsedag
					2025y / December / 24d, // julaften
					2025y / December / 25d, // første juledag
					2025y / December / 26d, // annen juledag
				};

				// 2026: from the Settlement days page (edited on November 18, 2026); the Sundays which are holidays by law but not in the list are added as generated (no source)
				const auto _2026 = schedule::dates
				{
					2026y / January / 1d, // nyttårsdag
					2026y / April / 2d, // skjærtorsdag
					2026y / April / 3d, // langfredag
					2026y / April / 5d, // første påskedag - not in the list (no source), as generated
					2026y / April / 6d, // annen påskedag
					2026y / May / 1d, // 1. mai
					2026y / May / 14d, // Kristi Himmelfartsdag
					2026y / May / 17d, // 17. mai
					2026y / May / 24d, // første pinsedag - not in the list (no source), as generated
					2026y / May / 25d, // annen pinsedag
					2026y / December / 24d, // julaften
					2026y / December / 25d, // første juledag
					2026y / December / 26d, // annen juledag
				};

				// 2027: from the Settlement days page (edited on November 18, 2026); the Sundays which are holidays by law but not in the list are added as generated (no source)
				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // nyttårsdag
					2027y / March / 25d, // skjærtorsdag
					2027y / March / 26d, // langfredag
					2027y / March / 28d, // første påskedag - not in the list (no source), as generated
					2027y / March / 29d, // annen påskedag
					2027y / May / 1d, // 1. mai
					2027y / May / 6d, // Kristi Himmelfartsdag
					2027y / May / 16d, // første pinsedag - not in the list (no source), as generated
					2027y / May / 17d, // 17. mai and annen pinsedag
					2027y / December / 24d, // julaften
					2027y / December / 25d, // første juledag
					2027y / December / 26d, // annen juledag
				};


				static auto _make_known_schedule_1() -> schedule // the Settlement days page of November 18, 2026
				{
					return _make_known_schedule({
						_2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019, _2020, _2021, _2022, _2023, _2024, _2025, _2026, _2027,
					});
				}

			}



			// Norges Bank's settlement days (see Norges_Bank above), from 2012
			// (with the rules of Europe/Oslo in calendar_static-data, so a new version there would need a new version here too)
			auto make_Norges_Bank_calendar_versions() -> _calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					Norges_Bank::_make_generated_schedule(util::years_period{ Epoch.get_from().year(), Epoch.get_until().year() })
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					Norges_Bank::_make_known_schedule_1() +
					Norges_Bank::_make_generated_schedule(util::years_period{ 2028y, Epoch.get_until().year() })
				};

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - the Settlement days page with 2026 and 2027, edited on November 18, 2026 (the same as the generated dates, so the registry keeps 0 only)
				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2026y / November / 18d, std::move(cal1) },
				};
			}

		}

	}

}
