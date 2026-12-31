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

		using gregorian::static_data::_registry::calendar_registry;


		static auto _make_calendar_registry() -> calendar_registry
		{
			auto registry = calendar_registry{
				// the names are FpML business center codes (https://www.fpml.org/coding-scheme/business-center);
				// FpML only names most of them (e.g. a city), so which days a calendar follows is our choice, see the comments here and in the .cpp file of each country
				// (a name with a '/' is not an FpML code, but our own name, see static_data.h)
				//
				// a calendar which has the same days as a calendar of a place in calendar_static-data is a copy of it (with all its versions), even if it is legally different:
				// if they ever have different days, the copy is replaced with a calendar of its own

				{ "EUTA", EU::make_EUTA_calendar_versions() }, // TARGET

				{ "GBLO", gregorian::static_data::_locate_calendar_versions("Europe/London") }, // London: the same days as the bank holidays in England
				{ "GBED", gregorian::static_data::_locate_calendar_versions("Europe/London") }, // Edinburgh: our best guess is the same days as the bank holidays in England, not those in Scotland (see UK.cpp)
				{ "GB/MPC", UK::make_MPC_calendar_versions() }, // scheduled announcements of the Monetary Policy Committee of the Bank of England - not an FpML code

				{ "CHZU", Switzerland::make_CHZU_calendar_versions() }, // Zurich: the days when SIC does not clear (the public holidays and Berchtold's Day): SARON publication

				{ "PLWA", gregorian::static_data::_locate_calendar_versions("Europe/Warsaw") }, // Warsaw: so far the same days as the public holidays in Poland (PolSTR is published on exactly these days)

				// Paris, Amsterdam and Rotterdam: our best guess is the same days as the public holidays (the days banks are open for general business, e.g. their offices),
				// as there is no rate or payment system of their own: the euro has €STR and TARGET (see EUTA), and euro payments there follow TARGET, not the public holidays
				// (e.g. https://www.abnamro.nl/nl/zakelijk/producten/digitaal-bankieren/betalingsverkeer-tijdens-feestdagen.html, retrieved on December 31, 2026: SEPA payments are open on King's Day
				// and closed on May 1); FpML has both NLAM and NLRO, so they could differ, but there is nothing to show that they do
				{ "FRPA", gregorian::static_data::_locate_calendar_versions("Europe/Paris") }, // Paris: our best guess is the same days as the public holidays in France
				{ "NLAM", gregorian::static_data::_locate_calendar_versions("Europe/Amsterdam") }, // Amsterdam: our best guess is the same days as the public holidays in the Netherlands
				{ "NLRO", gregorian::static_data::_locate_calendar_versions("Europe/Amsterdam") }, // Rotterdam: the same as Amsterdam

				{ "SEST", Sweden::make_SEST_calendar_versions() }, // Stockholm: the Riksbank's banking days (the public holidays, Midsummer Eve, Christmas Eve and New Year's Eve): SWESTR publication

				{ "NOOS", Norway::make_NOOS_calendar_versions() }, // Oslo: Norges Bank's settlement days (the public holidays and Christmas Eve): Nowa publication

				{ "NYFD", USA::make_NYFD_calendar_versions() }, // Federal Reserve Bank of New York business days: EFFR and OBFR publication
				{ "USNY", USA::make_NYFD_calendar_versions() }, // New York City business days (e.g. SOFR swap payments): legally different, but so far the same days as NYFD (see USA.cpp) - not America/New_York, which has other holidays
				{ "USGS", USA::make_USGS_calendar_versions() }, // U.S. Government Securities business days: the SIFMA recommendations
				{ "US/SOFR", USA::make_SOFR_calendar_versions() }, // SOFR publication (and of its Index and Averages): USGS without some Good Fridays - not an FpML code
				{ "US/NFP", USA::make_NFP_calendar_versions() }, // Employment Situation (non-farm payrolls) release dates - not an FpML code; does it need a better name than NFP?
				// to be added later: NYSE

				{ "CATO", Canada::make_CATO_calendar_versions() }, // Toronto: the IIAC (from 2026 CFFiM) recommended closings of the domestic bond and money markets (the Toronto banking days, which CORRA follows)

				{ "BRBD", Brazil::make_BRBD_calendar_versions() }, // Brazil business days: ANBIMA

				{ "MXMC", Mexico::make_MXMC_calendar_versions() }, // Mexico City: CNBV

				{ "JPTO", Japan::make_JPTO_calendar_versions() }, // Tokyo: Bank of Japan business days (the national holidays and 31 December to 3 January): TONA publication

				{ "ILS-SHIR", Israel::make_SHIR_calendar_versions() }, // SHIR publication: the dates announced by the Bank of Israel (one of the few FpML codes which name a rate and not a place)

				{ "ZAJO", gregorian::static_data::_locate_calendar_versions("Africa/Johannesburg") }, // Johannesburg: so far the same days as the public holidays in South Africa (ZARONIA is published on exactly these days)

				{ "AUSY", Australia::make_AUSY_calendar_versions() }, // Sydney: the public holidays in New South Wales and the NSW Bank Holiday
				{ "AUME", gregorian::static_data::_locate_calendar_versions("Australia/Melbourne") }, // Melbourne: the same days as the public holidays in Victoria
				// (AONIA is published when banks are open in Sydney or Melbourne, so on the business days of AUSY & AUME)

				{ "NZBD", New_Zealand::make_NZBD_calendar_versions() }, // New Zealand Business Day (from its adoption on 28 April 2025): the national public holidays
				{ "NZAU", gregorian::static_data::_locate_calendar_versions("Pacific/Auckland") }, // Auckland: the same days as the public holidays there (the national ones and Auckland Anniversary Day)
				{ "NZWE", gregorian::static_data::_locate_calendar_versions("Pacific/Wellington") }, // Wellington: the same days as the public holidays there (the national ones and Wellington Anniversary Day)
				{ "NZ/OCR", New_Zealand::make_OCR_calendar_versions() } // OCR Compound Index publication: NZBD from 2026, but its history is different - not an FpML code
			};

			for (auto& [business_center, versions] : registry)
				gregorian::static_data::_registry::remove_duplicate_versions(versions);

			return registry;
		}

		static auto _get_calendar_registry() -> const calendar_registry&
		{
			static const auto registry = _make_calendar_registry();
			return registry;
		}


		auto locate_calendar(string_view business_center, year_month_day as_of_date) -> const gregorian::calendar&
		{
			return gregorian::static_data::_registry::locate_calendar(_get_calendar_registry(), business_center, as_of_date);
		}

	}

}
