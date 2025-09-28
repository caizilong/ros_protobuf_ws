# ros_protobuf_bridge-extras.cmake
# Catkin extras文件，用于在catkin工作空间中提供插件化支持

# 只在catkin环境中加载
if(NOT CATKIN_DEVEL_PREFIX)
    return()
endif()

# 设置路径变量
set(RosProtobufBridge_INCLUDE_DIRS ${ros_protobuf_bridge_INCLUDE_DIRS})
set(RosProtobufBridge_LIBRARIES ${ros_protobuf_bridge_LIBRARIES})
set(RosProtobufBridge_CMAKE_DIR ${CMAKE_CURRENT_LIST_DIR})

# 包含工具函数（如果存在）
set(UTILS_FILE "${CMAKE_CURRENT_LIST_DIR}/RosProtobufBridgeUtils.cmake")
if(EXISTS ${UTILS_FILE})
    include(${UTILS_FILE})
else()
    # 尝试从源目录加载
    set(UTILS_FILE "${CMAKE_CURRENT_LIST_DIR}/../../src/ros_protobuf_bridge/cmake/RosProtobufBridgeUtils.cmake")
    if(EXISTS ${UTILS_FILE})
        include(${UTILS_FILE})
    endif()
endif()

# 为catkin项目提供便捷函数
function(catkin_add_ros_protobuf_support)
    set(options ENABLE_ALL_MESSAGES)
    set(oneValueArgs TARGET)
    set(multiValueArgs PROTO_FILES)
    cmake_parse_arguments(CARPS "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})
    
    if(NOT CARPS_TARGET)
        message(FATAL_ERROR "catkin_add_ros_protobuf_support: TARGET is required")
    endif()
    
    # 检查是否有setup_ros_protobuf_bridge函数
    if(COMMAND setup_ros_protobuf_bridge)
        if(CARPS_ENABLE_ALL_MESSAGES)
            setup_ros_protobuf_bridge(
                TARGET ${CARPS_TARGET}
                PROTO_FILES ${CARPS_PROTO_FILES}
                ENABLE_CAMERA_MESSAGES
                ENABLE_SENSOR_MESSAGES  
                ENABLE_GEOMETRY_MESSAGES
            )
        else()
            setup_ros_protobuf_bridge(
                TARGET ${CARPS_TARGET}
                PROTO_FILES ${CARPS_PROTO_FILES}
            )
        endif()
    else()
        # 后备方案：手动设置
        target_link_libraries(${CARPS_TARGET} ${RosProtobufBridge_LIBRARIES})
        target_include_directories(${CARPS_TARGET} PRIVATE ${RosProtobufBridge_INCLUDE_DIRS})
        
        message(STATUS "ROS Protobuf Bridge support added to ${CARPS_TARGET} (basic mode)")
    endif()
endfunction()

message(STATUS "ROS Protobuf Bridge catkin extras loaded")# ros_protobuf_bridge-extras.cmake
# Catkin extras文件，用于在catkin工作空间中提供插件化支持

# 只在catkin环境中加载
if(NOT CATKIN_DEVEL_PREFIX)
    return()
endif()

# 设置路径变量
set(RosProtobufBridge_INCLUDE_DIRS ${ros_protobuf_bridge_INCLUDE_DIRS})
set(RosProtobufBridge_LIBRARIES ${ros_protobuf_bridge_LIBRARIES})
set(RosProtobufBridge_CMAKE_DIR ${CMAKE_CURRENT_LIST_DIR})

# 包含工具函数（如果存在）
set(UTILS_FILE "${CMAKE_CURRENT_LIST_DIR}/RosProtobufBridgeUtils.cmake")
if(EXISTS ${UTILS_FILE})
    include(${UTILS_FILE})
else()
    # 尝试从源目录加载
    set(UTILS_FILE "${CMAKE_CURRENT_LIST_DIR}/../../src/ros_protobuf_bridge/cmake/RosProtobufBridgeUtils.cmake")
    if(EXISTS ${UTILS_FILE})
        include(${UTILS_FILE})
    endif()
endif()

# 为catkin项目提供便捷函数
function(catkin_add_ros_protobuf_support)
    set(options ENABLE_ALL_MESSAGES)
    set(oneValueArgs TARGET)
    set(multiValueArgs PROTO_FILES)
    cmake_parse_arguments(CARPS "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})
    
    if(NOT CARPS_TARGET)
        message(FATAL_ERROR "catkin_add_ros_protobuf_support: TARGET is required")
    endif()
    
    # 检查是否有setup_ros_protobuf_bridge函数
    if(COMMAND setup_ros_protobuf_bridge)
        if(CARPS_ENABLE_ALL_MESSAGES)
            setup_ros_protobuf_bridge(
                TARGET ${CARPS_TARGET}
                PROTO_FILES ${CARPS_PROTO_FILES}
                ENABLE_CAMERA_MESSAGES
                ENABLE_SENSOR_MESSAGES  
                ENABLE_GEOMETRY_MESSAGES
            )
        else()
            setup_ros_protobuf_bridge(
                TARGET ${CARPS_TARGET}
                PROTO_FILES ${CARPS_PROTO_FILES}
            )
        endif()
    else()
        # 后备方案：手动设置
        target_link_libraries(${CARPS_TARGET} ${RosProtobufBridge_LIBRARIES})
        target_include_directories(${CARPS_TARGET} PRIVATE ${RosProtobufBridge_INCLUDE_DIRS})
        
        message(STATUS "ROS Protobuf Bridge support added to ${CARPS_TARGET} (basic mode)")
    endif()
endfunction()

message(STATUS "ROS Protobuf Bridge catkin extras loaded")