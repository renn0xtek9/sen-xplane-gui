qt_add_library(
    x_plane_plugin_ui
    STATIC
    aircraft_frontend.cpp
    public/x_plane_aircraft_hmi/aircraft_frontend.h
    public/x_plane_aircraft_hmi/aircraft_frontend_interface.h
)

qt_add_qml_module(
    x_plane_plugin_ui
    URI
    XPlaneAircraft
    VERSION
    1.0
    OUTPUT_DIRECTORY
    "${PROJECT_BINARY_DIR}/XPlaneAircraft"
    SOURCES
    public/x_plane_aircraft_hmi/aircraft_frontend.h
)

set_target_properties(
    x_plane_plugin_uiplugin
    PROPERTIES POSITION_INDEPENDENT_CODE
               ON
)

target_include_directories(
    x_plane_plugin_ui
    PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/public>
    PRIVATE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/public/x_plane_aircraft_hmi>
)

target_link_libraries(
    x_plane_plugin_ui
    PRIVATE hmi::plugin_interface
            Qt6::Core
)

qt_add_resources(
    x_plane_plugin_ui
    aircraft_qml
    PREFIX
    "/aircraft"
    FILES
    AircraftPanel.qml
    AltitudeGraph.qml
)

set_target_properties(
    x_plane_plugin_ui
    PROPERTIES POSITION_INDEPENDENT_CODE
               ON
               LIBRARY_OUTPUT_DIRECTORY
               "${PROJECT_BINARY_DIR}/plugins"
)

# Always enter the tests dir (validation must always be built.)
add_subdirectory(tests)
