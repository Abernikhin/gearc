add_executable(gearc main.cpp unit.cpp)

add_library(lexer STATIC lexer/token.cpp lexer/lexer.cpp)
target_include_directories(lexer PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(gearc PUBLIC lexer)
