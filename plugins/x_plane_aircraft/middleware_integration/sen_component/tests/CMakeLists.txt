find_package(
    Qt6
    REQUIRED
    COMPONENTS Test
)

qt_add_executable(
    x_plane_plugin_sen_component_test
    main.cpp
)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

target_include_directories(
    x_plane_plugin_sen_component_test PRIVATE ${PROJECT_SOURCE_DIR}/third_party/x_plane_node/src
)

target_link_libraries(
    x_plane_plugin_sen_component_test
    PRIVATE sen::kernel
            Qt6::Test
            x_plane_plugin_sen_component
            x_plane_node
)

add_test(NAME x_plane_plugin_sen_component_test COMMAND x_plane_plugin_sen_component_test)

set(SEN_TEST_LIBRARY_PATH "/opt/sen/0.6.0/lib:/opt/sen/0.6.0/bin")

set_tests_properties(
    x_plane_plugin_sen_component_test
    PROPERTIES ENVIRONMENT
               "LD_LIBRARY_PATH=${SEN_TEST_LIBRARY_PATH}"
)
