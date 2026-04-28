cmake_minimum_required(VERSION 3.20)

project(NetTool)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2. 开启 Qt 自动处理机制 (MOC, UIC, RCC)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# 3. 寻找 Qt 组件
find_package(Qt6 REQUIRED COMPONENTS
        Core
        Gui
        Widgets
        Network
)

# Windows 平台配置
if (WIN32)
    include_directories("D:/Code/Qt/NetTool/3rdparty/Npcap/Include")
    link_directories("D:/Code/Qt/NetTool/3rdparty/Npcap/Lib/x64")
endif()

# 4. 添加源文件
set(PROJECT_SOURCES
        core/mainwindow.cpp
        core/mainwindow.h
        ui/mainwindow.ui
        main.cpp
        drivers/AbstractSniffer.h
        drivers/WinSniffer.cpp
        drivers/WinSniffer.h
        drivers/LinuxSniffer.h
        drivers/SnifferFactory.h
        drivers/LinuxSniffer.cpp
        core/PacketDefinition.h
        core/PacketProcessor.cpp
        core/PacketProcessor.h
        core/DeviceSelectDialog.cpp
        core/DeviceSelectDialog.h
        ui/CaptureTaskForm.cpp
        ui/CaptureTaskForm.h
        core/ProtocolHeader.h
        core/ProtocolHeader.h
        core/ProtocolHeader.cpp
        core/Utils.h
        core/Utils.cpp
        ui/PacketDetailDialog.h
        ui/PacketDetailDialog.cpp
        core/NetConfigDialog.h
        core/NetConfigDialog.cpp
        ui/CommTaskForm.cpp
        ui/CommTaskForm.h
        core/MonitorRule.h
        ui/MonitorSettingsDialog.cpp
        ui/MonitorSettingsDialog.h
        core/TransferProtocol.h
        core/CustomFilterDialog.cpp
        core/CustomFilterDialog.h
        ui/HistoryChartDialog.cpp
        ui/HistoryChartDialog.h
        # 如果有资源文件，加在这里，如 resources.qrc
)

# WIN32 关键字会让程序运行时不弹出黑色的控制台窗口（调试时可以去掉 WIN32）
add_executable(NetTool ${PROJECT_SOURCES})

find_package(Qt6 COMPONENTS Charts REQUIRED)
# 6. 链接 Qt 库
target_link_libraries(NetTool PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Charts
)

if (WIN32)
    target_sources(NetTool PRIVATE NetTool.rc)

    target_link_libraries(NetTool PRIVATE wpcap Packet)
endif()

if (UNIX AND NOT APPLE)
    target_link_libraries(NetTool PRIVATE pcap)
endif()