# 相机消息支持文档

## 概述

本项目已经添加了对相机相关消息的Protobuf支持，包括图像、相机内参、压缩图像等消息类型。

## 支持的消息类型

### 1. Image 消息
- **用途**: 原始图像数据传输
- **包含字段**: 
  - 时间戳和坐标系
  - 图像尺寸（宽度、高度）
  - 编码格式 (rgb8, bgr8, mono8等)
  - 字节序信息
  - 原始图像数据

### 2. CameraInfo 消息
- **用途**: 相机标定信息
- **包含字段**: 
  - 相机内参矩阵 K (3x3)
  - 畸变模型和参数
  - 旋转矩阵 R (3x3)
  - 投影矩阵 P (3x4)
  - 分箱信息
  - 感兴趣区域(ROI)

### 3. CompressedImage 消息
- **用途**: 压缩图像数据传输
- **包含字段**: 
  - 压缩格式 (jpeg, png等)
  - 压缩后的图像数据

### 4. RegionOfInterest 消息
- **用途**: 定义图像感兴趣区域
- **包含字段**: 
  - 区域偏移和尺寸
  - 是否需要矫正

## 转换功能

`MessageConverter` 类提供了以下转换函数：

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

// RegionOfInterest 转换
bool convertRegionOfInterest(const sensor_msgs::RegionOfInterest& ros_msg, proto::RegionOfInterest& proto_msg);
bool convertRegionOfInterest(const proto::RegionOfInterest& proto_msg, sensor_msgs::RegionOfInterest& ros_msg);
```

## 示例代码

### 发布相机数据示例
```bash
# 编译后运行相机发布者
rosrun ros_protobuf_bridge camera_publisher
```

### 订阅相机数据示例
```bash
# 编译后运行相机订阅者
rosrun ros_protobuf_bridge camera_subscriber
```

## 构建说明

1. 确保安装了必要的依赖:
   - ROS (roscpp, sensor_msgs)
   - Protocol Buffers (protobuf-dev)

2. 在ROS工作空间中构建:
   ```bash
   cd /path/to/ros_workspace
   catkin_make
   ```

3. 或者独立测试Protobuf生成:
   ```bash
   cd src/ros_protobuf_bridge
   mkdir build && cd build
   cmake -f ../CMakeLists_test.txt ..
   make
   ./test_protobuf_generation
   ```

## 使用场景

- **图像传输**: 在不同系统间传输相机图像数据
- **数据存储**: 高效存储相机数据到文件
- **网络传输**: 通过网络传输压缩的相机数据
- **系统集成**: 将ROS相机节点与其他使用Protobuf的系统集成

## 特点

- **双向转换**: 支持ROS消息与Protobuf消息的相互转换
- **类型安全**: 使用C++模板确保编译时类型检查
- **高效序列化**: 利用Protobuf的高效序列化能力
- **完整支持**: 涵盖所有常用的相机消息类型

## 扩展

如需添加更多相机相关消息类型，请：

1. 在 `proto/camera.proto` 中定义新的消息结构
2. 在 `MessageConverter` 中添加相应的转换函数
3. 更新示例代码以演示新功能# 相机消息支持文档

## 概述

本项目已经添加了对相机相关消息的Protobuf支持，包括图像、相机内参、压缩图像等消息类型。

## 支持的消息类型

### 1. Image 消息
- **用途**: 原始图像数据传输
- **包含字段**: 
  - 时间戳和坐标系
  - 图像尺寸（宽度、高度）
  - 编码格式 (rgb8, bgr8, mono8等)
  - 字节序信息
  - 原始图像数据

### 2. CameraInfo 消息
- **用途**: 相机标定信息
- **包含字段**: 
  - 相机内参矩阵 K (3x3)
  - 畸变模型和参数
  - 旋转矩阵 R (3x3)
  - 投影矩阵 P (3x4)
  - 分箱信息
  - 感兴趣区域(ROI)

### 3. CompressedImage 消息
- **用途**: 压缩图像数据传输
- **包含字段**: 
  - 压缩格式 (jpeg, png等)
  - 压缩后的图像数据

### 4. RegionOfInterest 消息
- **用途**: 定义图像感兴趣区域
- **包含字段**: 
  - 区域偏移和尺寸
  - 是否需要矫正

## 转换功能

`MessageConverter` 类提供了以下转换函数：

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

// RegionOfInterest 转换
bool convertRegionOfInterest(const sensor_msgs::RegionOfInterest& ros_msg, proto::RegionOfInterest& proto_msg);
bool convertRegionOfInterest(const proto::RegionOfInterest& proto_msg, sensor_msgs::RegionOfInterest& ros_msg);
```

## 示例代码

### 发布相机数据示例
```bash
# 编译后运行相机发布者
rosrun ros_protobuf_bridge camera_publisher
```

### 订阅相机数据示例
```bash
# 编译后运行相机订阅者
rosrun ros_protobuf_bridge camera_subscriber
```

## 构建说明

1. 确保安装了必要的依赖:
   - ROS (roscpp, sensor_msgs)
   - Protocol Buffers (protobuf-dev)

2. 在ROS工作空间中构建:
   ```bash
   cd /path/to/ros_workspace
   catkin_make
   ```

3. 或者独立测试Protobuf生成:
   ```bash
   cd src/ros_protobuf_bridge
   mkdir build && cd build
   cmake -f ../CMakeLists_test.txt ..
   make
   ./test_protobuf_generation
   ```

## 使用场景

- **图像传输**: 在不同系统间传输相机图像数据
- **数据存储**: 高效存储相机数据到文件
- **网络传输**: 通过网络传输压缩的相机数据
- **系统集成**: 将ROS相机节点与其他使用Protobuf的系统集成

## 特点

- **双向转换**: 支持ROS消息与Protobuf消息的相互转换
- **类型安全**: 使用C++模板确保编译时类型检查
- **高效序列化**: 利用Protobuf的高效序列化能力
- **完整支持**: 涵盖所有常用的相机消息类型

## 扩展

如需添加更多相机相关消息类型，请：

1. 在 `proto/camera.proto` 中定义新的消息结构
2. 在 `MessageConverter` 中添加相应的转换函数
3. 更新示例代码以演示新功能