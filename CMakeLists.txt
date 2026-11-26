cmake_minimum_required(VERSION 3.16)
project(SpaControlSystem VERSION 1.0 LANGUAGES CXX)

list(APPEND CMAKE_PREFIX_PATH
        "/opt/homebrew/opt/qt"
        "/opt/homebrew/opt/qt6"
        "/opt/homebrew/Cellar/qtbase/6.12.0_2"
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

# ЯВНЫЙ СПИСОК ВСЕХ ФАЙЛОВ ИСХОДНОГО КОДА:
set(PROJECT_SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/models/Person.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/models/Client.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/models/Employee.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/models/Service.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/models/SpaPackage.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/models/Room.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/models/InventoryItem.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/models/Appointment.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/core/FileManager.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/core/SpaSystem.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/MainWindow.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/AddAppointmentDialog.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/SpaPackageBuilderDialog.cpp
)

set(PROJECT_HEADERS
        ${CMAKE_CURRENT_SOURCE_DIR}/include/models/Person.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/models/Client.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/models/Employee.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/models/Service.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/models/SpaPackage.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/models/Room.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/models/InventoryItem.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/models/Appointment.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/core/Exceptions.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/core/Repository.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/core/FileManager.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/core/SpaSystem.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/ui/MainWindow.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/ui/AddAppointmentDialog.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/ui/SpaPackageBuilderDialog.h
)

add_executable(${PROJECT_NAME}
        ${PROJECT_SOURCES}
        ${PROJECT_HEADERS}
)

target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        /opt/homebrew/Cellar/qtbase/6.12.0_2/include
        /opt/homebrew/Cellar/qtbase/6.12.0_2/include/QtWidgets
        /opt/homebrew/Cellar/qtbase/6.12.0_2/include/QtCore
        /opt/homebrew/Cellar/qtbase/6.12.0_2/include/QtGui
)

target_link_libraries(${PROJECT_NAME} PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/data DESTINATION ${CMAKE_BINARY_DIR})