cmake_minimum_required(VERSION 4.1)
project(MikeListInstaller)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        Network
        REQUIRED)

add_executable(MikeListInstaller
        main.cpp
        InstallerUI/InstallerUI.cpp
        InstallerUI/InstallerUI.h
        resources.qrc
        MikeListInstaller.rc
        InstallerUI/InstallWorker.cpp
        InstallerUI/InstallWorker.h
)

target_link_libraries(MikeListInstaller
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt6::Network
)

set_target_properties(MikeListInstaller PROPERTIES WIN32_EXECUTABLE ON)

if(WIN32)
    # 获取 Qt bin 目录的可靠方式
    get_target_property(_qt_bin_dir Qt6::Core LOCATION)
    get_filename_component(_qt_bin_dir "${_qt_bin_dir}" DIRECTORY)

    add_custom_command(TARGET MikeListInstaller POST_BUILD
            # 1. 明确设置工作目录
            WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
            # 2. 简化命令调用，直接使用绝对路径（你图片中写死的路径也可以，但最好去掉多余引号）
            COMMAND "${_qt_bin_dir}/windeployqt.exe"
            --no-compiler-runtime
            "$<TARGET_FILE:MikeListInstaller>"
            COMMENT "正在为安装器自动拷贝 Qt 依赖库..."
    )
endif()