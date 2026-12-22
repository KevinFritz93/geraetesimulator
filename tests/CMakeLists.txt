find_package(Qt6 REQUIRED COMPONENTS Test Qml)

# Test 1: Zustandsautomat (core)
add_executable(test_device_state_machine
    test_device_state_machine.cpp
)

set_target_properties(test_device_state_machine PROPERTIES AUTOMOC ON)

target_link_libraries(test_device_state_machine PRIVATE core Qt6::Test)

target_compile_options(test_device_state_machine PRIVATE -Wall -Wextra -Wpedantic)

add_test(NAME device_state_machine COMMAND test_device_state_machine)

# Test 2: DeviceController (app)
add_executable(test_device_controller
    test_device_controller.cpp
    ../app/device_controller.h
    ../app/device_controller.cpp
)

target_include_directories(test_device_controller PRIVATE ../app)

target_link_libraries(test_device_controller PRIVATE core Qt6::Qml Qt6::Test)

target_compile_options(test_device_controller PRIVATE -Wall -Wextra -Wpedantic)

add_test(NAME device_controller COMMAND test_device_controller)