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

// this header is in src and not in include, because only the .cpp files of this library need it:
// the users of the library (and its tests) should not see it (include is for the public headers)

#include <calendar_versions.h>


namespace fin_calendar
{

	namespace static_data
	{

		// the functions which make the calendars in the registry (makers.cpp); the sources of the data are in the .cpp files

		using gregorian::static_data::_registry::calendar_versions;


		namespace EU
		{

			[[nodiscard]] auto make_EUTA_calendar_versions() -> calendar_versions;

		}

		namespace UK
		{

			[[nodiscard]] auto make_MPC_calendar_versions() -> calendar_versions;

		}

		namespace Switzerland
		{

			[[nodiscard]] auto make_CHZU_calendar_versions() -> calendar_versions;

		}

		namespace Sweden
		{

			[[nodiscard]] auto make_SEST_calendar_versions() -> calendar_versions;

		}

		namespace Norway
		{

			[[nodiscard]] auto make_NOOS_calendar_versions() -> calendar_versions;

		}

		namespace USA
		{

			[[nodiscard]] auto make_NYFD_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_USGS_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_SOFR_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_NFP_calendar_versions() -> calendar_versions;

		}

		namespace Canada
		{

			[[nodiscard]] auto make_CATO_calendar_versions() -> calendar_versions;

		}

		namespace Brazil
		{

			[[nodiscard]] auto make_BRBD_calendar_versions() -> calendar_versions;

		}

		namespace Mexico
		{

			[[nodiscard]] auto make_MXMC_calendar_versions() -> calendar_versions;

		}

		namespace Japan
		{

			[[nodiscard]] auto make_JPTO_calendar_versions() -> calendar_versions;

		}

		namespace Israel
		{

			[[nodiscard]] auto make_SHIR_calendar_versions() -> calendar_versions;

		}

		namespace Australia
		{

			[[nodiscard]] auto make_AUSY_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_AUCA_calendar_versions() -> calendar_versions;

		}

		namespace New_Zealand
		{

			[[nodiscard]] auto make_NZBD_calendar_versions() -> calendar_versions;
			[[nodiscard]] auto make_OCR_calendar_versions() -> calendar_versions;

		}

	}

}
