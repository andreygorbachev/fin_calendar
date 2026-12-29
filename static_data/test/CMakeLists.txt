project("${PROJECT_NAME}_test" LANGUAGES CXX)

add_executable(${PROJECT_NAME}
  locate_calendar_test.cpp
  employment_situation_publication_day_holiday_test.cpp
  USA_test.cpp
  Brazil_test.cpp
  Mexico_test.cpp
  Switzerland_test.cpp
  Australia_test.cpp
  New_Zealand_test.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE
  fin-calendar_static-data
  fin-calendar_business-day-convention
  calendar_static-data
  GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME})
