cmake_minimum_required(VERSION 3.16)

project(proyecto_final_info VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Multimedia)

set(PROJECT_SOURCES
        main.cpp
        GameAudio.h GameAudio.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        game_assets.qrc
        Agent.h Agent.cpp
        agentTypes.h
        Attack.h Attack.cpp
        BoneAttack.h BoneAttack.cpp
        BoxAttack.h BoxAttack.cpp
        Character.h Character.cpp
        GameplayConfig.h
        Item.h Item.cpp
        LateralPhysicsMotor.h LateralPhysicsMotor.cpp
        LateralPlayer.h LateralPlayer.cpp
        Level1GameWidget.h Level1GameWidget.cpp
        Level2GameWidget.h Level2GameWidget.cpp
        MarkovPredictor.h MarkovPredictor.cpp
        Parry.h Parry.cpp
        PhysicsMotor.h PhysicsMotor.cpp
        PlanarPhysicsMotor.h PlanarPhysicsMotor.cpp
        Player.h Player.cpp
        Projectile.h Projectile.cpp
        ProjectileAttack.h ProjectileAttack.cpp
        QLearning.h QLearning.cpp
        Roll.h Roll.cpp
        Silbon.h Silbon.cpp
        StatusEffect.h StatusEffect.cpp
        Tureco.h Tureco.cpp
        PlanarPlayer.h PlanarPlayer.cpp
        Errant.h Errant.cpp
        WaveSpawner.h WaveSpawner.cpp
        PlanarWorld.h PlanarWorld.cpp
        Doppel.h Doppel.cpp
        ArcAttack.h ArcAttack.cpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(proyecto_final_info
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET proyecto_final_info APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(proyecto_final_info SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(proyecto_final_info
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(proyecto_final_info PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Multimedia)

target_include_directories(proyecto_final_info PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.proyecto_final_info)
endif()
set_target_properties(proyecto_final_info PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS proyecto_final_info
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(proyecto_final_info)
endif()
