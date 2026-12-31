# fin-calendar static data

The financial calendars of fin-calendar (`fin-calendar_static-data`), looked up by name with `fin_calendar::static_data::locate_calendar(name, as_of_date)`, which gives the calendar as it was known on that date (every version of a calendar is kept). The names are FpML business center codes (e.g. `GBLO` for London, `EUTA` for TARGET) or, for a calendar which has no FpML code, a name of our own with a `/` (e.g. `US/SOFR`). The calendars of places by law (e.g. `Europe/London`) are in calendar's static data, not here.

The sources of the dates and rules are in the comments of the [.cpp files](src). The conventions (naming, and what a financial calendar is) are in the comments of [static_data.h](include/fin_calendar/static_data.h).

Static data is not authoritative, and it surely has errors. Corrections are welcome (e.g. as an issue on GitHub, with the source). Users who need authoritative data should consult the published schedules (of central banks, market associations and payment systems) cited in the comments of the .cpp files. Where no such schedule was found, a calendar is our best guess, and its comments say so. The years generated from rules (after the last published schedule) can change when something new is announced.
