# project "fin-calendar_static-data"

add_library(${PROJECT_NAME}
  EU.cpp
  UK.cpp
  USA.cpp
  Japan.cpp
  Canada.cpp
  Brazil.cpp
  Mexico.cpp
  Israel.cpp
  Switzerland.cpp
  Sweden.cpp
  Norway.cpp
  Australia.cpp
  New_Zealand.cpp
  makers.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ../include
)

# to make IDE to show this file as part of the project
target_sources(${PROJECT_NAME} PRIVATE
  ../include/fin_calendar/static_data.h
  ../include/fin_calendar/employment_situation_publication_day_holiday.h
  makers.h
)

# to show it in IDE with the .cpp files, and not with the public headers
source_group("Source Files" FILES makers.h)

target_link_libraries(${PROJECT_NAME}
  PUBLIC
    calendar
  PRIVATE
    fin-calendar_business-day-convention
    calendar_static-data
    calendar_static-data_registry
)
