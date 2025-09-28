# ROS-Protobuf Bridge 桥接库

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![ROS](https://img.shields.io/badge/ROS-Melodic%20%7C%20Noetic-green.svg)
![C++](https://img.shields.io/badge/C++-14-blue.svg)
![Protobuf](https://img.shields.io/badge/Protobuf-3.6+-orange.svg)

## 📋 项目概述

`ros_protobuf_bridge` 是一个高性能的ROS与Protocol Buffers消息转换库，提供了完整的双向转换功能，使ROS系统能够与使用Protobuf的外部系统无缝集成。

### 🎯 主要特性

- ✅ **双向转换** - 支持 ROS ↔ Protobuf 的无损转换
- ✅ **类型安全** - 使用C++模板确保编译时类型检查
- ✅ **高性能** - 直接字段映射，零拷贝优化
- ✅ **模块化设计** - 易于扩展新的消息类型
- ✅ **全面覆盖** - 支持几何、传感器、相机等多种消息类型

## 🏗️ 项目架构

```
ros_protobuf_bridge/
├── 📁 proto/                     # Protobuf消息定义
│   ├── 📄 geometry.proto         # 几何消息
│   ├── 📄 sensor.proto           # 传感器消息
│   └── 📄 camera.proto           # 相机消息
├── 📁 include/ros_protobuf_bridge/
│   ├── 📄 bridge_base.hpp        # 抽象基类
│   ├── 📄 message_converter.hpp  # 核心转换器
│   └── 📄 utils.hpp              # 工具函数
├── 📁 src/
│   ├── 📄 bridge_base.cpp
│   └── 📄 message_converter.cpp
├── 📁 examples/
│   ├── 📄 publisher_node.cpp     # 发布者示例
│   ├── 📄 subscriber_node.cpp    # 订阅者示例
│   ├── 📄 camera_publisher.cpp   # 相机发布者
│   └── 📄 camera_subscriber.cpp  # 相机订阅者
├── 📄 CMakeLists.txt
├── 📄 package.xml
└── 📄 README.md
```

## 📦 支持的消息类型

### 🧮 几何消息 (`geometry.proto`)
| 消息类型 | 描述 | 用途 |
|---------|------|------|
| `Vector3` | 三维向量 | 位置、速度、力等 |
| `Quaternion` | 四元数 | 姿态表示 |
| `Pose` | 位姿 | 机器人位置和姿态 |
| `Twist` | 速度 | 线速度和角速度 |
| `Transform` | 坐标变换 | 坐标系转换 |

### 🔍 传感器消息 (`sensor.proto`)
| 消息类型 | 描述 | 用途 |
|---------|------|------|
| `LaserScan` | 激光雷达数据 | 2D环境感知 |
| `PointCloud2` | 点云数据 | 3D环境感知 |
| `PointField` | 点云字段 | 点云数据结构描述 |

### 📷 相机消息 (`camera.proto`)
| 消息类型 | 描述 | 用途 |
|---------|------|------|
| `Image` | 原始图像 | 图像数据传输 |
| `CameraInfo` | 相机内参 | 相机标定信息 |
| `CompressedImage` | 压缩图像 | 高效图像传输 |
| `RegionOfInterest` | 感兴趣区域 | 图像区域定义 |

## 🚀 快速开始

### 📋 系统要求

- **操作系统**: Ubuntu 18.04+ / 20.04+
- **ROS版本**: Melodic / Noetic
- **编译器**: GCC 7+ (支持C++14)
- **依赖项**:
  - `roscpp`
  - `std_msgs`
  - `sensor_msgs` 
  - `geometry_msgs`
  - `protobuf-dev` (≥3.6)

### 🔧 安装步骤

1. **克隆项目到ROS工作空间**
```bash
cd ~/catkin_ws/src
git clone <repository_url> ros_protobuf_bridge
```

2. **安装依赖**
```bash
sudo apt update
sudo apt install libprotobuf-dev protobuf-compiler
rosdep install --from-paths . --ignore-src -r -y
```

3. **编译项目**
```bash
cd ~/catkin_ws
catkin_make
source devel/setup.bash
```

4. **验证安装**
```bash
# 独立测试（可选）
cd ~/catkin_ws/src/ros_protobuf_bridge
mkdir -p build && cd build
cmake -f ../CMakeLists_test.txt ..
make && ./test_protobuf_generation
```

## 💡 使用示例

### 基础API使用

```cpp
#include "ros_protobuf_bridge/message_converter.hpp"
#include "camera.pb.h"

int main() {
    ros_protobuf_bridge::MessageConverter converter;
    
    // ROS消息 → Protobuf消息
    sensor_msgs::Image ros_image;
    ros_image.width = 640;
    ros_image.height = 480;
    ros_image.encoding = "rgb8";
    
    ros_protobuf_bridge::proto::Image proto_image;
    if (converter.convertImage(ros_image, proto_image)) {
        std::cout << "转换成功！" << std::endl;
        
        // 序列化到字符串
        std::string serialized;
        proto_image.SerializeToString(&serialized);
    }
    
    // Protobuf消息 → ROS消息
    sensor_msgs::Image recovered_image;
    converter.convertImage(proto_image, recovered_image);
    
    return 0;
}
```

### 🎬 运行示例程序

```bash
# 终端1: 启动激光雷达发布者
rosrun ros_protobuf_bridge protobuf_publisher

# 终端2: 启动激光雷达订阅者
rosrun ros_protobuf_bridge protobuf_subscriber

# 终端3: 启动相机发布者
rosrun ros_protobuf_bridge camera_publisher

# 终端4: 启动相机订阅者
rosrun ros_protobuf_bridge camera_subscriber
```

## 🛠️ 核心API文档

### MessageConverter 类

#### 几何消息转换
```cpp
// Vector3 转换
bool convertVector3(const geometry_msgs::Vector3& ros_msg, proto::Vector3& proto_msg);
bool convertVector3(const proto::Vector3& proto_msg, geometry_msgs::Vector3& ros_msg);

// Point 转换（复用Vector3结构）
bool convertPoint(const geometry_msgs::Point& ros_msg, proto::Vector3& proto_msg);
bool convertPoint(const proto::Vector3& proto_msg, geometry_msgs::Point& ros_msg);

// Quaternion 转换
bool convertQuaternion(const geometry_msgs::Quaternion& ros_msg, proto::Quaternion& proto_msg);
bool convertQuaternion(const proto::Quaternion& proto_msg, geometry_msgs::Quaternion& ros_msg);

// Pose 转换
bool convertPose(const geometry_msgs::Pose& ros_msg, proto::Pose& proto_msg);
bool convertPose(const proto::Pose& proto_msg, geometry_msgs::Pose& ros_msg);
```

#### 传感器消息转换
```cpp
// LaserScan 转换
bool convertLaserScan(const sensor_msgs::LaserScan& ros_msg, proto::LaserScan& proto_msg);
bool convertLaserScan(const proto::LaserScan& proto_msg, sensor_msgs::LaserScan& ros_msg);
```

#### 相机消息转换
```cpp
// Image 转换
bool convertImage(const sensor_msgs::Image& ros_msg, proto::Image& proto_msg);
bool convertImage(const proto::Image& proto_msg, sensor_msgs::Image& ros_msg);

// CameraInfo 转换
bool convertCameraInfo(const sensor_msgs::CameraInfo& ros_msg, proto::CameraInfo& proto_msg);
bool convertCameraInfo(const proto::CameraInfo& proto_msg, sensor_msgs::CameraInfo& ros_msg);

// CompressedImage 转换
bool convertCompressedImage(const sensor_msgs::CompressedImage& ros_msg, proto::CompressedImage& proto_msg);
bool convertCompressedImage(const proto::CompressedImage& proto_msg, sensor_msgs::CompressedImage& ros_msg);
```

#### 工具函数
```cpp
// 时间戳转换
uint64_t rosTimeToUint64(const ros::Time& time);  // ROS时间 → 纳秒时间戳
ros::Time uint64ToRosTime(uint64_t timestamp);     // 纳秒时间戳 → ROS时间
```

## 🎯 应用场景

### 🌐 跨系统通信
- **ROS与外部系统集成**: 将ROS机器人系统与使用Protobuf的云服务、AI系统等集成
- **微服务架构**: 在基于Protobuf的微服务架构中集成ROS功能模块

### 💾 数据存储与传输
- **高效数据存储**: 将ROS消息转换为紧凑的Protobuf格式进行长期存储
- **网络传输优化**: 利用Protobuf的高效序列化减少网络带宽占用
- **跨语言数据交换**: 与Python、Java、Go等其他语言开发的系统交换数据

### 🔄 系统集成
- **边缘计算**: 在边缘设备上进行ROS数据的高效序列化和传输
- **云端处理**: 将机器人数据上传到云端进行AI推理和分析
- **分布式系统**: 在分布式机器人系统中进行数据同步

## 🔧 高级配置

### 自定义消息类型扩展

1. **定义Protobuf消息**
```protobuf
// 在适当的.proto文件中添加
message CustomMessage {
    uint64 timestamp = 1;
    string data = 2;
    repeated float values = 3;
}
```

2. **添加转换函数**
```cpp
// 在MessageConverter中添加
bool convertCustomMessage(const custom_msgs::CustomMessage& ros_msg, 
                         proto::CustomMessage& proto_msg);
bool convertCustomMessage(const proto::CustomMessage& proto_msg, 
                         custom_msgs::CustomMessage& ros_msg);
```

3. **实现转换逻辑**
```cpp
bool MessageConverter::convertCustomMessage(const custom_msgs::CustomMessage& ros_msg,
                                           proto::CustomMessage& proto_msg) {
    proto_msg.set_timestamp(rosTimeToUint64(ros_msg.header.stamp));
    proto_msg.set_data(ros_msg.data);
    for (const auto& value : ros_msg.values) {
        proto_msg.add_values(value);
    }
    return true;
}
```

## 📊 性能特性

- **零拷贝优化**: 对大型数据(如图像)使用指针引用，避免内存拷贝
- **内存效率**: Protobuf格式通常比ROS消息占用更少内存
- **序列化速度**: Protobuf提供比JSON/XML更快的序列化性能
- **网络效率**: 紧凑的二进制格式减少网络传输时间

## 🐛 故障排除

### 常见问题

**Q: 编译时找不到protobuf头文件**
```bash
# 解决方案：安装protobuf开发包
sudo apt install libprotobuf-dev protobuf-compiler
```

**Q: 运行时protobuf版本不兼容**
```bash
# 检查版本
protoc --version
# 确保版本≥3.6
```

**Q: ROS环境未正确设置**
```bash
# 确保source ROS环境
source /opt/ros/noetic/setup.bash  # 或melodic
source ~/catkin_ws/devel/setup.bash
```

### 调试模式

在CMakeLists.txt中启用调试模式：
```cmake
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
```

## 🤝 贡献指南

我们欢迎社区贡献！请遵循以下步骤：

1. **Fork项目** 并创建特性分支
2. **添加新功能** 或修复Bug
3. **编写测试** 确保代码质量
4. **更新文档** 包括API文档和示例
5. **提交Pull Request** 详细描述更改内容

### 代码规范
- 遵循Google C++编码规范
- 使用有意义的变量和函数名
- 添加适当的注释和文档
- 保持代码简洁和可读性

## 📄 许可证

MIT License - 详见 [LICENSE](LICENSE) 文件

## 🙏 致谢

感谢所有为本项目做出贡献的开发者和ROS社区的支持！

---

**📞 联系方式**: 如有问题或建议，请提交 [Issue](../../issues)

**⭐ Star支持**: 如果这个项目对您有帮助，请给我们一个Star！