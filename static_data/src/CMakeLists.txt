# project "fin-calendar_static-data"

add_library(${PROJECT_NAME}
  locate_calendar.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ../include
)

# to make IDE to show this file as part of the project
target_sources(${PROJECT_NAME} PRIVATE
  ../include/locate_calendar.h
)

target_link_libraries(${PROJECT_NAME}
  PUBLIC
    calendar
  PRIVATE
    calendar_static-data
)
