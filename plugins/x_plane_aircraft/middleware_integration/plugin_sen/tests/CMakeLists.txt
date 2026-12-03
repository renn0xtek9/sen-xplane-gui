qt_add_executable(
    x_plane_aircraft_plugin_test
    aircraftplugin_test.cpp
)
find_package(
    Qt6
    REQUIRED
    COMPONENTS Test
)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

target_link_libraries(
    x_plane_aircraft_plugin_test
    PRIVATE Qt6::Core
            Qt::Test
            hmi::plugin_sen
            hmi::plugin_test_utils
            x_plane_plugin_sen_component
            x_plane_plugin_ui
)

add_dependencies(
    x_plane_aircraft_plugin_test
    x_plane_aircraft_plugin
)

add_test(NAME x_plane_aircraft_plugin_test COMMAND x_plane_aircraft_plugin_test)

set_tests_properties(
    x_plane_aircraft_plugin_test
    PROPERTIES ENVIRONMENT
               "X_PLANE_AIRCRAFT_PLUGIN=$<TARGET_FILE:x_plane_aircraft_plugin>"
)
