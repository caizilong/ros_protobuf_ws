cmake_minimum_required(VERSION 3.0.2)
# 添加策略设置以解决LTO问题
if(POLICY CMP0069)
  cmake_policy(SET CMP0069 NEW)
endif()

project(ros_protobuf_bridge VERSION 1.0.0)

# ================================================================================
# 编译器标准和优化选项
# ================================================================================

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 优化编译选项
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -DNDEBUG")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -ffast-math -funroll-loops")
    # 条件性启用LTO（需要支持）
    include(CheckIPOSupported)
    check_ipo_supported(RESULT ipo_supported OUTPUT ipo_error)
    if(ipo_supported)
        set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
        message(STATUS "Link Time Optimization (LTO) enabled")
    endif()
elseif(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -g3 -Wall -Wextra")
    # 条件性启用Address Sanitizer（可选）
    option(ENABLE_ASAN "Enable AddressSanitizer" OFF)
    if(ENABLE_ASAN)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address")
        set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")
        message(STATUS "AddressSanitizer enabled")
    endif()
else()
    # RelWithDebInfo 或其他类型
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2 -g -DNDEBUG")
endif()

# 基本警告设置
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-unused-parameter")

# 启用位置无关代码 (PIC)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# 预编译头文件支持
option(USE_PRECOMPILED_HEADERS "Use precompiled headers" ON)
if(USE_PRECOMPILED_HEADERS AND CMAKE_VERSION VERSION_GREATER_EQUAL "3.16")
    message(STATUS "Precompiled headers support enabled")
endif()

# ================================================================================
# 依赖包查找和配置
# ================================================================================

# 设置插件化支持选项
option(BUILD_AS_PLUGIN "Build as a plugin for other projects" ON)
option(INSTALL_CMAKE_FILES "Install CMake configuration files" ON)
option(BUILD_EXAMPLES "Build example executables" ON)
option(ENABLE_TESTING "Enable unit testing" OFF)

find_package(catkin REQUIRED COMPONENTS
  roscpp
  std_msgs
  sensor_msgs
  geometry_msgs
)

# Protobuf包查找和验证
find_package(Protobuf REQUIRED)
if(Protobuf_FOUND)
    message(STATUS "Found Protobuf: ${Protobuf_VERSION}")
    include_directories(${PROTOBUF_INCLUDE_DIRS})
else()
    message(FATAL_ERROR "Protobuf not found!")
endif()

catkin_package(
  INCLUDE_DIRS include
  LIBRARIES ros_protobuf_bridge
  CATKIN_DEPENDS roscpp std_msgs sensor_msgs geometry_msgs
  DEPENDS Protobuf
  CFG_EXTRAS ros_protobuf_bridge-extras.cmake
)

# ================================================================================
# 目标建设和优化
# ================================================================================

include_directories(
  include
  ${catkin_INCLUDE_DIRS}
  ${CMAKE_CURRENT_BINARY_DIR}  # 包含生成的protobuf文件
)

# 生成 Protobuf 文件并优化
file(GLOB_RECURSE PROTO_FILES "proto/*.proto")
if(PROTO_FILES)
    list(LENGTH PROTO_FILES PROTO_FILES_COUNT)
    message(STATUS "Found ${PROTO_FILES_COUNT} proto files")
    protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS ${PROTO_FILES})
else()
    message(WARNING "No proto files found in proto/ directory")
endif()

# 主库目标
add_library(ros_protobuf_bridge
  src/bridge_base.cpp
  src/message_converter.cpp
  ${PROTO_SRCS}
)

# 设置目标属性
set_target_properties(ros_protobuf_bridge PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    PUBLIC_HEADER "include/ros_protobuf_bridge/message_converter.hpp;include/ros_protobuf_bridge/bridge_base.hpp;include/ros_protobuf_bridge/utils.hpp"
)

# 预编译头文件支持
if(USE_PRECOMPILED_HEADERS AND CMAKE_VERSION VERSION_GREATER_EQUAL "3.16")
    target_precompile_headers(ros_protobuf_bridge PRIVATE
        <ros/ros.h>
        <memory>
        <vector>
        <string>
        <cstring>
    )
endif()

# 依赖关系配置
add_dependencies(ros_protobuf_bridge 
  ${${PROJECT_NAME}_EXPORTED_TARGETS} 
  ${catkin_EXPORTED_TARGETS}
)

# 链接库配置
target_link_libraries(ros_protobuf_bridge
  ${catkin_LIBRARIES}
  ${PROTOBUF_LIBRARIES}
)

# ================================================================================
# 示例节点构建（可选）
# ================================================================================

if(BUILD_EXAMPLES)
    message(STATUS "Building example executables")
    
    # 用于创建示例执行文件的函数
    function(add_protobuf_example target_name source_file)
        add_executable(${target_name} ${source_file})
        add_dependencies(${target_name} 
            ${${PROJECT_NAME}_EXPORTED_TARGETS} 
            ${catkin_EXPORTED_TARGETS}
        )
        target_link_libraries(${target_name}
            ros_protobuf_bridge
            ${catkin_LIBRARIES}
            ${PROTOBUF_LIBRARIES}
        )
        # 优化设置
        if(CMAKE_BUILD_TYPE STREQUAL "Release")
            set_target_properties(${target_name} PROPERTIES
                INTERPROCEDURAL_OPTIMIZATION TRUE
            )
        endif()
    endfunction()
    
    # 构建示例节点
    add_protobuf_example(protobuf_publisher examples/publisher_node.cpp)
    add_protobuf_example(protobuf_subscriber examples/subscriber_node.cpp)
    add_protobuf_example(camera_publisher examples/camera_publisher.cpp)
    add_protobuf_example(camera_subscriber examples/camera_subscriber.cpp)
    
    # 性能基准测试工具
    add_protobuf_example(performance_benchmark src/performance_benchmark.cpp)
else()
    message(STATUS "Example executables disabled")
endif()

# ========================================
# 插件化配置
# ========================================

if(BUILD_AS_PLUGIN AND INSTALL_CMAKE_FILES)
    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)
    
    # 安装头文件
    install(DIRECTORY include/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        FILES_MATCHING PATTERN "*.hpp"
    )
    
    # 安装库文件
    install(TARGETS ros_protobuf_bridge
        EXPORT RosProtobufBridgeTargets
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )
    
    # 安装proto文件
    install(DIRECTORY proto/
        DESTINATION ${CMAKE_INSTALL_DATADIR}/ros_protobuf_bridge/proto
        FILES_MATCHING PATTERN "*.proto"
    )
    
    # 安装CMake文件
    set(CMAKE_INSTALL_CMAKEDIR ${CMAKE_INSTALL_DATADIR}/ros_protobuf_bridge/cmake)
    
    # 安装查找模块
    install(FILES 
        cmake/FindRosProtobufBridge.cmake
        cmake/RosProtobufBridgeUtils.cmake
        DESTINATION ${CMAKE_INSTALL_CMAKEDIR}
    )
    
    # 生成和安装目标文件
    install(EXPORT RosProtobufBridgeTargets
        FILE RosProtobufBridgeTargets.cmake
        NAMESPACE RosProtobufBridge::
        DESTINATION ${CMAKE_INSTALL_CMAKEDIR}
    )
    
    # 生成配置文件
    configure_package_config_file(
        cmake/RosProtobufBridgeConfig.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/RosProtobufBridgeConfig.cmake
        INSTALL_DESTINATION ${CMAKE_INSTALL_CMAKEDIR}
        PATH_VARS CMAKE_INSTALL_INCLUDEDIR CMAKE_INSTALL_LIBDIR CMAKE_INSTALL_DATADIR
    )
    
    # 生成版本文件
    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/RosProtobufBridgeConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
    )
    
    # 安装配置文件
    install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/RosProtobufBridgeConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/RosProtobufBridgeConfigVersion.cmake
        DESTINATION ${CMAKE_INSTALL_CMAKEDIR}
    )
    
    message(STATUS "Plugin installation configured:")
    message(STATUS "  - Headers: ${CMAKE_INSTALL_INCLUDEDIR}")
    message(STATUS "  - Libraries: ${CMAKE_INSTALL_LIBDIR}")
    message(STATUS "  - CMake files: ${CMAKE_INSTALL_CMAKEDIR}")
    message(STATUS "  - Proto files: ${CMAKE_INSTALL_DATADIR}/ros_protobuf_bridge/proto")
endif()