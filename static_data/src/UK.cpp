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
#include <weekend.h>

#include <initializer_list>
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


		namespace UK
		{

			// GBED (FpML: "Edinburgh, Scotland", business-center scheme 9-3) is a copy of Europe/London from calendar_static-data (see makers.cpp), not of Europe/Edinburgh:
			// this is our best guess, as no source which says which days GBED follows has been found (a bug report with a source would be welcome)
			// - the bank holidays in Scotland (Europe/Edinburgh) are not days when banks must close: "It does not require banks (or any other employer) to close on bank holidays"
			//   (explanatory notes to the St Andrew's Day Bank Holiday (Scotland) Act 2007, paragraph 5, about the Banking and Financial Dealings Act 1971,
			//   https://www.legislation.gov.uk/asp/2007/2/notes)
			// - from Easter 1996 the Scottish clearing banks close on the same days as the banks in England and Wales (e.g. on Easter Monday and on the last Monday in August,
			//   not the first): "The days on which banks decide to close or open is a matter for them" (written answer, House of Commons, 16 April 1996,
			//   https://api.parliament.uk/historic-hansard/written-answers/1996/apr/16/banking-and-financial-dealings-act-1971)
			// - "Banks in Scotland do not always close on Scottish bank holidays. For business reasons, Scottish banks tend to close on the same day as those in England and Wales."
			//   (https://www.gov.scot/publications/bank-holidays/pages/current-year/, retrieved on December 27, 2026)
			// - sterling payments settle through the Bank of England's RTGS and CHAPS, which follow the bank holidays in England for the whole of the UK
			// the least certain days are 2 January and St Andrew's Day, the bank holidays in Scotland only: here they are business days (secondary sources disagree on 2 January)
			// if a source shows that GBED has different days, it will get a calendar of its own (with Europe/London as a base) from then

			// GB/MPC (this is not an FpML code, see static_data.h): the days of the scheduled MPC announcements on Bank Rate (the schedule holds the days without an announcement)
			// only scheduled announcements are included (as used by futures and swaps), not unscheduled ones (e.g. the Bank Rate cuts announced on 11 and 19 March 2020)
			// these are the dates of the announcements, while e.g. the MPC Dated SONIA futures of ICE run from one "MPC Policy Rate Effective Date" to the next
			// (https://www.ice.com/products/83047279/MPC-Dated-SONIA-Futures, retrieved on December 26, 2026): for the Bank of England these are the same days,
			// but this might not be so for the other central banks
			// swaps between these dates (MPC-dated SONIA) have them as their start and end dates: no ISDA definition or FpML code for the dates has been found
			// the dates are announced year by year and there is no rule beyond them, so there is no generated part:
			// each version has the years known on its date and ends at the end of the furthest year announced (see static_data.h in calendar_static-data)
			// sources: Bank of England news releases (https://www.bankofengland.co.uk/news/..., retrieved 21 December 2026), named for each version below
			namespace MPC
			{

				const auto _2012 = schedule::dates{
					2012y / January / 12d,
					2012y / February / 9d,
					2012y / March / 8d,
					2012y / April / 5d,
					2012y / May / 10d,
					2012y / June / 7d,
					2012y / July / 5d,
					2012y / August / 2d,
					2012y / September / 6d,
					2012y / October / 4d,
					2012y / November / 8d,
					2012y / December / 6d,
				};

				const auto _2013 = schedule::dates{
					2013y / January / 10d,
					2013y / February / 7d,
					2013y / March / 7d,
					2013y / April / 4d,
					2013y / May / 9d,
					2013y / June / 6d,
					2013y / July / 4d,
					2013y / August / 1d,
					2013y / September / 5d,
					2013y / October / 10d, // the meeting was on Wednesday 9 October, the announcement on Thursday 10 October
					2013y / November / 7d,
					2013y / December / 5d,
				};

				const auto _2014 = schedule::dates{
					2014y / January / 9d,
					2014y / February / 6d,
					2014y / March / 6d,
					2014y / April / 10d, // the meeting was on Wednesday 9 April, the announcement on Thursday 10 April
					2014y / May / 8d,
					2014y / June / 5d,
					2014y / July / 10d,
					2014y / August / 7d,
					2014y / September / 4d,
					2014y / October / 9d, // the meeting was on Wednesday 8 October, the announcement on Thursday 9 October
					2014y / November / 6d,
					2014y / December / 4d,
				};

				const auto _2015 = schedule::dates{
					2015y / January / 8d,
					2015y / February / 5d,
					2015y / March / 5d,
					2015y / April / 9d,
					2015y / May / 11d, // Monday: "Because the scheduled date for the May 2015 general election falls on a day when the MPC meeting would usually
					// take place, the meeting will be deferred by 24 hours to Thursday afternoon and Friday morning. The decision would be
					// announced at 12 noon on the Monday after the election, as previously published."
					2015y / June / 4d,
					2015y / July / 9d,
					2015y / August / 6d,
					2015y / September / 10d,
					2015y / October / 8d,
					2015y / November / 5d,
					2015y / December / 10d,
				};

				const auto _2016a = schedule::dates{ // twelve meetings
					2016y / January / 14d,
					2016y / February / 4d,
					2016y / March / 17d,
					2016y / April / 14d,
					2016y / May / 12d,
					2016y / June / 16d,
					2016y / July / 14d,
					2016y / August / 4d,
					2016y / September / 15d,
					2016y / October / 13d,
					2016y / November / 3d,
					2016y / December / 15d,
				};

				const auto _2016b = schedule::dates{ // 13 October dropped (eight meetings a year from then on)
					2016y / January / 14d,
					2016y / February / 4d,
					2016y / March / 17d,
					2016y / April / 14d,
					2016y / May / 12d,
					2016y / June / 16d,
					2016y / July / 14d,
					2016y / August / 4d,
					2016y / September / 15d,
					2016y / November / 3d,
					2016y / December / 15d,
				};

				const auto _2017a = schedule::dates{ // twelve meetings
					2017y / January / 12d,
					2017y / February / 2d,
					2017y / March / 16d,
					2017y / April / 13d,
					2017y / May / 11d,
					2017y / June / 15d,
					2017y / July / 13d,
					2017y / August / 3d,
					2017y / September / 14d,
					2017y / October / 12d,
					2017y / November / 2d,
					2017y / December / 14d,
				};

				const auto _2017b = schedule::dates{ // January, April, July and October dropped
					2017y / February / 2d,
					2017y / March / 16d,
					2017y / May / 11d,
					2017y / June / 15d,
					2017y / August / 3d,
					2017y / September / 14d,
					2017y / November / 2d,
					2017y / December / 14d,
				};

				const auto _2018a = schedule::dates{
					2018y / February / 8d,
					2018y / March / 22d,
					2018y / May / 10d,
					2018y / June / 21d,
					2018y / August / 2d,
					2018y / September / 13d,
					2018y / November / 8d,
					2018y / December / 20d,
				};

				const auto _2018b = schedule::dates{ // November confirmed as 1 November
					2018y / February / 8d,
					2018y / March / 22d,
					2018y / May / 10d,
					2018y / June / 21d,
					2018y / August / 2d,
					2018y / September / 13d,
					2018y / November / 1d,
					2018y / December / 20d,
				};

				const auto _2019 = schedule::dates{
					2019y / February / 7d,
					2019y / March / 21d,
					2019y / May / 2d,
					2019y / June / 20d,
					2019y / August / 1d,
					2019y / September / 19d,
					2019y / November / 7d,
					2019y / December / 19d,
				};

				const auto _2020 = schedule::dates{
					2020y / January / 30d,
					2020y / March / 26d,
					2020y / May / 7d,
					2020y / June / 18d,
					2020y / August / 6d,
					2020y / September / 17d,
					2020y / November / 5d,
					2020y / December / 17d,
				};

				const auto _2021 = schedule::dates{
					2021y / February / 4d,
					2021y / March / 18d,
					2021y / May / 6d,
					2021y / June / 24d,
					2021y / August / 5d,
					2021y / September / 23d,
					2021y / November / 4d,
					2021y / December / 16d,
				};

				const auto _2022a = schedule::dates{
					2022y / February / 3d,
					2022y / March / 17d,
					2022y / May / 5d,
					2022y / June / 16d,
					2022y / August / 4d,
					2022y / September / 15d,
					2022y / November / 3d,
					2022y / December / 15d,
				};

				const auto _2022b = schedule::dates{ // September postponed by a week (national mourning)
					2022y / February / 3d,
					2022y / March / 17d,
					2022y / May / 5d,
					2022y / June / 16d,
					2022y / August / 4d,
					2022y / September / 22d,
					2022y / November / 3d,
					2022y / December / 15d,
				};

				const auto _2023 = schedule::dates{
					2023y / February / 2d,
					2023y / March / 23d,
					2023y / May / 11d,
					2023y / June / 22d,
					2023y / August / 3d,
					2023y / September / 21d,
					2023y / November / 2d,
					2023y / December / 14d,
				};

				const auto _2024 = schedule::dates{
					2024y / February / 1d,
					2024y / March / 21d,
					2024y / May / 9d,
					2024y / June / 20d,
					2024y / August / 1d,
					2024y / September / 19d,
					2024y / November / 7d,
					2024y / December / 19d,
				};

				const auto _2025 = schedule::dates{
					2025y / February / 6d,
					2025y / March / 20d,
					2025y / May / 8d,
					2025y / June / 19d,
					2025y / August / 7d,
					2025y / September / 18d,
					2025y / November / 6d,
					2025y / December / 18d,
				};

				const auto _2026 = schedule::dates{
					2026y / February / 5d,
					2026y / March / 19d,
					2026y / April / 30d,
					2026y / June / 18d,
					2026y / July / 30d,
					2026y / September / 17d,
					2026y / November / 5d,
					2026y / December / 17d,
				};

				const auto _2027 = schedule::dates{
					2027y / February / 4d,
					2027y / March / 18d,
					2027y / April / 29d,
					2027y / June / 17d,
					2027y / July / 29d,
					2027y / September / 16d,
					2027y / November / 4d,
					2027y / December / 16d,
				};

				const auto _2028 = schedule::dates{
					2028y / February / 3d,
					2028y / March / 9d,
					2028y / April / 27d,
					2028y / June / 15d,
					2028y / August / 3d,
					2028y / September / 21d,
					2028y / November / 2d,
					2028y / December / 14d,
				};


				// a version with the given years, known from the beginning of Epoch to the end of the last year announced
				static auto _make_calendar(
					const year& until,
					std::initializer_list<schedule::dates> years
				) -> calendar
				{
					auto meeting_dates = schedule::dates{};
					for (const auto& y : years)
						meeting_dates.insert(y.cbegin(), y.cend());

					const auto s = schedule{
						days_period{ Epoch.get_from(), until / LastDayOfDecember },
						std::move(meeting_dates)
					};

					return calendar{ NoWeekend, ~s }; // the schedule of the calendar holds the days without an announcement
				}

			}


			// from https://www.bankofengland.co.uk/monetary-policy/upcoming-mpc-dates
			// (does not correspond to Epoch)
			auto make_MPC_calendar_versions() -> calendar_versions
			{
				// a confirmation without a change is still listed (it is a decision of the maintainers),
				// the registry removes the versions equal to the previous one (see remove_duplicate_versions)

				return {
					// 21 September 2011 "Monetary Policy Committee Dates for 2012 and Provisional Dates for 2013" (news/2011/september/mpc-dates-for-2012-and-provisional-dates-for-2013),
					// known at the beginning of Epoch
					{ Epoch.get_from(), MPC::_make_calendar(2013y, { MPC::_2012, MPC::_2013 }) },

					// 19 September 2012 "Monetary Policy Committee dates for 2013 and 2014" (news/2012/september/monetary-policy-committee-dates-for-2013-and-2014,
					// the dates are in an image in the PDF): 2013 confirmed (as provisional), 2014 provisional
					{ 2012y / September / 19d, MPC::_make_calendar(2014y, { MPC::_2012, MPC::_2013, MPC::_2014 }) },

					// 18 September 2013 "Monetary Policy Committee dates for 2014 and provisional dates for 2015" (news/2013/september/mpc-dates-for-2014-and-provisional-dates-for-2015):
					// 2014 confirmed (as provisional), 2015 provisional
					{ 2013y / September / 18d, MPC::_make_calendar(2015y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015 }) },

					// 17 September 2014 "Monetary Policy Committee dates for 2015 and provisional dates for 2016" (news/2014/september/mpc-dates-for-2015-and-provisional-dates-for-2016):
					// 2015 confirmed (as provisional), 2016 provisional
					// to be checked: the PDF published now (and a copy found by the author) is the version updated after "Transparency and Accountability at the Bank of England"
					// (11 December 2014), where "the MPC has updated its provisional schedule for 2016 (Annex 1)", so the 2016 dates first published on 17 September 2014
					// are not known for sure: the updated dates are used from 17 September 2014, and a separate version from 11 December 2014 should be added
					// if the original release is found (e.g. on the Wayback Machine, captured between 17 September and 10 December 2014)
					{ 2014y / September / 17d, MPC::_make_calendar(2016y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016a }) },

					// 24 September 2015 "Monetary Policy Committee publication dates for 2016 and provisional dates for 2017" (news/2015/september/mpc-publication-dates-for-2016-and-provisional-dates-for-2017):
					// 2016 confirmed, 2017 provisional (twelve meetings, the four in January, April, July and October to be dropped once the law changes)
					{ 2015y / September / 24d, MPC::_make_calendar(2017y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016a, MPC::_2017a }) },

					// 9 May 2016 "Confirmation of changes to the Monetary Policy Committee meeting schedule" (news/2016/may/confirmation-of-changes-to-the-mpc-meeting-schedule),
					// after Royal Assent to the Bank of England and Financial Services Act 2016 on 4 May 2016: "the scheduled MPC meeting ending on 13 October will be the first to be dropped",
					// and the meetings provisionally planned for January, April, July and October 2017 removed
					{ 2016y / May / 9d, MPC::_make_calendar(2017y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b }) },

					// 15 September 2016 "Monetary Policy Committee announcement dates for 2017 and 2018" (news/2016/september/mpc-announcement-dates-for-2017-and-2018):
					// 2017 confirmed, 2018 provisional
					{ 2016y / September / 15d, MPC::_make_calendar(2018y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018a }) },

					// 14 September 2017 "Monetary Policy Committee dates for 2018 and provisional dates for 2019" (news/2017/september/mpc-dates-for-2018-and-provisional-dates-for-2019):
					// 2018 confirmed apart from November ("Thursday 1 or Thursday 8 November", depending on an ONS consultation), 2019 provisional
					// to be decided: how to represent "1 or 8 November" - for now 8 November (the date already published) is kept until it was changed
					{ 2017y / September / 14d, MPC::_make_calendar(2019y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018a, MPC::_2019 }) },

					// 19 October 2017 "Updated Monetary Policy Committee dates for 2018" (news/2017/october/updated-monetary-policy-committee-dates-for-2018):
					// November 2018 confirmed as 1 November
					{ 2017y / October / 19d, MPC::_make_calendar(2019y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019 }) },

					// 13 September 2018 "Monetary Policy Committee dates for 2019" (news/2018/september/monetary-policy-committee-dates-for-2019): 2019 confirmed
					{ 2018y / September / 13d, MPC::_make_calendar(2019y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019 }) },

					// 1 November 2018 "Provisional Monetary Policy Committee dates for 2020" (news/2018/november/provisional-mpc-dates-for-2020)
					{ 2018y / November / 1d, MPC::_make_calendar(2020y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020 }) },

					// 19 September 2019 "Monetary Policy Committee dates for 2020" (news/2019/september/monetary-policy-committee-dates-for-2020): 2020 confirmed
					{ 2019y / September / 19d, MPC::_make_calendar(2020y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020 }) },

					// 19 December 2019 "Monetary Policy Committee dates for 2021" (news/2019/december/mpc-dates-for-2021): 2021 provisional
					{ 2019y / December / 19d, MPC::_make_calendar(2021y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021 }) },

					// 17 September 2020 "Monetary Policy Committee dates for 2021" (news/2020/september/monetary-policy-committee-dates-for-2021): 2021 confirmed, 2022 provisional
					{ 2020y / September / 17d, MPC::_make_calendar(2022y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022a }) },

					// 23 September 2021 "Monetary Policy Committee dates for 2022" (news/2021/september/monetary-policy-committee-dates-for-2022): 2022 confirmed
					{ 2021y / September / 23d, MPC::_make_calendar(2022y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022a }) },

					// 16 December 2021 "Monetary Policy Committee dates for 2023" (news/2021/december/mpc-dates-for-2023): 2023 provisional
					{ 2021y / December / 16d, MPC::_make_calendar(2023y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022a, MPC::_2023 }) },

					// 9 September 2022 "MPC announcement postponed to 12pm 22 September 2022" (news/2022/september/mpc-announcement-postponed):
					// "In light of the period of national mourning now being observed in the United Kingdom, the September 2022 meeting of the Monetary Policy Committee has been postponed for a period of one week"
					{ 2022y / September / 9d, MPC::_make_calendar(2023y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023 }) },

					// 22 September 2022 "Monetary Policy Committee dates for 2023" (news/2022/september/monetary-policy-committee-dates-for-2023): 2023 confirmed
					{ 2022y / September / 22d, MPC::_make_calendar(2023y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023 }) },

					// 15 December 2022 "Monetary Policy Committee dates for 2024" (news/2022/december/mpc-dates-for-2024): 2024 provisional
					{ 2022y / December / 15d, MPC::_make_calendar(2024y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024 }) },

					// 21 September 2023 "Monetary Policy Committee dates for 2024" (news/2023/september/mpc-confirmed-dates-for-2024): 2024 confirmed
					{ 2023y / September / 21d, MPC::_make_calendar(2024y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024 }) },

					// 14 December 2023 "Monetary Policy Committee dates for 2025" (news/2023/december/mpc-dates-for-2025): 2025 provisional
					{ 2023y / December / 14d, MPC::_make_calendar(2025y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025 }) },

					// 19 September 2024 "Monetary Policy Committee dates for 2025" (news/2024/september/monetary-policy-committee-dates-for-2025): 2025 confirmed
					{ 2024y / September / 19d, MPC::_make_calendar(2025y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025 }) },

					// 19 December 2024 "Monetary Policy Committee dates for 2026" (news/2024/december/mpc-dates-for-2026): 2026 provisional
					{ 2024y / December / 19d, MPC::_make_calendar(2026y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025, MPC::_2026 }) },

					// 18 September 2025 "Monetary Policy Committee dates for 2026" (news/2025/september/monetary-policy-committee-dates-for-2026): 2026 confirmed
					{ 2025y / September / 18d, MPC::_make_calendar(2026y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025, MPC::_2026 }) },

					// 18 December 2025 "Monetary Policy Committee dates for 2027" (news/2025/december/mpc-dates-for-2027): 2027 provisional
					{ 2025y / December / 18d, MPC::_make_calendar(2027y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025, MPC::_2026, MPC::_2027 }) },

					// 17 September 2026 "Monetary Policy Committee dates for 2027" (news/2026/september/mpc-dates-for-2027): 2027 confirmed
					{ 2026y / September / 17d, MPC::_make_calendar(2027y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025, MPC::_2026, MPC::_2027 }) },

					// 17 December 2026 "Monetary Policy Committee dates for 2028" (news/2026/december/mpc-dates-for-2028): 2028 provisional
					{ 2026y / December / 17d, MPC::_make_calendar(2028y, { MPC::_2012, MPC::_2013, MPC::_2014, MPC::_2015, MPC::_2016b, MPC::_2017b, MPC::_2018b, MPC::_2019, MPC::_2020, MPC::_2021, MPC::_2022b, MPC::_2023, MPC::_2024, MPC::_2025, MPC::_2026, MPC::_2027, MPC::_2028 }) },
				};
			}

		}

	}

}
