cmake_minimum_required(VERSION 3.16)
project(EMU65 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick Qml Network)
qt_standard_project_setup()

# Headers with Q_OBJECT must be listed so that AUTOMOC processes them.
set(MOC_HEADERS
    include/debug/aiminspector.h
    include/ui/aim65controller.h
    include/ui/aim65proxy.h
    include/ui/keyboardqtproxy.h
    include/ui/leddisplayqtproxy.h
)

set(SOURCES
    src/main.cpp
    src/debug/aiminspector.cpp
    src/aim65.cpp
    src/iocomponents/channel.cpp
    src/iocomponents/cpuchannel.cpp
    src/iocomponents/iobus.cpp
    src/iocomponents/iochannel.cpp
    src/iocomponents/iocomponent.cpp
    src/iocomponents/iocomponentirq.cpp
    src/iocomponents/leddisplay.cpp
    src/iocomponents/keyboard.cpp
    src/iocomponents/printer.cpp
    src/iocomponents/audiotape.cpp
    src/iocomponents/unmappedmemoryexception.cpp
    src/M6502/cpu.cpp
    src/M6502/M6502.cpp
    src/ui/uiproxy.cpp
    src/ui/uiproxycollection.cpp
    src/ui/keyboardqtproxy.cpp
    src/ui/leddisplayqtproxy.cpp
    src/ui/aim65proxy.cpp
    src/ui/aim65controller.cpp
    src/filehandling/imageloader.cpp
    src/filehandling/fileprinter.cpp
)

qt_add_executable(EMU65 ${SOURCES} ${MOC_HEADERS})

target_include_directories(EMU65 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(EMU65 PRIVATE -Wall -Wextra)
target_compile_definitions(EMU65 PRIVATE EXEC6502)

# QML files are loaded from the filesystem at runtime (CWD/qml/EMU65/).
# Step 2 of the porting plan will migrate these to qt_add_qml_module
# and embed them as Qt resources.
set_source_files_properties(
    qml/EMU65/main.qml
    qml/EMU65/aiminspector.qml
    PROPERTIES QT_QML_SKIP_QMLDIR_ENTRY TRUE
)

target_link_libraries(EMU65 PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Quick
    Qt6::Qml
    Qt6::Network
)
