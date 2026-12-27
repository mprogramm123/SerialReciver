cmake_minimum_required(VERSION 3.16)

project(datareciver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts SerialPort Sql)
# این خط به سی‌میک میگه moc رو بساز ولی خود فایل رو جدا کامپایل نکن:
set_source_files_properties(datagetter.cpp PROPERTIES HEADER_FILE_ONLY TRUE)

add_executable(datareciver
    main.cpp
    datagetter.cpp
)

target_link_libraries(datareciver PRIVATE
    Qt6::Widgets
    Qt6::Charts
    Qt6::SerialPort
    Qt6::Sql
)
