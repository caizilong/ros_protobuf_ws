# FindRosProtobufBridge.cmake
# CMake模块用于查找ROS Protobuf Bridge库
#
# 使用方法:
#   find_package(RosProtobufBridge REQUIRED)
#   
# 定义的变量:
#   RosProtobufBridge_FOUND - 如果找到库则为TRUE
#   RosProtobufBridge_INCLUDE_DIRS - 包含目录
#   RosProtobufBridge_LIBRARIES - 链接库
#   RosProtobufBridge_CMAKE_DIR - CMake脚本目录
#
# 定义的函数:
#   add_protobuf_messages() - 添加protobuf消息支持
#   setup_ros_protobuf_bridge() - 设置项目以使用桥接库

cmake_minimum_required(VERSION 3.0.2)

# 查找包路径
find_path(RosProtobufBridge_INCLUDE_DIR
    NAMES ros_protobuf_bridge/message_converter.hpp
    HINTS 
        ${CMAKE_CURRENT_LIST_DIR}/../include
        ${CATKIN_DEVEL_PREFIX}/include
        /opt/ros/${ROS_DISTRO}/include
        ENV ROS_PROTOBUF_BRIDGE_PATH
    PATH_SUFFIXES include
)

# 查找库文件
find_library(RosProtobufBridge_LIBRARY
    NAMES ros_protobuf_bridge
    HINTS
        ${CMAKE_CURRENT_LIST_DIR}/../lib
        ${CATKIN_DEVEL_PREFIX}/lib
        /opt/ros/${ROS_DISTRO}/lib
        ENV ROS_PROTOBUF_BRIDGE_PATH
    PATH_SUFFIXES lib
)

# 查找CMake脚本目录
find_path(RosProtobufBridge_CMAKE_DIR
    NAMES RosProtobufBridgeUtils.cmake
    HINTS
        ${CMAKE_CURRENT_LIST_DIR}
        ${CATKIN_DEVEL_PREFIX}/share/ros_protobuf_bridge/cmake
        /opt/ros/${ROS_DISTRO}/share/ros_protobuf_bridge/cmake
    PATH_SUFFIXES cmake
)

# 设置变量
set(RosProtobufBridge_INCLUDE_DIRS ${RosProtobufBridge_INCLUDE_DIR})
set(RosProtobufBridge_LIBRARIES ${RosProtobufBridge_LIBRARY})

# 包含处理标准参数
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(RosProtobufBridge
    REQUIRED_VARS
        RosProtobufBridge_LIBRARY
        RosProtobufBridge_INCLUDE_DIR
        RosProtobufBridge_CMAKE_DIR
    VERSION_VAR RosProtobufBridge_VERSION
)

# 如果找到库，设置目标和包含工具函数
if(RosProtobufBridge_FOUND)
    # 创建导入的目标
    if(NOT TARGET RosProtobufBridge::ros_protobuf_bridge)
        add_library(RosProtobufBridge::ros_protobuf_bridge UNKNOWN IMPORTED)
        set_target_properties(RosProtobufBridge::ros_protobuf_bridge PROPERTIES
            IMPORTED_LOCATION "${RosProtobufBridge_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${RosProtobufBridge_INCLUDE_DIRS}"
        )
    endif()
    
    # 包含工具函数
    include("${RosProtobufBridge_CMAKE_DIR}/RosProtobufBridgeUtils.cmake")
    
    # 设置必要的依赖
    find_package(Protobuf REQUIRED)
    find_package(catkin REQUIRED COMPONENTS 
        roscpp 
        std_msgs 
        sensor_msgs 
        geometry_msgs
    )
endif()

# 标记为高级变量（在CMake GUI中隐藏）
mark_as_advanced(
    RosProtobufBridge_INCLUDE_DIR
    RosProtobufBridge_LIBRARY
    RosProtobufBridge_CMAKE_DIR
)# FindRosProtobufBridge.cmake
# CMake模块用于查找ROS Protobuf Bridge库
#
# 使用方法:
#   find_package(RosProtobufBridge REQUIRED)
#   
# 定义的变量:
#   RosProtobufBridge_FOUND - 如果找到库则为TRUE
#   RosProtobufBridge_INCLUDE_DIRS - 包含目录
#   RosProtobufBridge_LIBRARIES - 链接库
#   RosProtobufBridge_CMAKE_DIR - CMake脚本目录
#
# 定义的函数:
#   add_protobuf_messages() - 添加protobuf消息支持
#   setup_ros_protobuf_bridge() - 设置项目以使用桥接库

cmake_minimum_required(VERSION 3.0.2)

# 查找包路径
find_path(RosProtobufBridge_INCLUDE_DIR
    NAMES ros_protobuf_bridge/message_converter.hpp
    HINTS 
        ${CMAKE_CURRENT_LIST_DIR}/../include
        ${CATKIN_DEVEL_PREFIX}/include
        /opt/ros/${ROS_DISTRO}/include
        ENV ROS_PROTOBUF_BRIDGE_PATH
    PATH_SUFFIXES include
)

# 查找库文件
find_library(RosProtobufBridge_LIBRARY
    NAMES ros_protobuf_bridge
    HINTS
        ${CMAKE_CURRENT_LIST_DIR}/../lib
        ${CATKIN_DEVEL_PREFIX}/lib
        /opt/ros/${ROS_DISTRO}/lib
        ENV ROS_PROTOBUF_BRIDGE_PATH
    PATH_SUFFIXES lib
)

# 查找CMake脚本目录
find_path(RosProtobufBridge_CMAKE_DIR
    NAMES RosProtobufBridgeUtils.cmake
    HINTS
        ${CMAKE_CURRENT_LIST_DIR}
        ${CATKIN_DEVEL_PREFIX}/share/ros_protobuf_bridge/cmake
        /opt/ros/${ROS_DISTRO}/share/ros_protobuf_bridge/cmake
    PATH_SUFFIXES cmake
)

# 设置变量
set(RosProtobufBridge_INCLUDE_DIRS ${RosProtobufBridge_INCLUDE_DIR})
set(RosProtobufBridge_LIBRARIES ${RosProtobufBridge_LIBRARY})

# 包含处理标准参数
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(RosProtobufBridge
    REQUIRED_VARS
        RosProtobufBridge_LIBRARY
        RosProtobufBridge_INCLUDE_DIR
        RosProtobufBridge_CMAKE_DIR
    VERSION_VAR RosProtobufBridge_VERSION
)

# 如果找到库，设置目标和包含工具函数
if(RosProtobufBridge_FOUND)
    # 创建导入的目标
    if(NOT TARGET RosProtobufBridge::ros_protobuf_bridge)
        add_library(RosProtobufBridge::ros_protobuf_bridge UNKNOWN IMPORTED)
        set_target_properties(RosProtobufBridge::ros_protobuf_bridge PROPERTIES
            IMPORTED_LOCATION "${RosProtobufBridge_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${RosProtobufBridge_INCLUDE_DIRS}"
        )
    endif()
    
    # 包含工具函数
    include("${RosProtobufBridge_CMAKE_DIR}/RosProtobufBridgeUtils.cmake")
    
    # 设置必要的依赖
    find_package(Protobuf REQUIRED)
    find_package(catkin REQUIRED COMPONENTS 
        roscpp 
        std_msgs 
        sensor_msgs 
        geometry_msgs
    )
endif()

# 标记为高级变量（在CMake GUI中隐藏）
mark_as_advanced(
    RosProtobufBridge_INCLUDE_DIR
    RosProtobufBridge_LIBRARY
    RosProtobufBridge_CMAKE_DIR
)