add_executable(gearc main.cpp unit.cpp)

add_library(lexer STATIC lexer/token.cpp lexer/lexer.cpp)
target_include_directories(lexer PUBLIC ${CMAKE_SOURCE_DIR}/src)

add_library(parser STATIC parser/nodes.cpp parser/parser.cpp parser/expr.cpp)
target_include_directories(parser PUBLIC ${CMAKE_SOURCE_DIR}/src)

add_library(symantic STATIC symantic/analyze.cpp symantic/tables.cpp)
target_include_directories(symantic PUBLIC ${CMAKE_SOURCE_DIR}/src)

add_library(representation STATIC TAC/translator.cpp)
target_include_directories(representation PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(gearc PUBLIC lexer parser symantic representation)
