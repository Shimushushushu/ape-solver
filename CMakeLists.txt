cmake_minimum_required(VERSION 3.12)
set(CMAKE_EXPORT_COMPILE_COMMANDS 1)

project(ffee)

include(CTest)
find_package(Eigen3 3.4 REQUIRED NO_MODULE)
find_package(fmt REQUIRED)

file(GLOB MAIN_SOURCE "src/main.cc")
file(GLOB_RECURSE SOURCES "src/*.cc")
list(REMOVE_ITEM SOURCES ${MAIN_SOURCE})

add_library(ffee ${SOURCES})
target_include_directories(ffee PUBLIC include)
target_link_libraries(ffee Eigen3::Eigen)
target_link_libraries(ffee fmt::fmt)
target_compile_features(ffee PUBLIC cxx_std_20)

add_executable(ffee_main ${MAIN_SOURCE})
target_link_libraries(ffee_main ffee)
target_link_libraries(ffee_main Eigen3::Eigen)
target_link_libraries(ffee_main fmt::fmt)

function(add_ffee_test FILE)
  string(REPLACE "/" "." TARGET_NAME ${FILE})
  string(REPLACE "_test.cc" "" TARGET_NAME ${TARGET_NAME})
  string(REPLACE "test" "ffee" TARGET_NAME ${TARGET_NAME})
  add_executable(${TARGET_NAME} ${FILE})
  target_link_libraries(${TARGET_NAME} ffee)
  add_test(NAME ${TARGET_NAME} COMMAND ${TARGET_NAME})
endfunction()

add_ffee_test(test/iterator/cartesian_iterator_test.cc)
add_ffee_test(test/quadrature/gauss_lobatto_test.cc)
add_ffee_test(test/riemann/hllc_test.cc)
add_ffee_test(test/shape_function/lagrange_test.cc)
add_ffee_test(test/ad_expression_test.cc)
add_ffee_test(test/integer_math_test.cc)