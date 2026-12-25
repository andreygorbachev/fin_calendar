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

#include <calendar.h>

#include <chrono>

using namespace std;
using namespace std::chrono;


namespace fin_calendar
{

	using namespace gregorian;

	namespace static_data
	{

		namespace New_Zealand
		{

			// New Zealand Business Day (NZBD) - a market convention of the New Zealand Financial Markets Association (NZFMA):
			// "New Zealand Business Day" Guidance (28 April 2025, effective from 6 October 2025) -
			// https://www.nzfma.org/files/market-conventions/NZFMA-New-Zealand-Business-Day-Guidance---28-Apr-2025.pdf
			// at the moment its non-business days are the national public holidays (the regional anniversary days are business days),
			// so it is a copy of Pacific/New_Zealand in calendar_static-data - but only from the day the NZFMA adopted it, as there was no such convention before
			// (a "New Zealand Business Day" can also be changed by a Market Notice of the NZFMA - if there is one, this calendar will need its own dates)
			auto make_NZBD_calendar_versions() -> _calendar_versions
			{
				constexpr auto adopted = 2025y / April / 28d;

				auto result = _calendar_versions{
					{ adopted, gregorian::static_data::locate_calendar("Pacific/New_Zealand", adopted) }
				};
				for (const auto& [date, cal] : gregorian::static_data::_locate_calendar_versions("Pacific/New_Zealand"))
					if (date > adopted)
						result.emplace(date, cal);

				return result;
			}

		}

	}

}
