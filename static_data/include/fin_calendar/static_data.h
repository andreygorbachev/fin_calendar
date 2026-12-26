// The MIT License (MIT)
//
// Copyright (c) 2026 Andrey Gorbachev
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

#pragma once

// this header is in a folder, because calendar_static-data has a static_data.h too, and this library (among others) uses both:
// <static_data.h> is for gregorian::static_data and <fin_calendar/static_data.h> is for fin_calendar::static_data

#include <calendar.h>

#include <chrono>
#include <string_view>


namespace fin_calendar
{

	namespace static_data
	{

		// financial calendars (the calendars of places by law are in calendar_static-data, see static_data.h there)
		//
		// the names are FpML business center codes (http://www.fpml.org/coding-scheme/business-center), e.g. GBLO for London
		//
		// a calendar which has no FpML code has a name of our own, with a '/' (so far no FpML code has one, so it is clear which names are not FpML's):
		// the ISO 3166 country code (as the FpML codes of places start with it), '/' and the usual name, e.g. US/SOFR;
		// if FpML adds a code for it, the code is added here as well
		//
		// a name which is not here is an error, even if calendar_static-data has it (e.g. Europe/London):
		// each financial calendar is a decision about which days it follows

		// the same as gregorian::static_data::locate_calendar, but for financial calendars
		[[nodiscard]] auto locate_calendar(
			std::string_view business_center,
			std::chrono::year_month_day as_of_date
		) -> const gregorian::calendar&;

	}

}
