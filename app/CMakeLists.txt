qt_add_executable(geraetesimulator_app
    main.cpp
)

qt_add_qml_module(geraetesimulator_app
    URI Geraetesimulator
    VERSION 1.0
    QML_FILES
        Main.qml
    SOURCES            # neu
        device_controller.h      # neu
        device_controller.cpp    # neu
)

target_link_libraries(geraetesimulator_app
    PRIVATE
        Qt6::Quick
        core
)