# 示例项目的CMakeLists.txt
# 演示如何使用ROS Protobuf Bridge插件

cmake_minimum_required(VERSION 3.0.2)
project(example_protobuf_project)

set(CMAKE_CXX_STANDARD 14)

# 查找catkin组件
find_package(catkin REQUIRED COMPONENTS
  roscpp
  std_msgs
  sensor_msgs
  geometry_msgs
  ros_protobuf_bridge  # 这里声明依赖我们的插件
)

# 查找Protobuf
find_package(Protobuf REQUIRED)

# Catkin包配置
catkin_package(
  CATKIN_DEPENDS roscpp std_msgs sensor_msgs geometry_msgs ros_protobuf_bridge
)

# 包含目录
include_directories(
  ${catkin_INCLUDE_DIRS}
  ${PROTOBUF_INCLUDE_DIRS}
)

# ========================================
# 方法1: 使用catkin extras提供的便捷函数
# ========================================

# 创建一个简单的发布者
add_executable(simple_publisher src/simple_publisher.cpp)
add_dependencies(simple_publisher ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})

# 使用catkin插件函数添加ROS Protobuf支持
catkin_add_ros_protobuf_support(
    TARGET simple_publisher
    ENABLE_ALL_MESSAGES  # 启用所有内置消息类型
)

# ========================================
# 方法2: 使用标准CMake方式（如果安装了插件）
# ========================================

# 查找ROS Protobuf Bridge（如果作为系统包安装）
# find_package(RosProtobufBridge QUIET)
# 
# if(RosProtobufBridge_FOUND)
#     # 创建另一个示例程序
#     add_executable(advanced_subscriber src/advanced_subscriber.cpp)
#     
#     # 使用插件提供的函数
#     setup_ros_protobuf_bridge(
#         TARGET advanced_subscriber
#         ENABLE_CAMERA_MESSAGES
#         ENABLE_SENSOR_MESSAGES
#     )
# endif()

# ========================================
# 方法3: 自定义proto文件示例
# ========================================

# 如果有自定义proto文件
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/proto/custom.proto)
    add_executable(custom_message_node src/custom_message_node.cpp)
    add_dependencies(custom_message_node ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})
    
    # 添加自定义proto支持
    catkin_add_ros_protobuf_support(
        TARGET custom_message_node
        PROTO_FILES custom.proto
        ENABLE_ALL_MESSAGES
    )
endif()