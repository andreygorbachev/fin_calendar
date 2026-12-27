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


		namespace New_Zealand
		{

			// New Zealand Business Day (NZBD) - a market convention of the New Zealand Financial Markets Association (NZFMA):
			// "New Zealand Business Day" Guidance (28 April 2025, effective from 6 October 2025) -
			// https://www.nzfma.org/files/market-conventions/NZFMA-New-Zealand-Business-Day-Guidance---28-Apr-2025.pdf
			// at the moment its non-business days are the national public holidays (the regional anniversary days are business days),
			// so it is a copy of Pacific/New_Zealand in calendar_static-data - but only from the day the NZFMA adopted it, as there was no such convention before
			// (a "New Zealand Business Day" can also be changed by a Market Notice of the NZFMA - if there is one, this calendar will need its own dates)
			auto make_NZBD_calendar_versions() -> calendar_versions
			{
				constexpr auto adopted = 2025y / April / 28d;

				auto result = calendar_versions{
					{ adopted, gregorian::static_data::locate_calendar("Pacific/New_Zealand", adopted) }
				};
				for (const auto& [date, cal] : gregorian::static_data::_locate_calendar_versions("Pacific/New_Zealand"))
					if (date > adopted)
						result.emplace(date, cal);

				return result;
			}


			// NZ/OCR (this is not an FpML code, see static_data.h) - the days on which the OCR Compound Index is published by the New Zealand Financial Benchmark Facility (NZFBF)
			// (the OCR itself is set by the Reserve Bank of New Zealand; this is the calendar of the index, which uses the OCR for each of its business days)
			// it follows the NZFMA's list of public holidays on which no reference rates are published (https://www.nzdata.org/calendar/default.aspx):
			// "Where these public holidays occur on a standard business day (Monday to Friday), no contributions are made to NZdata reference rate pages,
			// and therefore no reference rates are published."
			// ToDo: the known part before 2021 is to be researched - the index was first published on 1 December 2020 (see _1999 to _2020 below)
			//
			// the NZFMA adopted the New Zealand Business Day (NZBD) on 28 April 2025 (see above), effective from 6 October 2025 -
			// "Interest Rate Derivative Conventions" (October 2025), https://www.nzfma.org/files/market-conventions/NZFMA---Interest-Rate-Derivative-Conventions---Oct-2025.pdf:
			// "A good business day in New Zealand is defined in the NZFMA New Zealand Business Day Guidance (effective 6 October 2025) as any day on which
			// commercial banks in New Zealand are open for general business (including dealings in foreign exchange and foreign currency deposits), not being
			// a Saturday, a Sunday, a New Zealand "public holiday", as defined in section 44(1)(a)-(j) of the Holidays Act 2003, or a day which is not a
			// "New Zealand Business Day" according to a Market Notice issued by NZFMA (or its successor)."
			// so Wellington and Auckland Anniversary Days (section 44(1)(k)) are on the list before the change (the first ones affected are in 2026),
			// but not after (the version is keyed on the NZFMA's decision, as for Pacific/New_Zealand in calendar_static-data)

			// (Wellington and Auckland Anniversary Days as in calendar_static-data)
			constexpr auto _WellingtonActualDay = named_holiday{ January / 22d };
			constexpr auto _WellingtonFrom = offset_holiday{ &_WellingtonActualDay, days{ -3 } };
			constexpr auto _WellingtonAnniversaryDay = weekday_on_or_after_holiday{ &_WellingtonFrom, Monday }; // "observed on the Monday nearest to the actual day"

			constexpr auto _AucklandActualDay = named_holiday{ January / 29d };
			constexpr auto _AucklandFrom = offset_holiday{ &_AucklandActualDay, days{ -3 } };
			constexpr auto _AucklandAnniversaryDay = weekday_on_or_after_holiday{ &_AucklandFrom, Monday }; // "observed on the Monday nearest to the actual day"


			namespace OCR
			{

				// the announcements (numbered in their order, 0 is before any of them, see static_data.h):
				// 1 - Queen Elizabeth II Memorial Day (_2022b), a one-off public holiday - announced on 12 September 2022 (as for Pacific/New_Zealand in calendar_static-data)
				// 2 - the New Zealand Business Day, a new rule without Wellington and Auckland Anniversary Days (_2026b), effective from 6 October 2025 - adopted by the NZFMA on 28 April 2025 (see above)

				// 1999 to 2020, the history calculated before the index was first published on 1 December 2020
				// ToDo: these dates are to be checked and their source is to be found (asked the NZFBF on 18 December 2026) - for now they are the weekdays
				// missing from the published OCR Compound Index history (https://www.nzdata.org/NZOCRCompoundIndex/NZOCRCompoundIndex.xlsx, as of 17 December 2026),
				// which are the national public holidays falling on weekdays (with the names as for Pacific/New_Zealand in calendar_static-data); unlike 2021 to 2025,
				// Wellington and Auckland Anniversary Days are in the history, so they are not here
				// (the history starts on 17 March 1999, so the dates before it are as for Pacific/New_Zealand in calendar_static-data)
				const auto _1999 = schedule::dates
				{
					1999y / January / 1d, // New Year's Day - before the history starts on 17 March 1999, as Pacific/New_Zealand in calendar_static-data
					1999y / January / 4d, // Day after New Year's Day (Saturday 2 January, moved to Monday) - before the history starts on 17 March 1999, as Pacific/New_Zealand in calendar_static-data
					1999y / April / 2d, // Good Friday
					1999y / April / 5d, // Easter Monday
					1999y / June / 7d, // Queen's Birthday
					1999y / October / 25d, // Labour Day
					1999y / December / 27d, // Christmas Day (Saturday 25 December, moved to Monday)
					1999y / December / 28d, // Boxing Day (Sunday 26 December, moved to Tuesday)
				};

				const auto _2000 = schedule::dates
				{
					2000y / January / 3d, // New Year's Day (Saturday 1 January, moved to Monday)
					2000y / January / 4d, // Day after New Year's Day (Sunday 2 January, moved to Tuesday)
					2000y / April / 21d, // Good Friday
					2000y / April / 24d, // Easter Monday
					2000y / April / 25d, // ANZAC Day
					2000y / June / 5d, // Queen's Birthday
					2000y / October / 23d, // Labour Day
					2000y / December / 25d, // Christmas Day
					2000y / December / 26d, // Boxing Day
				};

				const auto _2001 = schedule::dates
				{
					2001y / January / 1d, // New Year's Day
					2001y / January / 2d, // Day after New Year's Day
					2001y / February / 6d, // Waitangi Day
					2001y / April / 13d, // Good Friday
					2001y / April / 16d, // Easter Monday
					2001y / April / 25d, // ANZAC Day
					2001y / June / 4d, // Queen's Birthday
					2001y / October / 22d, // Labour Day
					2001y / December / 25d, // Christmas Day
					2001y / December / 26d, // Boxing Day
				};

				const auto _2002 = schedule::dates
				{
					2002y / January / 1d, // New Year's Day
					2002y / January / 2d, // Day after New Year's Day
					2002y / February / 6d, // Waitangi Day
					2002y / March / 29d, // Good Friday
					2002y / April / 1d, // Easter Monday
					2002y / April / 25d, // ANZAC Day
					2002y / June / 3d, // Queen's Birthday
					2002y / October / 28d, // Labour Day
					2002y / December / 25d, // Christmas Day
					2002y / December / 26d, // Boxing Day
				};

				const auto _2003 = schedule::dates
				{
					2003y / January / 1d, // New Year's Day
					2003y / January / 2d, // Day after New Year's Day
					2003y / February / 6d, // Waitangi Day
					2003y / April / 18d, // Good Friday
					2003y / April / 21d, // Easter Monday
					2003y / April / 25d, // ANZAC Day
					2003y / June / 2d, // Queen's Birthday
					2003y / October / 27d, // Labour Day
					2003y / December / 25d, // Christmas Day
					2003y / December / 26d, // Boxing Day
				};

				const auto _2004 = schedule::dates
				{
					2004y / January / 1d, // New Year's Day
					2004y / January / 2d, // Day after New Year's Day
					2004y / February / 6d, // Waitangi Day
					2004y / April / 9d, // Good Friday
					2004y / April / 12d, // Easter Monday
					2004y / June / 7d, // Queen's Birthday
					2004y / October / 25d, // Labour Day
					2004y / December / 27d, // Christmas Day (Saturday 25 December, moved to Monday)
					2004y / December / 28d, // Boxing Day (Sunday 26 December, moved to Tuesday)
				};

				const auto _2005 = schedule::dates
				{
					2005y / January / 3d, // New Year's Day (Saturday 1 January, moved to Monday)
					2005y / January / 4d, // Day after New Year's Day (Sunday 2 January, moved to Tuesday)
					2005y / March / 25d, // Good Friday
					2005y / March / 28d, // Easter Monday
					2005y / April / 25d, // ANZAC Day
					2005y / June / 6d, // Queen's Birthday
					2005y / October / 24d, // Labour Day
					2005y / December / 26d, // Boxing Day
					2005y / December / 27d, // Christmas Day (Sunday 25 December, moved to Tuesday)
				};

				const auto _2006 = schedule::dates
				{
					2006y / January / 2d, // Day after New Year's Day
					2006y / January / 3d, // New Year's Day (Sunday 1 January, moved to Tuesday)
					2006y / February / 6d, // Waitangi Day
					2006y / April / 14d, // Good Friday
					2006y / April / 17d, // Easter Monday
					2006y / April / 25d, // ANZAC Day
					2006y / June / 5d, // Queen's Birthday
					2006y / October / 23d, // Labour Day
					2006y / December / 25d, // Christmas Day
					2006y / December / 26d, // Boxing Day
				};

				const auto _2007 = schedule::dates
				{
					2007y / January / 1d, // New Year's Day
					2007y / January / 2d, // Day after New Year's Day
					2007y / February / 6d, // Waitangi Day
					2007y / April / 6d, // Good Friday
					2007y / April / 9d, // Easter Monday
					2007y / April / 25d, // ANZAC Day
					2007y / June / 4d, // Queen's Birthday
					2007y / October / 22d, // Labour Day
					2007y / December / 25d, // Christmas Day
					2007y / December / 26d, // Boxing Day
				};

				const auto _2008 = schedule::dates
				{
					2008y / January / 1d, // New Year's Day
					2008y / January / 2d, // Day after New Year's Day
					2008y / February / 6d, // Waitangi Day
					2008y / March / 21d, // Good Friday
					2008y / March / 24d, // Easter Monday
					2008y / April / 25d, // ANZAC Day
					2008y / June / 2d, // Queen's Birthday
					2008y / October / 27d, // Labour Day
					2008y / December / 25d, // Christmas Day
					2008y / December / 26d, // Boxing Day
				};

				const auto _2009 = schedule::dates
				{
					2009y / January / 1d, // New Year's Day
					2009y / January / 2d, // Day after New Year's Day
					2009y / February / 6d, // Waitangi Day
					2009y / April / 10d, // Good Friday
					2009y / April / 13d, // Easter Monday
					2009y / June / 1d, // Queen's Birthday
					2009y / October / 26d, // Labour Day
					2009y / December / 25d, // Christmas Day
					2009y / December / 28d, // Boxing Day (Saturday 26 December, moved to Monday)
				};

				const auto _2010 = schedule::dates
				{
					2010y / January / 1d, // New Year's Day
					2010y / January / 4d, // Day after New Year's Day ("Saturday 2 January or Monday 4 January" - Monday for those who do not work on Saturday)
					2010y / April / 2d, // Good Friday
					2010y / April / 5d, // Easter Monday
					2010y / June / 7d, // Queen's Birthday
					2010y / October / 25d, // Labour Day
					2010y / December / 27d, // Christmas Day ("Saturday 25 December or Monday 27 December" - Monday for those who do not work on Saturday)
					2010y / December / 28d, // Boxing Day ("Sunday 26 December or Tuesday 28 December" - Tuesday for those who do not work on Sunday)
				};

				const auto _2011 = schedule::dates
				{
					2011y / January / 3d, // New Year's Day ("Saturday 1 January or Monday 3 January" - Monday for those who do not work on Saturday)
					2011y / January / 4d, // Day after New Year's Day ("Sunday 2 January or Tuesday 4 January" - Tuesday for those who do not work on Sunday)
					2011y / April / 22d, // Good Friday
					2011y / April / 25d, // Easter Monday and ANZAC Day (the same day, so a single holiday - section 44(4))
					2011y / June / 6d, // Queen's Birthday
					2011y / October / 24d, // Labour Day
					2011y / December / 26d, // Boxing Day
					2011y / December / 27d, // Christmas Day ("Sunday 25 December or Tuesday 27 December" - Tuesday for those who do not work on Sunday)
				};

				const auto _2012 = schedule::dates
				{
					2012y / January / 2d, // Day after New Year's Day
					2012y / January / 3d, // New Year's Day ("Sunday 1 January or Tuesday 3 January" - Tuesday for those who do not work on Sunday)
					2012y / February / 6d, // Waitangi Day
					2012y / April / 6d, // Good Friday
					2012y / April / 9d, // Easter Monday
					2012y / April / 25d, // ANZAC Day
					2012y / June / 4d, // Queen's Birthday
					2012y / October / 22d, // Labour Day
					2012y / December / 25d, // Christmas Day
					2012y / December / 26d, // Boxing Day
				};

				const auto _2013 = schedule::dates
				{
					2013y / January / 1d, // New Year's Day
					2013y / January / 2d, // Day after New Year's Day
					2013y / February / 6d, // Waitangi Day
					2013y / March / 29d, // Good Friday
					2013y / April / 1d, // Easter Monday
					2013y / April / 25d, // ANZAC Day
					2013y / June / 3d, // Queen's Birthday
					2013y / October / 28d, // Labour Day
					2013y / December / 25d, // Christmas Day
					2013y / December / 26d, // Boxing Day
				};

				const auto _2014 = schedule::dates
				{
					2014y / January / 1d, // New Year's Day
					2014y / January / 2d, // Day after New Year's Day
					2014y / February / 6d, // Waitangi Day
					2014y / April / 18d, // Good Friday
					2014y / April / 21d, // Easter Monday
					2014y / April / 25d, // ANZAC Day
					2014y / June / 2d, // Queen's Birthday
					2014y / October / 27d, // Labour Day
					2014y / December / 25d, // Christmas Day
					2014y / December / 26d, // Boxing Day
				};

				const auto _2015 = schedule::dates
				{
					2015y / January / 1d, // New Year's Day
					2015y / January / 2d, // Day after New Year's Day
					2015y / February / 6d, // Waitangi Day
					2015y / April / 3d, // Good Friday
					2015y / April / 6d, // Easter Monday
					2015y / April / 27d, // ANZAC Day (25 April is on Saturday) - marked with "*" in the source (not explained there)
					2015y / June / 1d, // Queen's Birthday
					2015y / October / 26d, // Labour Day
					2015y / December / 25d, // Christmas Day
					2015y / December / 28d, // Boxing Day (26 December is on Saturday) - marked with "**" in the source (not explained there)
				};

				const auto _2016 = schedule::dates
				{
					2016y / January / 1d, // New Year's Day
					2016y / January / 4d, // Day after New Year's Day (2 January is on Saturday)
					2016y / February / 8d, // Waitangi Day (6 February is on Saturday) - marked with "*" in the source (not explained there)
					2016y / March / 25d, // Good Friday
					2016y / March / 28d, // Easter Monday
					2016y / April / 25d, // ANZAC Day
					2016y / June / 6d, // Queen's Birthday
					2016y / October / 24d, // Labour Day
					2016y / December / 26d, // Boxing Day
					2016y / December / 27d, // Christmas Day (25 December is on Sunday)
				};

				const auto _2017 = schedule::dates
				{
					2017y / January / 2d, // Day after New Year's Day
					2017y / January / 3d, // New Year's Day (1 January is on Sunday)
					2017y / February / 6d, // Waitangi Day
					2017y / April / 14d, // Good Friday
					2017y / April / 17d, // Easter Monday
					2017y / April / 25d, // ANZAC Day
					2017y / June / 5d, // Queen's Birthday
					2017y / October / 23d, // Labour Day
					2017y / December / 25d, // Christmas Day
					2017y / December / 26d, // Boxing Day
				};

				const auto _2018 = schedule::dates
				{
					2018y / January / 1d, // New Year's Day
					2018y / January / 2d, // Day after New Year's Day
					2018y / February / 6d, // Waitangi Day
					2018y / March / 30d, // Good Friday
					2018y / April / 2d, // Easter Monday
					2018y / April / 25d, // ANZAC Day
					2018y / June / 4d, // Queen's Birthday
					2018y / October / 22d, // Labour Day
					2018y / December / 25d, // Christmas Day
					2018y / December / 26d, // Boxing Day
				};

				const auto _2019 = schedule::dates
				{
					2019y / January / 1d, // New Year's Day
					2019y / January / 2d, // Day after New Year's Day
					2019y / February / 6d, // Waitangi Day
					2019y / April / 19d, // Good Friday
					2019y / April / 22d, // Easter Monday
					2019y / April / 25d, // ANZAC Day
					2019y / June / 3d, // Queen's Birthday
					2019y / October / 28d, // Labour Day
					2019y / December / 25d, // Christmas Day
					2019y / December / 26d, // Boxing Day
				};

				const auto _2020 = schedule::dates
				{
					2020y / January / 1d, // New Year's Day
					2020y / January / 2d, // Day after New Year's Day
					2020y / February / 6d, // Waitangi Day
					2020y / April / 10d, // Good Friday
					2020y / April / 13d, // Easter Monday
					2020y / April / 27d, // ANZAC Day (25 April is on Saturday)
					2020y / June / 1d, // Queen's Birthday
					2020y / October / 26d, // Labour Day
					2020y / December / 25d, // Christmas Day
					2020y / December / 28d, // Boxing Day (26 December is on Saturday)
				};

				// _2021 - 2021, from the NZFBF's list of holiday dates (linked from https://www.nzfbf.co.nz/holidays as "A comprehensive list of holiday dates, both actual and observed,
				// for the years 2021 through to 2052"), as archived by the Internet Archive -
				// https://web.archive.org/web/20220120202914/https://www.nzfbf.co.nz/files/nz-holidays-2021-2052.xlsx (20 January 2022)
				// (the file was created on 18 November 2020 and last modified on 12 July 2021, according to its properties; all its archived versions,
				// up to https://web.archive.org/web/20260205041218/https://www.nzfbf.co.nz/files/nz-holidays-2021-2052.xlsx, 5 February 2026, are the same;
				// it has the same dates as the NZFMA's lists for 2022 to 2025 (see below), and it has Wellington and Auckland Anniversary Days in all the years)
				const auto _2021 = schedule::dates
				{
					2021y / January / 1d, // New Years Day
					2021y / January / 4d, // Day After New Years Day (actual date 2 January 2021)
					2021y / January / 25d, // Wellington Anniversary (actual date 22 January 2021)
					2021y / February / 1d, // Auckland Anniversary (actual date 29 January 2021)
					2021y / February / 8d, // Waitangi Day (actual date 6 February 2021)
					2021y / April / 2d, // Good Friday
					2021y / April / 5d, // Easter Monday
					2021y / April / 26d, // ANZAC Day (actual date 25 April 2021)
					2021y / June / 7d, // Queens Birthday
					2021y / October / 25d, // Labour Day
					2021y / December / 27d, // Christmas Day (actual date 25 December 2021)
					2021y / December / 28d, // Boxing Day (actual date 26 December 2021)
				};

				// _2022a - 2022 before Queen Elizabeth II Memorial Day, from the NZFMA's list of public holidays, as archived by the Internet Archive (the same as the NZFBF's list, see _2021)
				// (the list holds the holidays of the following 12 months, so a year comes from more than 1 version of the page):
				// - https://web.archive.org/web/20211026083446/https://www.nzdata.org/calendar/default.aspx (26 October 2021) - up to 24 October 2022
				// - https://web.archive.org/web/20220630165417/https://www.nzdata.org/calendar/default.aspx (30 June 2022) - from 24 October 2022
				const auto _2022a = schedule::dates
				{
					2022y / January / 3d, // New Years Day (actual date 1 January 2022)
					2022y / January / 4d, // Day After New Years Day (actual date 2 January 2022)
					2022y / January / 24d, // Wellington Anniversary (actual date 22 January 2022)
					2022y / January / 31d, // Auckland Anniversary (actual date 29 January 2022)
					2022y / February / 7d, // Waitangi Day (actual date 6 February 2022)
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // ANZAC Day
					2022y / June / 6d, // Queens Birthday
					2022y / June / 24d, // Matariki
					2022y / October / 24d, // Labour Day
					2022y / December / 26d, // Christmas Day (actual date 25 December 2022)
					2022y / December / 27d, // Boxing Day (actual date 26 December 2022)
				};

				// 2022 after Queen Elizabeth II Memorial Day (announced on 12 September 2022, see Pacific/New_Zealand in calendar_static-data above)
				// (there is no archived version of the NZFMA's list with it), from ISDA's guidance (21 September 2022) -
				// https://www.isda.org/a/d03gE/ISDA-New-Zealand-Queen-Elizabeth-II-Memorial-Day-2022-Rates.pdf:
				// "New Zealand Financial Markets Association has announced that consistent with other public holidays it will not be publishing
				// the Bank Bill Benchmark Rate (BKBM) on September 26, 2022."
				const auto _2022b = schedule::dates
				{
					2022y / January / 3d, // New Years Day (actual date 1 January 2022)
					2022y / January / 4d, // Day After New Years Day (actual date 2 January 2022)
					2022y / January / 24d, // Wellington Anniversary (actual date 22 January 2022)
					2022y / January / 31d, // Auckland Anniversary (actual date 29 January 2022)
					2022y / February / 7d, // Waitangi Day (actual date 6 February 2022)
					2022y / April / 15d, // Good Friday
					2022y / April / 18d, // Easter Monday
					2022y / April / 25d, // ANZAC Day
					2022y / June / 6d, // Queens Birthday
					2022y / June / 24d, // Matariki
					2022y / September / 26d, // Queen Elizabeth II Memorial Day
					2022y / October / 24d, // Labour Day
					2022y / December / 26d, // Christmas Day (actual date 25 December 2022)
					2022y / December / 27d, // Boxing Day (actual date 26 December 2022)
				};

				// 2023 to 2025, from the NZFMA's list of public holidays, as archived by the Internet Archive (the same as the NZFBF's list, see _2021)
				// (the list holds the holidays of the following 12 months, so a year comes from more than 1 version of the page):
				// - https://web.archive.org/web/20220630165417/https://www.nzdata.org/calendar/default.aspx (30 June 2022) - up to 5 June 2023
				// - https://web.archive.org/web/20230329195531/https://www.nzdata.org/calendar/default.aspx (29 March 2023) - from 7 April 2023 to 29 March 2024
				// - https://web.archive.org/web/20231209044832/https://www.nzdata.org/calendar/default.aspx (9 December 2023) - up to 28 October 2024
				// - https://web.archive.org/web/20240620114314/https://www.nzdata.org/calendar/default.aspx (20 June 2024) - from 28 June 2024 to 20 June 2025
				// - https://web.archive.org/web/20250212232232/https://www.nzdata.org/calendar/default.aspx (12 February 2025) - from 27 October 2025
				//   (as all the later lists up to https://web.archive.org/web/20250917205828/https://www.nzdata.org/calendar/default.aspx, 17 September 2025)
				const auto _2023 = schedule::dates
				{
					2023y / January / 2d, // New Years Day (actual date 1 January 2023)
					2023y / January / 3d, // Day After New Years Day (actual date 2 January 2023)
					2023y / January / 23d, // Wellington Anniversary (actual date 22 January 2023)
					2023y / January / 30d, // Auckland Anniversary (actual date 29 January 2023)
					2023y / February / 6d, // Waitangi Day
					2023y / April / 7d, // Good Friday
					2023y / April / 10d, // Easter Monday
					2023y / April / 25d, // ANZAC Day
					2023y / June / 5d, // Queens Birthday
					2023y / July / 14d, // Matariki
					2023y / October / 23d, // Labour Day
					2023y / December / 25d, // Christmas Day
					2023y / December / 26d, // Boxing Day
				};

				const auto _2024 = schedule::dates
				{
					2024y / January / 1d, // New Years Day
					2024y / January / 2d, // Day After New Years Day
					2024y / January / 22d, // Wellington Anniversary
					2024y / January / 29d, // Auckland Anniversary
					2024y / February / 6d, // Waitangi Day
					2024y / March / 29d, // Good Friday
					2024y / April / 1d, // Easter Monday
					2024y / April / 25d, // ANZAC Day
					2024y / June / 3d, // King's Birthday
					2024y / June / 28d, // Matariki
					2024y / October / 28d, // Labour Day
					2024y / December / 25d, // Christmas Day
					2024y / December / 26d, // Boxing Day
				};

				const auto _2025 = schedule::dates
				{
					2025y / January / 1d, // New Years Day
					2025y / January / 2d, // Day After New Years Day
					2025y / January / 20d, // Wellington Anniversary (actual date 22 January 2025)
					2025y / January / 27d, // Auckland Anniversary (actual date 29 January 2025)
					2025y / February / 6d, // Waitangi Day
					2025y / April / 18d, // Good Friday
					2025y / April / 21d, // Easter Monday
					2025y / April / 25d, // ANZAC Day
					2025y / June / 2d, // King's Birthday
					2025y / June / 20d, // Matariki
					2025y / October / 27d, // Labour Day
					2025y / December / 25d, // Christmas Day
					2025y / December / 26d, // Boxing Day
				};

				// 2026 to 2052 before the NZBD (with Wellington and Auckland Anniversary Days), from the NZFBF's list of holiday dates (as for _2021, see above)
				const auto _2026a = schedule::dates
				{
					2026y / January / 1d, // New Years Day
					2026y / January / 2d, // Day After New Years Day
					2026y / January / 19d, // Wellington Anniversary (actual date 22 January 2026)
					2026y / January / 26d, // Auckland Anniversary (actual date 29 January 2026)
					2026y / February / 6d, // Waitangi Day
					2026y / April / 3d, // Good Friday
					2026y / April / 6d, // Easter Monday
					2026y / April / 27d, // ANZAC Day (actual date 25 April 2026)
					2026y / June / 1d, // Queens Birthday
					2026y / July / 10d, // Matariki
					2026y / October / 26d, // Labour Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (actual date 26 December 2026)
				};

				const auto _2027 = schedule::dates
				{
					2027y / January / 1d, // New Years Day
					2027y / January / 4d, // Day After New Years Day (actual date 2 January 2027)
					2027y / January / 25d, // Wellington Anniversary (actual date 22 January 2027)
					2027y / February / 1d, // Auckland Anniversary (actual date 29 January 2027)
					2027y / February / 8d, // Waitangi Day (actual date 6 February 2027)
					2027y / March / 26d, // Good Friday
					2027y / March / 29d, // Easter Monday
					2027y / April / 26d, // ANZAC Day (actual date 25 April 2027)
					2027y / June / 7d, // Queens Birthday
					2027y / June / 25d, // Matariki
					2027y / October / 25d, // Labour Day
					2027y / December / 27d, // Christmas Day (actual date 25 December 2027)
					2027y / December / 28d, // Boxing Day (actual date 26 December 2027)
				};

				const auto _2028 = schedule::dates
				{
					2028y / January / 3d, // New Years Day (actual date 1 January 2028)
					2028y / January / 4d, // Day After New Years Day (actual date 2 January 2028)
					2028y / January / 24d, // Wellington Anniversary (actual date 22 January 2028)
					2028y / January / 31d, // Auckland Anniversary (actual date 29 January 2028)
					2028y / February / 7d, // Waitangi Day (actual date 6 February 2028)
					2028y / April / 14d, // Good Friday
					2028y / April / 17d, // Easter Monday
					2028y / April / 25d, // ANZAC Day
					2028y / June / 5d, // Queens Birthday
					2028y / July / 14d, // Matariki
					2028y / October / 23d, // Labour Day
					2028y / December / 25d, // Christmas Day
					2028y / December / 26d, // Boxing Day
				};

				const auto _2029 = schedule::dates
				{
					2029y / January / 1d, // New Years Day
					2029y / January / 2d, // Day After New Years Day
					2029y / January / 22d, // Wellington Anniversary
					2029y / January / 29d, // Auckland Anniversary
					2029y / February / 6d, // Waitangi Day
					2029y / March / 30d, // Good Friday
					2029y / April / 2d, // Easter Monday
					2029y / April / 25d, // ANZAC Day
					2029y / June / 4d, // Queens Birthday
					2029y / July / 6d, // Matariki
					2029y / October / 22d, // Labour Day
					2029y / December / 25d, // Christmas Day
					2029y / December / 26d, // Boxing Day
				};

				const auto _2030 = schedule::dates
				{
					2030y / January / 1d, // New Years Day
					2030y / January / 2d, // Day After New Years Day
					2030y / January / 21d, // Wellington Anniversary (actual date 22 January 2030)
					2030y / January / 28d, // Auckland Anniversary (actual date 29 January 2030)
					2030y / February / 6d, // Waitangi Day
					2030y / April / 19d, // Good Friday
					2030y / April / 22d, // Easter Monday
					2030y / April / 25d, // ANZAC Day
					2030y / June / 3d, // Queens Birthday
					2030y / June / 21d, // Matariki
					2030y / October / 28d, // Labour Day
					2030y / December / 25d, // Christmas Day
					2030y / December / 26d, // Boxing Day
				};

				const auto _2031 = schedule::dates
				{
					2031y / January / 1d, // New Years Day
					2031y / January / 2d, // Day After New Years Day
					2031y / January / 20d, // Wellington Anniversary (actual date 22 January 2031)
					2031y / January / 27d, // Auckland Anniversary (actual date 29 January 2031)
					2031y / February / 6d, // Waitangi Day
					2031y / April / 11d, // Good Friday
					2031y / April / 14d, // Easter Monday
					2031y / April / 25d, // ANZAC Day
					2031y / June / 2d, // Queens Birthday
					2031y / July / 11d, // Matariki
					2031y / October / 27d, // Labour Day
					2031y / December / 25d, // Christmas Day
					2031y / December / 26d, // Boxing Day
				};

				const auto _2032 = schedule::dates
				{
					2032y / January / 1d, // New Years Day
					2032y / January / 2d, // Day After New Years Day
					2032y / January / 19d, // Wellington Anniversary (actual date 22 January 2032)
					2032y / January / 26d, // Auckland Anniversary (actual date 29 January 2032)
					2032y / February / 6d, // Waitangi Day
					2032y / March / 26d, // Good Friday
					2032y / March / 29d, // Easter Monday
					2032y / April / 26d, // ANZAC Day (actual date 25 April 2032)
					2032y / June / 7d, // Queens Birthday
					2032y / July / 2d, // Matariki
					2032y / October / 25d, // Labour Day
					2032y / December / 27d, // Christmas Day (actual date 25 December 2032)
					2032y / December / 28d, // Boxing Day (actual date 26 December 2032)
				};

				const auto _2033 = schedule::dates
				{
					2033y / January / 3d, // New Years Day (actual date 1 January 2033)
					2033y / January / 4d, // Day After New Years Day (actual date 2 January 2033)
					2033y / January / 24d, // Wellington Anniversary (actual date 22 January 2033)
					2033y / January / 31d, // Auckland Anniversary (actual date 29 January 2033)
					2033y / February / 7d, // Waitangi Day (actual date 6 February 2033)
					2033y / April / 15d, // Good Friday
					2033y / April / 18d, // Easter Monday
					2033y / April / 25d, // ANZAC Day
					2033y / June / 6d, // Queens Birthday
					2033y / June / 24d, // Matariki
					2033y / October / 24d, // Labour Day
					2033y / December / 26d, // Christmas Day (actual date 25 December 2033)
					2033y / December / 27d, // Boxing Day (actual date 26 December 2033)
				};

				const auto _2034 = schedule::dates
				{
					2034y / January / 2d, // New Years Day (actual date 1 January 2034)
					2034y / January / 3d, // Day After New Years Day (actual date 2 January 2034)
					2034y / January / 23d, // Wellington Anniversary (actual date 22 January 2034)
					2034y / January / 30d, // Auckland Anniversary (actual date 29 January 2034)
					2034y / February / 6d, // Waitangi Day
					2034y / April / 7d, // Good Friday
					2034y / April / 10d, // Easter Monday
					2034y / April / 25d, // ANZAC Day
					2034y / June / 5d, // Queens Birthday
					2034y / July / 7d, // Matariki
					2034y / October / 23d, // Labour Day
					2034y / December / 25d, // Christmas Day
					2034y / December / 26d, // Boxing Day
				};

				const auto _2035 = schedule::dates
				{
					2035y / January / 1d, // New Years Day
					2035y / January / 2d, // Day After New Years Day
					2035y / January / 22d, // Wellington Anniversary
					2035y / January / 29d, // Auckland Anniversary
					2035y / February / 6d, // Waitangi Day
					2035y / March / 23d, // Good Friday
					2035y / March / 26d, // Easter Monday
					2035y / April / 25d, // ANZAC Day
					2035y / June / 4d, // Queens Birthday
					2035y / June / 29d, // Matariki
					2035y / October / 22d, // Labour Day
					2035y / December / 25d, // Christmas Day
					2035y / December / 26d, // Boxing Day
				};

				const auto _2036 = schedule::dates
				{
					2036y / January / 1d, // New Years Day
					2036y / January / 2d, // Day After New Years Day
					2036y / January / 21d, // Wellington Anniversary (actual date 22 January 2036)
					2036y / January / 28d, // Auckland Anniversary (actual date 29 January 2036)
					2036y / February / 6d, // Waitangi Day
					2036y / April / 11d, // Good Friday
					2036y / April / 14d, // Easter Monday
					2036y / April / 25d, // ANZAC Day
					2036y / June / 2d, // Queens Birthday
					2036y / July / 18d, // Matariki
					2036y / October / 27d, // Labour Day
					2036y / December / 25d, // Christmas Day
					2036y / December / 26d, // Boxing Day
				};

				const auto _2037 = schedule::dates
				{
					2037y / January / 1d, // New Years Day
					2037y / January / 2d, // Day After New Years Day
					2037y / January / 19d, // Wellington Anniversary (actual date 22 January 2037)
					2037y / January / 26d, // Auckland Anniversary (actual date 29 January 2037)
					2037y / February / 6d, // Waitangi Day
					2037y / April / 3d, // Good Friday
					2037y / April / 6d, // Easter Monday
					2037y / April / 27d, // ANZAC Day (actual date 25 April 2037)
					2037y / June / 1d, // Queens Birthday
					2037y / July / 10d, // Matariki
					2037y / October / 26d, // Labour Day
					2037y / December / 25d, // Christmas Day
					2037y / December / 28d, // Boxing Day (actual date 26 December 2037)
				};

				const auto _2038 = schedule::dates
				{
					2038y / January / 1d, // New Years Day
					2038y / January / 4d, // Day After New Years Day (actual date 2 January 2038)
					2038y / January / 25d, // Wellington Anniversary (actual date 22 January 2038)
					2038y / February / 1d, // Auckland Anniversary (actual date 29 January 2038)
					2038y / February / 8d, // Waitangi Day (actual date 6 February 2038)
					2038y / April / 23d, // Good Friday
					2038y / April / 26d, // ANZAC Day and Easter Monday
					2038y / June / 7d, // Queens Birthday
					2038y / June / 25d, // Matariki
					2038y / October / 25d, // Labour Day
					2038y / December / 27d, // Christmas Day (actual date 25 December 2038)
					2038y / December / 28d, // Boxing Day (actual date 26 December 2038)
				};

				const auto _2039 = schedule::dates
				{
					2039y / January / 3d, // New Years Day (actual date 1 January 2039)
					2039y / January / 4d, // Day After New Years Day (actual date 2 January 2039)
					2039y / January / 24d, // Wellington Anniversary (actual date 22 January 2039)
					2039y / January / 31d, // Auckland Anniversary (actual date 29 January 2039)
					2039y / February / 7d, // Waitangi Day (actual date 6 February 2039)
					2039y / April / 8d, // Good Friday
					2039y / April / 11d, // Easter Monday
					2039y / April / 25d, // ANZAC Day
					2039y / June / 6d, // Queens Birthday
					2039y / July / 15d, // Matariki
					2039y / October / 24d, // Labour Day
					2039y / December / 26d, // Christmas Day (actual date 25 December 2039)
					2039y / December / 27d, // Boxing Day (actual date 26 December 2039)
				};

				const auto _2040 = schedule::dates
				{
					2040y / January / 2d, // New Years Day (actual date 1 January 2040)
					2040y / January / 3d, // Day After New Years Day (actual date 2 January 2040)
					2040y / January / 23d, // Wellington Anniversary (actual date 22 January 2040)
					2040y / January / 30d, // Auckland Anniversary (actual date 29 January 2040)
					2040y / February / 6d, // Waitangi Day
					2040y / March / 30d, // Good Friday
					2040y / April / 2d, // Easter Monday
					2040y / April / 25d, // ANZAC Day
					2040y / June / 4d, // Queens Birthday
					2040y / July / 6d, // Matariki
					2040y / October / 22d, // Labour Day
					2040y / December / 25d, // Christmas Day
					2040y / December / 26d, // Boxing Day
				};

				const auto _2041 = schedule::dates
				{
					2041y / January / 1d, // New Years Day
					2041y / January / 2d, // Day After New Years Day
					2041y / January / 21d, // Wellington Anniversary (actual date 22 January 2041)
					2041y / January / 28d, // Auckland Anniversary (actual date 29 January 2041)
					2041y / February / 6d, // Waitangi Day
					2041y / April / 19d, // Good Friday
					2041y / April / 22d, // Easter Monday
					2041y / April / 25d, // ANZAC Day
					2041y / June / 3d, // Queens Birthday
					2041y / July / 19d, // Matariki
					2041y / October / 28d, // Labour Day
					2041y / December / 25d, // Christmas Day
					2041y / December / 26d, // Boxing Day
				};

				const auto _2042 = schedule::dates
				{
					2042y / January / 1d, // New Years Day
					2042y / January / 2d, // Day After New Years Day
					2042y / January / 20d, // Wellington Anniversary (actual date 22 January 2042)
					2042y / January / 27d, // Auckland Anniversary (actual date 29 January 2042)
					2042y / February / 6d, // Waitangi Day
					2042y / April / 4d, // Good Friday
					2042y / April / 7d, // Easter Monday
					2042y / April / 25d, // ANZAC Day
					2042y / June / 2d, // Queens Birthday
					2042y / July / 11d, // Matariki
					2042y / October / 27d, // Labour Day
					2042y / December / 25d, // Christmas Day
					2042y / December / 26d, // Boxing Day
				};

				const auto _2043 = schedule::dates
				{
					2043y / January / 1d, // New Years Day
					2043y / January / 2d, // Day After New Years Day
					2043y / January / 19d, // Wellington Anniversary (actual date 22 January 2043)
					2043y / January / 26d, // Auckland Anniversary (actual date 29 January 2043)
					2043y / February / 6d, // Waitangi Day
					2043y / March / 27d, // Good Friday
					2043y / March / 30d, // Easter Monday
					2043y / April / 27d, // ANZAC Day (actual date 25 April 2043)
					2043y / June / 1d, // Queens Birthday
					2043y / July / 3d, // Matariki
					2043y / October / 26d, // Labour Day
					2043y / December / 25d, // Christmas Day
					2043y / December / 28d, // Boxing Day (actual date 26 December 2043)
				};

				const auto _2044 = schedule::dates
				{
					2044y / January / 1d, // New Years Day
					2044y / January / 4d, // Day After New Years Day (actual date 2 January 2044)
					2044y / January / 25d, // Wellington Anniversary (actual date 22 January 2044)
					2044y / February / 1d, // Auckland Anniversary (actual date 29 January 2044)
					2044y / February / 8d, // Waitangi Day (actual date 6 February 2044)
					2044y / April / 15d, // Good Friday
					2044y / April / 18d, // Easter Monday
					2044y / April / 25d, // ANZAC Day
					2044y / June / 6d, // Queens Birthday
					2044y / June / 24d, // Matariki
					2044y / October / 24d, // Labour Day
					2044y / December / 26d, // Christmas Day (actual date 25 December 2044)
					2044y / December / 27d, // Boxing Day (actual date 26 December 2044)
				};

				const auto _2045 = schedule::dates
				{
					2045y / January / 2d, // New Years Day (actual date 1 January 2045)
					2045y / January / 3d, // Day After New Years Day (actual date 2 January 2045)
					2045y / January / 23d, // Wellington Anniversary (actual date 22 January 2045)
					2045y / January / 30d, // Auckland Anniversary (actual date 29 January 2045)
					2045y / February / 6d, // Waitangi Day
					2045y / April / 7d, // Good Friday
					2045y / April / 10d, // Easter Monday
					2045y / April / 25d, // ANZAC Day
					2045y / June / 5d, // Queens Birthday
					2045y / July / 7d, // Matariki
					2045y / October / 23d, // Labour Day
					2045y / December / 25d, // Christmas Day
					2045y / December / 26d, // Boxing Day
				};

				const auto _2046 = schedule::dates
				{
					2046y / January / 1d, // New Years Day
					2046y / January / 2d, // Day After New Years Day
					2046y / January / 22d, // Wellington Anniversary
					2046y / January / 29d, // Auckland Anniversary
					2046y / February / 6d, // Waitangi Day
					2046y / March / 23d, // Good Friday
					2046y / March / 26d, // Easter Monday
					2046y / April / 25d, // ANZAC Day
					2046y / June / 4d, // Queens Birthday
					2046y / June / 29d, // Matariki
					2046y / October / 22d, // Labour Day
					2046y / December / 25d, // Christmas Day
					2046y / December / 26d, // Boxing Day
				};

				const auto _2047 = schedule::dates
				{
					2047y / January / 1d, // New Years Day
					2047y / January / 2d, // Day After New Years Day
					2047y / January / 21d, // Wellington Anniversary (actual date 22 January 2047)
					2047y / January / 28d, // Auckland Anniversary (actual date 29 January 2047)
					2047y / February / 6d, // Waitangi Day
					2047y / April / 12d, // Good Friday
					2047y / April / 15d, // Easter Monday
					2047y / April / 25d, // ANZAC Day
					2047y / June / 3d, // Queens Birthday
					2047y / July / 19d, // Matariki
					2047y / October / 28d, // Labour Day
					2047y / December / 25d, // Christmas Day
					2047y / December / 26d, // Boxing Day
				};

				const auto _2048 = schedule::dates
				{
					2048y / January / 1d, // New Years Day
					2048y / January / 2d, // Day After New Years Day
					2048y / January / 20d, // Wellington Anniversary (actual date 22 January 2048)
					2048y / January / 27d, // Auckland Anniversary (actual date 29 January 2048)
					2048y / February / 6d, // Waitangi Day
					2048y / April / 3d, // Good Friday
					2048y / April / 6d, // Easter Monday
					2048y / April / 27d, // ANZAC Day (actual date 25 April 2048)
					2048y / June / 1d, // Queens Birthday
					2048y / July / 3d, // Matariki
					2048y / October / 26d, // Labour Day
					2048y / December / 25d, // Christmas Day
					2048y / December / 28d, // Boxing Day (actual date 26 December 2048)
				};

				const auto _2049 = schedule::dates
				{
					2049y / January / 1d, // New Years Day
					2049y / January / 4d, // Day After New Years Day (actual date 2 January 2049)
					2049y / January / 25d, // Wellington Anniversary (actual date 22 January 2049)
					2049y / February / 1d, // Auckland Anniversary (actual date 29 January 2049)
					2049y / February / 8d, // Waitangi Day (actual date 6 February 2049)
					2049y / April / 16d, // Good Friday
					2049y / April / 19d, // Easter Monday
					2049y / April / 26d, // ANZAC Day (actual date 25 April 2049)
					2049y / June / 7d, // Queens Birthday
					2049y / June / 25d, // Matariki
					2049y / October / 25d, // Labour Day
					2049y / December / 27d, // Christmas Day (actual date 25 December 2049)
					2049y / December / 28d, // Boxing Day (actual date 26 December 2049)
				};

				const auto _2050 = schedule::dates
				{
					2050y / January / 3d, // New Years Day (actual date 1 January 2050)
					2050y / January / 4d, // Day After New Years Day (actual date 2 January 2050)
					2050y / January / 24d, // Wellington Anniversary (actual date 22 January 2050)
					2050y / January / 31d, // Auckland Anniversary (actual date 29 January 2050)
					2050y / February / 7d, // Waitangi Day (actual date 6 February 2050)
					2050y / April / 8d, // Good Friday
					2050y / April / 11d, // Easter Monday
					2050y / April / 25d, // ANZAC Day
					2050y / June / 6d, // Queens Birthday
					2050y / July / 15d, // Matariki
					2050y / October / 24d, // Labour Day
					2050y / December / 26d, // Christmas Day (actual date 25 December 2050)
					2050y / December / 27d, // Boxing Day (actual date 26 December 2050)
				};

				const auto _2051 = schedule::dates
				{
					2051y / January / 2d, // New Years Day (actual date 1 January 2051)
					2051y / January / 3d, // Day After New Years Day (actual date 2 January 2051)
					2051y / January / 23d, // Wellington Anniversary (actual date 22 January 2051)
					2051y / January / 30d, // Auckland Anniversary (actual date 29 January 2051)
					2051y / February / 6d, // Waitangi Day
					2051y / March / 31d, // Good Friday
					2051y / April / 3d, // Easter Monday
					2051y / April / 25d, // ANZAC Day
					2051y / June / 5d, // Queens Birthday
					2051y / June / 30d, // Matariki
					2051y / October / 23d, // Labour Day
					2051y / December / 25d, // Christmas Day
					2051y / December / 26d, // Boxing Day
				};

				const auto _2052 = schedule::dates
				{
					2052y / January / 1d, // New Years Day
					2052y / January / 2d, // Day After New Years Day
					2052y / January / 22d, // Wellington Anniversary
					2052y / January / 29d, // Auckland Anniversary
					2052y / February / 6d, // Waitangi Day
					2052y / April / 19d, // Good Friday
					2052y / April / 22d, // Easter Monday
					2052y / April / 25d, // ANZAC Day
					2052y / June / 3d, // Queens Birthday
					2052y / June / 21d, // Matariki
					2052y / October / 28d, // Labour Day
					2052y / December / 25d, // Christmas Day
					2052y / December / 26d, // Boxing Day
				};

				// 2026, from the NZFMA's list of public holidays, as archived by the Internet Archive:
				// (the list holds the holidays of the following 12 months, so a year comes from more than 1 version of the page; the list is as for _2022a, see above)
				// - https://web.archive.org/web/20250917205828/https://www.nzdata.org/calendar/default.aspx (17 September 2025) - for 1 and 2 January 2026
				//   (this list, before the NZBD Guidance became effective, also has Wellington Anniversary on 19 January 2026 and Auckland Anniversary on 26 January 2026,
				//   as all the lists from before, so these are not in this part)
				// - https://web.archive.org/web/20260114104854/https://www.nzdata.org/calendar/default.aspx (14 January 2026) - from 6 February 2026
				//   (this list, after the NZBD Guidance became effective, has no Wellington or Auckland Anniversary, although both were still to come in 2026)
				// - https://web.archive.org/web/20260817015529/https://www.nzdata.org/calendar/default.aspx (17 August 2026) - the same dates from 26 October 2026
				// (2027 is generated: the current list, https://www.nzdata.org/calendar/default.aspx as of 18 December 2026, does not cover the whole of 2027,
				// but its dates, up to Labour Day on 25 October 2027, are the same as the generated ones)
				const auto _2026b = schedule::dates
				{
					2026y / January / 1d, // New Years Day
					2026y / January / 2d, // Day After New Years Day
					2026y / February / 6d, // Waitangi Day
					2026y / April / 3d, // Good Friday
					2026y / April / 6d, // Easter Monday
					2026y / April / 27d, // ANZAC Day (actual date 25 April 2026)
					2026y / June / 1d, // King's Birthday
					2026y / July / 10d, // Matariki
					2026y / October / 26d, // Labour Day
					2026y / December / 25d, // Christmas Day
					2026y / December / 28d, // Boxing Day (actual date 26 December 2026)
				};


				static auto _make_known_schedule_0() -> schedule // before Queen Elizabeth II Memorial Day
				{
					return make_known_schedule({
						_1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022a, _2023, _2024, _2025, _2026a, _2027, _2028, _2029,
						_2030, _2031, _2032, _2033, _2034, _2035, _2036, _2037, _2038, _2039,
						_2040, _2041, _2042, _2043, _2044, _2045, _2046, _2047, _2048, _2049,
						_2050, _2051, _2052,
					});
				}

				static auto _make_known_schedule_1() -> schedule // after Queen Elizabeth II Memorial Day
				{
					return make_known_schedule({
						_1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023, _2024, _2025, _2026a, _2027, _2028, _2029,
						_2030, _2031, _2032, _2033, _2034, _2035, _2036, _2037, _2038, _2039,
						_2040, _2041, _2042, _2043, _2044, _2045, _2046, _2047, _2048, _2049,
						_2050, _2051, _2052,
					});
				}

				static auto _make_known_schedule_2() -> schedule // after the New Zealand Business Day
				{
					return make_known_schedule({
						_1999,
						_2000, _2001, _2002, _2003, _2004, _2005, _2006, _2007, _2008, _2009,
						_2010, _2011, _2012, _2013, _2014, _2015, _2016, _2017, _2018, _2019,
						_2020, _2021, _2022b, _2023, _2024, _2025, _2026b,
					}); // the later years are not here, as their lists are by the previous rule (with the anniversary days)
				}


				// the national public holidays in these years, as known when the NZFMA adopted the New Zealand Business Day
				static auto _make_national_schedule(const years_period& period) -> schedule
				{
					return schedule{
						days_period{ period.get_from() / FirstDayOfJanuary, period.get_until() / LastDayOfDecember },
						gregorian::static_data::locate_calendar("Pacific/New_Zealand", 2025y / April / 28d).get_schedule().get_dates() // the dates outside the period are dropped
					};
				}

				// before the NZBD: the national public holidays (as Pacific/New_Zealand in calendar_static-data), Wellington and Auckland Anniversary Days
				static auto _make_generated_schedule_0() -> schedule // before the New Zealand Business Day
				{
					const auto period = years_period{ 2053y, Epoch.get_until().year() };

					const auto rules = annual_holiday_storage{
						&_WellingtonAnniversaryDay, // section 44(1)(k) - always a Monday from 19 to 25 January, so never on another public holiday
						&_AucklandAnniversaryDay, // section 44(1)(k) - always a Monday from 26 January to 1 February, so never on another public holiday
					};

					return _make_national_schedule(period) | make_holiday_schedule(period, rules);
				}

				// the NZBD: the national public holidays (as Pacific/New_Zealand in calendar_static-data)
				static auto _make_generated_schedule_2() -> schedule // after the New Zealand Business Day
				{
					return _make_national_schedule(years_period{ 2027y, Epoch.get_until().year() });
				}

			}


			auto make_OCR_calendar_versions() -> calendar_versions
			{
				auto cal0 = calendar{
					SaturdaySundayWeekend,
					OCR::_make_known_schedule_0() +
					OCR::_make_generated_schedule_0()
				};

				auto cal1 = calendar{
					SaturdaySundayWeekend,
					OCR::_make_known_schedule_1() +
					OCR::_make_generated_schedule_0()
				};

				auto cal2 = calendar{
					SaturdaySundayWeekend,
					OCR::_make_known_schedule_2() +
					OCR::_make_generated_schedule_2()
				};

				return {
					{ cal0.get_schedule().get_period().get_from(), std::move(cal0) },
					{ 2022y / September / 12d, std::move(cal1) }, // Queen Elizabeth II Memorial Day was announced (as for Pacific/New_Zealand in calendar_static-data)
					{ 2025y / April / 28d, std::move(cal2) }, // the NZFMA adopted the New Zealand Business Day (see above)
				};
			}

		}

	}

}
