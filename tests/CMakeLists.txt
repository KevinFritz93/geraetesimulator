find_package(Qt6 REQUIRED COMPONENTS Test)

add_executable(test_device_state_machine
    test_device_state_machine.cpp
)

set_target_properties(test_device_state_machine PROPERTIES AUTOMOC ON)

target_link_libraries(test_device_state_machine PRIVATE core Qt6::Test)

target_compile_options(test_device_state_machine PRIVATE -Wall -Wextra -Wpedantic)

add_test(NAME device_state_machine COMMAND test_device_state_machine)