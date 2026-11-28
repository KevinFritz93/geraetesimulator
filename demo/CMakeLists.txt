add_executable(core_demo
    main.cpp
)

target_link_libraries(core_demo PRIVATE core)

target_compile_options(core_demo PRIVATE -Wall -Wextra -Wpedantic)