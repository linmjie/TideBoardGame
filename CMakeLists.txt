cmake_minimum_required(VERSION 3.16)

project(TideBoardGame VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appTideBoardGame
    main.cpp
)

qt_add_qml_module(appTideBoardGame
    URI TideBoardGame
    QML_FILES
        Main.qml
        Board.qml

    RESOURCES
        assets/images/tile.png
        assets/images/tile_clicking.png
        assets/images/tile_select.png
        assets/images/move_dot.png
        assets/images/tile_clicked.png

        assets/images/black_pawn.png
        assets/images/black_knight.png
        assets/images/black_rook.png
        assets/images/black_officer.png
        assets/images/black_general.png

        assets/images/white_pawn.png
        assets/images/white_knight.png
        assets/images/white_rook.png
        assets/images/white_officer.png
        assets/images/white_general.png

SOURCES board/Board.cpp board/board.h board/BoardUtil.cpp board/MoveGen.cpp
SOURCES controlledboard.h controlledboard.cpp
SOURCES logger.h logger.cpp
SOURCES util.h util.cpp
SOURCES boardwrapper.h boardwrapper.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appTideBoardGame PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appTideBoardGame
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appTideBoardGame
    PRIVATE Qt6::Quick
)

include(GNUInstallDirs)
install(TARGETS appTideBoardGame
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
