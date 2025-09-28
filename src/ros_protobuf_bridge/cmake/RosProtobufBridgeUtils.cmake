# RosProtobufBridgeUtils.cmake
# ROS Protobuf Bridge的CMake工具函数集合

# 检查是否已经包含
if(ROS_PROTOBUF_BRIDGE_UTILS_INCLUDED)
    return()
endif()
set(ROS_PROTOBUF_BRIDGE_UTILS_INCLUDED TRUE)

#
# 为项目添加Protobuf消息支持
# 
# 用法:
#   add_protobuf_messages(
#       TARGET target_name
#       PROTO_FILES file1.proto file2.proto ...
#       [PROTO_PATH path/to/proto/files]
#       [INCLUDE_SYSTEM_PROTOS]
#   )
#
function(add_protobuf_messages)
    # 解析参数
    set(options INCLUDE_SYSTEM_PROTOS)
    set(oneValueArgs TARGET PROTO_PATH)
    set(multiValueArgs PROTO_FILES)
    cmake_parse_arguments(APM "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})
    
    # 验证必需参数
    if(NOT APM_TARGET)
        message(FATAL_ERROR "add_protobuf_messages: TARGET is required")
    endif()
    
    if(NOT APM_PROTO_FILES)
        message(FATAL_ERROR "add_protobuf_messages: PROTO_FILES is required")
    endif()
    
    # 设置proto文件路径
    if(NOT APM_PROTO_PATH)
        set(APM_PROTO_PATH ${CMAKE_CURRENT_SOURCE_DIR}/proto)
    endif()
    
    # 构建完整的proto文件路径列表
    set(FULL_PROTO_FILES)
    foreach(proto_file ${APM_PROTO_FILES})
        if(IS_ABSOLUTE ${proto_file})
            list(APPEND FULL_PROTO_FILES ${proto_file})
        else()
            list(APPEND FULL_PROTO_FILES ${APM_PROTO_PATH}/${proto_file})
        endif()
    endforeach()
    
    # 生成protobuf C++代码
    protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS ${FULL_PROTO_FILES})
    
    # 如果包含系统proto文件，添加ROS Protobuf Bridge的proto文件
    if(APM_INCLUDE_SYSTEM_PROTOS)
        # 查找系统proto文件
        find_path(SYSTEM_PROTO_PATH
            NAMES geometry.proto sensor.proto camera.proto
            HINTS 
                ${RosProtobufBridge_CMAKE_DIR}/../proto
                ${CMAKE_CURRENT_LIST_DIR}/../proto
            NO_DEFAULT_PATH
        )
        
        if(SYSTEM_PROTO_PATH)
            file(GLOB SYSTEM_PROTO_FILES "${SYSTEM_PROTO_PATH}/*.proto")
            protobuf_generate_cpp(SYSTEM_PROTO_SRCS SYSTEM_PROTO_HDRS ${SYSTEM_PROTO_FILES})
            list(APPEND PROTO_SRCS ${SYSTEM_PROTO_SRCS})
            list(APPEND PROTO_HDRS ${SYSTEM_PROTO_HDRS})
        endif()
    endif()
    
    # 将生成的源文件添加到目标
    target_sources(${APM_TARGET} PRIVATE ${PROTO_SRCS})
    
    # 添加包含目录
    target_include_directories(${APM_TARGET} PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
    
    # 输出信息
    message(STATUS "Added ${list_length} protobuf files to target ${APM_TARGET}")
    
    # 设置目标属性以便其他函数使用
    set_target_properties(${APM_TARGET} PROPERTIES
        ROS_PROTOBUF_BRIDGE_PROTO_SRCS "${PROTO_SRCS}"
        ROS_PROTOBUF_BRIDGE_PROTO_HDRS "${PROTO_HDRS}"
    )
endfunction()

#
# 为项目设置ROS Protobuf Bridge支持
#
# 用法:
#   setup_ros_protobuf_bridge(
#       TARGET target_name
#       [PROTO_FILES file1.proto file2.proto ...]
#       [ENABLE_CAMERA_MESSAGES]
#       [ENABLE_SENSOR_MESSAGES] 
#       [ENABLE_GEOMETRY_MESSAGES]
#       [CUSTOM_PROTO_PATH path/to/custom/protos]
#   )
#
function(setup_ros_protobuf_bridge)
    # 解析参数
    set(options ENABLE_CAMERA_MESSAGES ENABLE_SENSOR_MESSAGES ENABLE_GEOMETRY_MESSAGES)
    set(oneValueArgs TARGET CUSTOM_PROTO_PATH)
    set(multiValueArgs PROTO_FILES)
    cmake_parse_arguments(SRPB "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})
    
    # 验证必需参数
    if(NOT SRPB_TARGET)
        message(FATAL_ERROR "setup_ros_protobuf_bridge: TARGET is required")
    endif()
    
    # 检查目标是否存在
    if(NOT TARGET ${SRPB_TARGET})
        message(FATAL_ERROR "setup_ros_protobuf_bridge: Target ${SRPB_TARGET} does not exist")
    endif()
    
    # 链接ROS Protobuf Bridge库
    target_link_libraries(${SRPB_TARGET} 
        ${RosProtobufBridge_LIBRARIES}
        ${PROTOBUF_LIBRARIES}
        ${catkin_LIBRARIES}
    )
    
    # 添加包含目录
    target_include_directories(${SRPB_TARGET} PRIVATE 
        ${RosProtobufBridge_INCLUDE_DIRS}
        ${PROTOBUF_INCLUDE_DIRS}
        ${catkin_INCLUDE_DIRS}
    )
    
    # 根据选项添加系统proto文件
    set(SYSTEM_PROTOS)
    if(SRPB_ENABLE_GEOMETRY_MESSAGES)
        list(APPEND SYSTEM_PROTOS geometry.proto)
    endif()
    if(SRPB_ENABLE_SENSOR_MESSAGES)
        list(APPEND SYSTEM_PROTOS sensor.proto)
    endif()
    if(SRPB_ENABLE_CAMERA_MESSAGES)
        list(APPEND SYSTEM_PROTOS camera.proto)
    endif()
    
    # 合并用户自定义proto文件
    if(SRPB_PROTO_FILES)
        list(APPEND SYSTEM_PROTOS ${SRPB_PROTO_FILES})
    endif()
    
    # 如果有proto文件需要处理
    if(SYSTEM_PROTOS)
        # 设置proto路径
        set(PROTO_PATH ${CMAKE_CURRENT_SOURCE_DIR}/proto)
        if(SRPB_CUSTOM_PROTO_PATH)
            set(PROTO_PATH ${SRPB_CUSTOM_PROTO_PATH})
        endif()
        
        # 添加protobuf消息支持
        add_protobuf_messages(
            TARGET ${SRPB_TARGET}
            PROTO_FILES ${SYSTEM_PROTOS}
            PROTO_PATH ${PROTO_PATH}
            INCLUDE_SYSTEM_PROTOS
        )
    endif()
    
    message(STATUS "ROS Protobuf Bridge setup completed for target: ${SRPB_TARGET}")
endfunction()

#
# 创建一个带有ROS Protobuf Bridge支持的可执行文件
#
# 用法:
#   add_ros_protobuf_executable(
#       NAME executable_name
#       SOURCES source1.cpp source2.cpp ...
#       [PROTO_FILES file1.proto file2.proto ...]
#       [ENABLE_ALL_MESSAGES]
#   )
#
function(add_ros_protobuf_executable)
    # 解析参数
    set(options ENABLE_ALL_MESSAGES)
    set(oneValueArgs NAME)
    set(multiValueArgs SOURCES PROTO_FILES)
    cmake_parse_arguments(ARPE "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})
    
    # 验证参数
    if(NOT ARPE_NAME)
        message(FATAL_ERROR "add_ros_protobuf_executable: NAME is required")
    endif()
    if(NOT ARPE_SOURCES)
        message(FATAL_ERROR "add_ros_protobuf_executable: SOURCES is required")
    endif()
    
    # 创建可执行文件
    add_executable(${ARPE_NAME} ${ARPE_SOURCES})
    
    # 设置ROS Protobuf Bridge支持
    if(ARPE_ENABLE_ALL_MESSAGES)
        setup_ros_protobuf_bridge(
            TARGET ${ARPE_NAME}
            PROTO_FILES ${ARPE_PROTO_FILES}
            ENABLE_CAMERA_MESSAGES
            ENABLE_SENSOR_MESSAGES
            ENABLE_GEOMETRY_MESSAGES
        )
    else()
        setup_ros_protobuf_bridge(
            TARGET ${ARPE_NAME}
            PROTO_FILES ${ARPE_PROTO_FILES}
        )
    endif()
    
    message(STATUS "Created ROS Protobuf executable: ${ARPE_NAME}")
endfunction()

#
# 打印ROS Protobuf Bridge配置信息
#
function(print_ros_protobuf_bridge_info)
    message(STATUS "=== ROS Protobuf Bridge Configuration ===")
    message(STATUS "Include Dirs: ${RosProtobufBridge_INCLUDE_DIRS}")
    message(STATUS "Libraries: ${RosProtobufBridge_LIBRARIES}")
    message(STATUS "CMake Dir: ${RosProtobufBridge_CMAKE_DIR}")
    message(STATUS "Found: ${RosProtobufBridge_FOUND}")
    message(STATUS "========================================")
endfunction()