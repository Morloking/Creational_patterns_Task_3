cmake_minimum_required (VERSION 3.22)

project(homework_3)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(homework_3
main.cpp
sql_query_builder.h
sql_query_builder.cpp
sql_query_builder_custom.h
sql_query_builder_custom.cpp
)

