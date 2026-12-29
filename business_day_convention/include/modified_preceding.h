// The MIT License (MIT)
//
// Copyright (c) 2025 Andrey Gorbachev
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

#include <chrono>

#include <sys_days_like.h>
#include <calendar.h>
#include <business_day.h>


namespace fin_calendar
{

	// EuroSTR documentation calls this "the European modified previous business day convention"
	class modified_preceding final
	{

	public:

		[[nodiscard]] auto adjust(
			const std::chrono::year_month_day& ymd,
			const gregorian::calendar& cal
		) const -> std::chrono::year_month_day;

		template<gregorian::util::sys_days_like T>
		[[nodiscard]] auto adjust(
			const T& sd,
			const gregorian::calendar& cal
		) const -> std::chrono::sys_days;

	};



	[[nodiscard]] inline auto modified_preceding::adjust(
		const std::chrono::year_month_day& ymd,
		const gregorian::calendar& cal
	) const -> std::chrono::year_month_day
	{
		auto result = ymd;
		while (!cal.is_business_day(result))
		{
			if (result.day() == std::chrono::day{ 1 })
			{
				// don't want to move to a different month
				return gregorian::business_day_on_or_after(ymd, &cal);
			}

			result = std::chrono::sys_days{ result } - std::chrono::days{ 1 };
		}
		return result;
	}

	template<gregorian::util::sys_days_like T>
	[[nodiscard]] auto modified_preceding::adjust(
		const T& sd,
		const gregorian::calendar& cal
	) const -> std::chrono::sys_days
	{
		const auto result = std::chrono::sys_days{ sd };
		if (cal.is_business_day(result))
			return result; // most days are, and then there is no need for the month

		return std::chrono::sys_days{ adjust(std::chrono::year_month_day{ result }, cal) };
	}

}
