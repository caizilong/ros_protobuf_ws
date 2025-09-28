# ROS Protobuf Bridge 插件使用指南

## 📋 概述

ROS Protobuf Bridge现在支持插件化集成，可以轻松嵌入到任何ROS项目中，提供高效的ROS消息与Protocol Buffers消息之间的转换能力。

## 🚀 快速开始

### 方法1: 在catkin工作空间中使用

#### 1. 添加依赖

在你的 `package.xml` 中添加依赖：

```xml
<build_depend>ros_protobuf_bridge</build_depend>
<exec_depend>ros_protobuf_bridge</exec_depend>
```

#### 2. 配置CMakeLists.txt

在你的 `CMakeLists.txt` 中：

```cmake
# 查找包依赖
find_package(catkin REQUIRED COMPONENTS
  roscpp
  std_msgs
  sensor_msgs
  geometry_msgs
  ros_protobuf_bridge  # 添加这行
)

# 其他配置...
catkin_package(
  CATKIN_DEPENDS roscpp std_msgs sensor_msgs geometry_msgs ros_protobuf_bridge
)

# 创建可执行文件
add_executable(my_node src/my_node.cpp)
add_dependencies(my_node ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})

# 使用插件便捷函数
catkin_add_ros_protobuf_support(
    TARGET my_node
    ENABLE_ALL_MESSAGES  # 启用所有内置消息类型
)
```

#### 3. 在代码中使用

```cpp
#include <ros_protobuf_bridge/message_converter.hpp>
#include \"sensor.pb.h\"  // 自动生成的protobuf头文件

int main(int argc, char** argv) {
    ros::init(argc, argv, \"my_node\");
    
    // 创建转换器
    ros_protobuf_bridge::MessageConverter converter;
    
    // 使用转换器
    sensor_msgs::LaserScan ros_scan;
    ros_protobuf_bridge::proto::LaserScan proto_scan;
    
    if (converter.convertLaserScan(ros_scan, proto_scan)) {
        // 转换成功
        std::string serialized;
        proto_scan.SerializeToString(&serialized);
    }
    
    return 0;
}
```

### 方法2: 作为系统插件使用

#### 1. 安装插件

```bash
# 在ROS Protobuf Bridge项目目录中
cd /path/to/ros_protobuf_bridge
mkdir build && cd build
cmake .. -DBUILD_AS_PLUGIN=ON -DINSTALL_CMAKE_FILES=ON
make install
```

#### 2. 在新项目中使用

```cmake
cmake_minimum_required(VERSION 3.0.2)
project(my_project)

# 查找ROS Protobuf Bridge插件
find_package(RosProtobufBridge REQUIRED)

# 创建可执行文件
add_executable(my_app src/main.cpp)

# 使用插件函数配置支持
setup_ros_protobuf_bridge(
    TARGET my_app
    ENABLE_CAMERA_MESSAGES
    ENABLE_SENSOR_MESSAGES
    ENABLE_GEOMETRY_MESSAGES
)
```

## 🔧 高级用法

### 自定义Protobuf消息

#### 1. 创建自定义proto文件

创建 `proto/my_custom.proto`：

```protobuf
syntax = \"proto3\";

package my_project.proto;

message CustomSensorData {
    uint64 timestamp = 1;
    string sensor_id = 2;
    repeated float values = 3;
    bool is_valid = 4;
}
```

#### 2. 在CMakeLists.txt中配置

```cmake
# 添加自定义proto支持
catkin_add_ros_protobuf_support(
    TARGET my_node
    PROTO_FILES my_custom.proto
    ENABLE_ALL_MESSAGES
)
```

#### 3. 实现自定义转换

```cpp
// 扩展MessageConverter以支持自定义消息
class MyMessageConverter : public ros_protobuf_bridge::MessageConverter {
public:
    bool convertCustomSensorData(const my_msgs::CustomSensorData& ros_msg,
                                my_project::proto::CustomSensorData& proto_msg) {
        proto_msg.set_timestamp(rosTimeToUint64(ros_msg.header.stamp));
        proto_msg.set_sensor_id(ros_msg.sensor_id);
        proto_msg.set_is_valid(ros_msg.is_valid);
        
        for (const auto& value : ros_msg.values) {
            proto_msg.add_values(value);
        }
        
        return true;
    }
};
```

### 批量消息处理

```cpp
#include <ros_protobuf_bridge/message_converter.hpp>

class BatchProcessor {
public:
    BatchProcessor() : converter_() {}
    
    // 批量转换激光雷达数据
    std::vector<std::string> convertLaserScans(
        const std::vector<sensor_msgs::LaserScan>& ros_scans) {
        
        std::vector<std::string> serialized_data;
        serialized_data.reserve(ros_scans.size());
        
        for (const auto& ros_scan : ros_scans) {
            ros_protobuf_bridge::proto::LaserScan proto_scan;
            if (converter_.convertLaserScan(ros_scan, proto_scan)) {
                std::string serialized;
                if (proto_scan.SerializeToString(&serialized)) {
                    serialized_data.push_back(std::move(serialized));
                }
            }
        }
        
        return serialized_data;
    }
    
private:
    ros_protobuf_bridge::MessageConverter converter_;
};
```

## 📚 API参考

### CMake函数

#### `catkin_add_ros_protobuf_support()`

在catkin项目中添加ROS Protobuf Bridge支持。

**参数：**
- `TARGET` (必需): 目标名称
- `PROTO_FILES` (可选): 自定义proto文件列表
- `ENABLE_ALL_MESSAGES` (可选): 启用所有内置消息类型

#### `setup_ros_protobuf_bridge()`

为项目设置ROS Protobuf Bridge支持（系统安装模式）。

**参数：**
- `TARGET` (必需): 目标名称
- `PROTO_FILES` (可选): 自定义proto文件列表
- `ENABLE_CAMERA_MESSAGES` (可选): 启用相机消息
- `ENABLE_SENSOR_MESSAGES` (可选): 启用传感器消息
- `ENABLE_GEOMETRY_MESSAGES` (可选): 启用几何消息
- `CUSTOM_PROTO_PATH` (可选): 自定义proto文件路径

#### `add_protobuf_messages()`

添加Protobuf消息生成支持。

**参数：**
- `TARGET` (必需): 目标名称
- `PROTO_FILES` (必需): proto文件列表
- `PROTO_PATH` (可选): proto文件路径
- `INCLUDE_SYSTEM_PROTOS` (可选): 包含系统proto文件

### C++ API

#### `MessageConverter` 类

主要的消息转换器类，提供ROS与Protobuf消息之间的双向转换。

**主要方法：**
- `convertVector3()` - Vector3消息转换
- `convertQuaternion()` - Quaternion消息转换  
- `convertPose()` - Pose消息转换
- `convertLaserScan()` - LaserScan消息转换
- `convertImage()` - Image消息转换
- `convertCameraInfo()` - CameraInfo消息转换
- `convertCompressedImage()` - CompressedImage消息转换

## 🎯 最佳实践

### 1. 性能优化

```cpp
// 复用转换器实例
class OptimizedNode {
private:
    ros_protobuf_bridge::MessageConverter converter_;  // 复用实例
    
public:
    void processMessages() {
        // 预分配容器
        std::string serialized_buffer;
        serialized_buffer.reserve(1024 * 1024);  // 1MB缓冲区
        
        // 批量处理
        // ...
    }
};
```

### 2. 错误处理

```cpp
bool safeConvert(const sensor_msgs::LaserScan& ros_msg) {
    try {
        ros_protobuf_bridge::proto::LaserScan proto_msg;
        if (!converter_.convertLaserScan(ros_msg, proto_msg)) {
            ROS_WARN(\"Failed to convert LaserScan message\");
            return false;
        }
        
        std::string serialized;
        if (!proto_msg.SerializeToString(&serialized)) {
            ROS_ERROR(\"Failed to serialize protobuf message\");
            return false;
        }
        
        return true;
    } catch (const std::exception& e) {
        ROS_ERROR(\"Exception during conversion: %s\", e.what());
        return false;
    }
}
```

### 3. 内存管理

```cpp
// 对于大量数据，使用智能指针
std::unique_ptr<ros_protobuf_bridge::proto::Image> 
convertImageSafe(const sensor_msgs::Image& ros_image) {
    auto proto_image = std::make_unique<ros_protobuf_bridge::proto::Image>();
    
    if (converter_.convertImage(ros_image, *proto_image)) {
        return proto_image;
    }
    
    return nullptr;
}
```

## 🐛 故障排除

### 常见问题

**Q: 编译时找不到protobuf头文件**
```bash
# 确保正确安装了protobuf开发包
sudo apt install libprotobuf-dev protobuf-compiler
```

**Q: catkin_add_ros_protobuf_support函数未定义**
```cmake
# 确保在package.xml中添加了依赖
<build_depend>ros_protobuf_bridge</build_depend>
<exec_depend>ros_protobuf_bridge</exec_depend>
```

**Q: 运行时找不到共享库**
```bash
# 确保设置了正确的环境
source /opt/ros/noetic/setup.bash
source ~/catkin_ws/devel/setup.bash
```

## 📞 技术支持

如果在使用插件过程中遇到问题，请：

1. 检查依赖是否正确安装
2. 验证CMakeLists.txt配置
3. 查看编译输出和错误信息
4. 参考示例项目的实现

---

**🎉 恭喜！现在您已经可以在任何ROS项目中轻松使用ROS Protobuf Bridge插件了！**", "original_text": "# ROS Protobuf Bridge 插件使用指南", "replace_all": true}]