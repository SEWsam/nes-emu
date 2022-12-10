add_library(LOGURU STATIC)
set(LOGURU_INCLUDE_DIRS ${CMAKE_CURRENT_LIST_DIR}/loguru)

target_include_directories(LOGURU
    PRIVATE ${LOGURU_INCLUDE_DIRS}
)

target_sources(LOGURU
    PRIVATE ${CMAKE_CURRENT_LIST_DIR}/loguru/loguru.cpp
)