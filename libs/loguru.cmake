add_library(loguru STATIC)
set(LOGURU_INCLUDE_DIRS ${CMAKE_CURRENT_LIST_DIR}/loguru)

target_include_directories(loguru
    PRIVATE ${LOGURU_INCLUDE_DIRS}
)

target_sources(loguru
    PRIVATE ${CMAKE_CURRENT_LIST_DIR}/loguru/loguru.cpp
)