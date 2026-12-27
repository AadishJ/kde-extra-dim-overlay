cmake_minimum_required(VERSION 3.20)
project(kde-extra-dim-overlay VERSION 1.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
include(GNUInstallDirs)
find_package(Qt6 REQUIRED COMPONENTS Widgets DBus)
find_package(KF6GlobalAccel REQUIRED)
find_package(LayerShellQt REQUIRED)

add_executable(${PROJECT_NAME} code/main.cpp code/Config.cpp code/Overlay.cpp
    code/LevelIndicator.cpp code/Controller.cpp code/PowerDevil.cpp)
target_link_libraries(${PROJECT_NAME} Qt6::Widgets Qt6::DBus KF6::GlobalAccel LayerShellQt::Interface)
target_compile_definitions(${PROJECT_NAME} PRIVATE
    CONFIG_TEMPLATE="${CMAKE_INSTALL_FULL_DATADIR}/${PROJECT_NAME}/default.conf")

install(TARGETS ${PROJECT_NAME})
install(FILES data/default.conf DESTINATION ${CMAKE_INSTALL_DATADIR}/${PROJECT_NAME})
configure_file(data/service.in ${PROJECT_NAME}.service @ONLY)
install(FILES ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.service DESTINATION lib/systemd/user)
