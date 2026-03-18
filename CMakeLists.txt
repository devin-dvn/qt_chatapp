cmake_minimum_required(VERSION 3.16)

project(qt_chat VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Sql)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appqt_chat
    UserModel.cpp UserModel.h    # 추가
    DatabaseManager.h           # 추가
    main.cpp
)

qt_add_qml_module(appqt_chat
    URI qt_chat
    QML_FILES
        Main.qml
    RESOURCES
        assets/icons/icon_chat.png
        assets/icons/icon_letter.png
        assets/icons/icon_note.png
        assets/icons/icon_settings.png
        SOURCES UserModel.h
        SOURCES UserModel.cpp
        SOURCES DatabaseManager.h
        RESOURCES
        RESOURCES assets/README.txt
)

target_compile_definitions(appqt_chat PRIVATE
    PROJECT_VERSION=\"${PROJECT_VERSION}\"
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appqt_chat PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appqt_chat
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appqt_chat
    PRIVATE Qt6::Quick Qt6::Sql
)

install(TARGETS appqt_chat
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
