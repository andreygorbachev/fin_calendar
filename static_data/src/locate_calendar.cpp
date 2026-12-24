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

#include "locate_calendar.h"

#include <calendar.h>
#include <static_data.h>

#include <chrono>
#include <stdexcept>
#include <string>
#include <string_view>

using namespace std;
using namespace std::chrono;


namespace fin_calendar
{

	namespace static_data
	{

		auto locate_calendar(string_view business_center, year_month_day as_of_date) -> const gregorian::calendar&
		{
			// London: the same days as the bank holidays in England, so it defers to Europe/London (with all its versions)
			if (business_center == "GBLO")
				return gregorian::static_data::locate_calendar("Europe/London", as_of_date);

			throw runtime_error{ "calendar "s + string{ business_center } + " could not be located"s };
		}
		// to become a registry when there is a calendar with its own data here

	}

}
