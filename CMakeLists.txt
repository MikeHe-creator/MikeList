cmake_minimum_required(VERSION 3.16)
project(untitled)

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

add_executable(untitled main.cpp
        MikeListUI/MikeListUI.cpp
        MikeListUI/MikeListUI.h
        resources.qrc
        MikeList.rc
        MikeDataMG/MikeListData.cpp
        MikeDataMG/MikeListData.h
        MikeListUI/ItemCardWidget.cpp
        MikeListUI/ItemCardWidget.h
        MikeListUI/imgDownloarder.cpp
        MikeListUI/imgDownloarder.h
        MikeListUI/newItemAdd.cpp
        MikeListUI/newItemAdd.h
        MikeDataMG/newaddmotify.cpp
        MikeDataMG/newaddmotify.h
        MikeDataMG/data_output.cpp
        MikeDataMG/data_output.h
        customMessageHandler.cpp
)

target_link_libraries(untitled
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt6::Network
)

set_target_properties(untitled PROPERTIES WIN32_EXECUTABLE ON)
#add_subdirectory(MikeListInstaller) #Windows 自定义安装器项目

add_custom_command(TARGET untitled POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        "$<TARGET_FILE:untitled>"
        "$<TARGET_FILE_DIR:untitled>/MikeList.exe"
        COMMENT "正在将 untitled.exe 复制并更名为 MikeList.exe..."
)

if(UNIX AND NOT APPLE)
    install(TARGETS untitled DESTINATION /opt/MikeList/bin)
    install(DIRECTORY ${CMAKE_SOURCE_DIR}/pd_catdata DESTINATION /opt/MikeList)
    install(FILES ${CMAKE_SOURCE_DIR}/pd_catdata/pypath.ini DESTINATION /opt/MikeList/bin)
    install(FILES ${CMAKE_SOURCE_DIR}/MikeList.png
            DESTINATION /usr/share/icons/hicolor/256x256/apps)

    install(FILES ${CMAKE_SOURCE_DIR}/mikelist.desktop
            DESTINATION /usr/share/applications)
    set(CPACK_GENERATOR "DEB")
    set(CPACK_PACKAGE_NAME "mikelist")
    set(CPACK_SET_DESTDIR ON)
    set(CPACK_INSTALL_PREFIX "/")
    set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS OFF)
    set(CPACK_PACKAGE_VERSION "1.0.0")
    set(CPACK_PACKAGE_CONTACT "Mike")

    include(CPack)
endif()





