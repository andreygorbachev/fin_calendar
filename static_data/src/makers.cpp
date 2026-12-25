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

#include <fin_calendar/static_data.h>
#include "makers.h"

#include <calendar.h>
#include <calendar_versions.h>
#include <static_data.h>

#include <chrono>
#include <string_view>

using namespace std;
using namespace std::chrono;


namespace fin_calendar
{

	namespace static_data
	{

		using gregorian::static_data::_calendar_registry;


		static auto _make_calendar_registry() -> _calendar_registry
		{
			auto registry = _calendar_registry{
				{ "EUTA", EU::make_T2_calendar_versions() } // TARGET
			};

			for (auto& [business_center, versions] : registry)
				gregorian::static_data::_remove_duplicate_versions(versions);

			return registry;
		}

		static auto _get_calendar_registry() -> const _calendar_registry&
		{
			static const auto registry = _make_calendar_registry();
			return registry;
		}


		auto locate_calendar(string_view business_center, year_month_day as_of_date) -> const gregorian::calendar&
		{
			// London: the same days as the bank holidays in England, so it defers to Europe/London (with all its versions)
			if (business_center == "GBLO")
				return gregorian::static_data::locate_calendar("Europe/London", as_of_date);

			return gregorian::static_data::_locate_calendar(_get_calendar_registry(), business_center, as_of_date);
		}

	}

}
