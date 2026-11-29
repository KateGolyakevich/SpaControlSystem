cmake_minimum_required(VERSION 3.16)
project(SpaControlSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/qtbase")

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

set(PROJECT_SOURCES
        src/main.cpp
        src/models/Person.cpp
        src/models/Client.cpp
        src/models/Employee.cpp
        src/models/Service.cpp
        src/models/SpaPackage.cpp
        src/models/Room.cpp
        src/models/InventoryItem.cpp
        src/models/Appointment.cpp
        src/core/FileManager.cpp
        src/core/SpaSystem.cpp
        src/ui/MainWindow.cpp
        src/ui/AddAppointmentDialog.cpp
        src/ui/SpaPackageBuilderDialog.cpp
        src/ui/LoginDialog.cpp
)

set(PROJECT_HEADERS
        include/models/Person.h
        include/models/Client.h
        include/models/Employee.h
        include/models/Service.h
        include/models/SpaPackage.h
        include/models/Room.h
        include/models/InventoryItem.h
        include/models/Appointment.h
        include/core/Exceptions.h
        include/core/Repository.h
        include/core/FileManager.h
        include/core/SpaSystem.h
        include/ui/MainWindow.h
        include/ui/AddAppointmentDialog.h
        include/ui/SpaPackageBuilderDialog.h
        include/ui/LoginDialog.h
)

add_executable(${PROJECT_NAME}
        ${PROJECT_SOURCES}
        ${PROJECT_HEADERS}
)

target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
)

get_filename_component(QT_PREFIX "${Qt6_DIR}/../../.." ABSOLUTE)
target_include_directories(${PROJECT_NAME} SYSTEM PRIVATE
        ${QT_PREFIX}/include
        ${QT_PREFIX}/include/QtCore
        ${QT_PREFIX}/include/QtGui
        ${QT_PREFIX}/include/QtWidgets
)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/data DESTINATION ${CMAKE_BINARY_DIR})
