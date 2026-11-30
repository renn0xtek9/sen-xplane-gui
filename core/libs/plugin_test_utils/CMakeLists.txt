add_library(
    plugin_test_utils
    INTERFACE
)
target_include_directories(
    plugin_test_utils INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/public>
)
target_link_libraries(
    plugin_test_utils
    INTERFACE hmi::plugin_interface
              Qt6::Core
)

add_library(
    hmi::plugin_test_utils
    ALIAS
    plugin_test_utils
)
