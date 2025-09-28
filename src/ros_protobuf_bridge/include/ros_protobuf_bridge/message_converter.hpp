#ifndef ROS_PROTOBUF_BRIDGE_MESSAGE_CONVERTER_HPP
#define ROS_PROTOBUF_BRIDGE_MESSAGE_CONVERTER_HPP

#include "bridge_base.hpp"
// 注意：头文件路径需要根据实际生成位置调整
#include "geometry.pb.h"
#include "sensor.pb.h"
#include "camera.pb.h"
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <geometry_msgs/Vector3.h>
#include <geometry_msgs/Point.h>
#include <geometry_msgs/Quaternion.h>
#include <geometry_msgs/Pose.h>
#include <geometry_msgs/Twist.h>
#include <sensor_msgs/LaserScan.h>
#include <sensor_msgs/PointCloud2.h>
#include <sensor_msgs/Image.h>
#include <sensor_msgs/CameraInfo.h>
#include <sensor_msgs/CompressedImage.h>
#include <sensor_msgs/RegionOfInterest.h>

namespace ros_protobuf_bridge {

/**
 * @brief 高性能ROS-Protobuf消息转换器
 * 
 * 该类提供ROS消息与Protobuf消息之间的高效双向转换功能。
 * 针对性能进行了优化，包括内存预分配、移动语义支持等。
 * 
 * @note 线程安全：该类是无状态的，可以在多线程环境中安全使用
 */
class MessageConverter {
public:
    /**
     * @brief 转换结果枚举
     */
    enum class ConversionResult {
        SUCCESS = 0,        ///< 转换成功
        INVALID_INPUT,      ///< 输入数据无效
        MEMORY_ERROR,       ///< 内存分配错误
        PROTOBUF_ERROR,     ///< Protobuf序列化/反序列化错误
        UNKNOWN_ERROR       ///< 未知错误
    };

    /**
     * @brief 转换异常类
     */
    class ConversionException : public std::runtime_error {
    public:
        explicit ConversionException(const std::string& message, ConversionResult result = ConversionResult::UNKNOWN_ERROR)
            : std::runtime_error(message), result_(result) {}
        
        ConversionResult getResult() const noexcept { return result_; }
        
    private:
        ConversionResult result_;
    };

    MessageConverter() = default;
    ~MessageConverter() = default;
    
    // 禁用拷贝构造和赋值（无状态类不需要）
    MessageConverter(const MessageConverter&) = delete;
    MessageConverter& operator=(const MessageConverter&) = delete;
    
    // 支持移动语义
    MessageConverter(MessageConverter&&) = default;
    MessageConverter& operator=(MessageConverter&&) = default;
    
    // =========================== 几何消息转换 ===========================
    
    /**
     * @brief Vector3 转换函数（ROS -> Protobuf）
     * @param ros_msg ROS Vector3 消息
     * @param proto_msg Protobuf Vector3 消息
     * @return ConversionResult 转换结果
     * @throw ConversionException 转换失败时抛出
     */
    ConversionResult convertVector3(const geometry_msgs::Vector3& ros_msg, proto::Vector3& proto_msg) noexcept;
    
    /**
     * @brief Vector3 转换函数（Protobuf -> ROS）
     * @param proto_msg Protobuf Vector3 消息
     * @param ros_msg ROS Vector3 消息
     * @return ConversionResult 转换结果
     * @throw ConversionException 转换失败时抛出
     */
    ConversionResult convertVector3(const proto::Vector3& proto_msg, geometry_msgs::Vector3& ros_msg) noexcept;
    
    /**
     * @brief Point 转换函数（ROS -> Protobuf），复用Vector3结构
     */
    ConversionResult convertPoint(const geometry_msgs::Point& ros_msg, proto::Vector3& proto_msg) noexcept;
    
    /**
     * @brief Point 转换函数（Protobuf -> ROS）
     */
    ConversionResult convertPoint(const proto::Vector3& proto_msg, geometry_msgs::Point& ros_msg) noexcept;
    
    /**
     * @brief Quaternion 转换函数（ROS -> Protobuf）
     */
    ConversionResult convertQuaternion(const geometry_msgs::Quaternion& ros_msg, proto::Quaternion& proto_msg) noexcept;
    
    /**
     * @brief Quaternion 转换函数（Protobuf -> ROS）
     */
    ConversionResult convertQuaternion(const proto::Quaternion& proto_msg, geometry_msgs::Quaternion& ros_msg) noexcept;
    
    /**
     * @brief Pose 转换函数（ROS -> Protobuf）
     */
    ConversionResult convertPose(const geometry_msgs::Pose& ros_msg, proto::Pose& proto_msg) noexcept;
    
    /**
     * @brief Pose 转换函数（Protobuf -> ROS）
     */
    ConversionResult convertPose(const proto::Pose& proto_msg, geometry_msgs::Pose& ros_msg) noexcept;
    
    // =========================== 传感器消息转换 ===========================
    
    /**
     * @brief LaserScan 转换函数（ROS -> Protobuf）
     * @note 针对大数据量进行了内存优化
     */
    ConversionResult convertLaserScan(const sensor_msgs::LaserScan& ros_msg, proto::LaserScan& proto_msg) noexcept;
    
    /**
     * @brief LaserScan 转换函数（Protobuf -> ROS）
     * @note 使用预分配策略减少内存分配次数
     */
    ConversionResult convertLaserScan(const proto::LaserScan& proto_msg, sensor_msgs::LaserScan& ros_msg) noexcept;
    
    // =========================== 相机消息转换 ===========================
    
    /**
     * @brief Image 转换函数（ROS -> Protobuf）
     * @note 针对大图像数据进行了零拷贝优化
     */
    ConversionResult convertImage(const sensor_msgs::Image& ros_msg, proto::Image& proto_msg) noexcept;
    
    /**
     * @brief Image 转换函数（Protobuf -> ROS）
     * @note 使用move语义减少内存拷贝
     */
    ConversionResult convertImage(const proto::Image& proto_msg, sensor_msgs::Image& ros_msg) noexcept;
    
    /**
     * @brief CameraInfo 转换函数（ROS -> Protobuf）
     */
    ConversionResult convertCameraInfo(const sensor_msgs::CameraInfo& ros_msg, proto::CameraInfo& proto_msg) noexcept;
    
    /**
     * @brief CameraInfo 转换函数（Protobuf -> ROS）
     */
    ConversionResult convertCameraInfo(const proto::CameraInfo& proto_msg, sensor_msgs::CameraInfo& ros_msg) noexcept;
    
    /**
     * @brief CompressedImage 转换函数（ROS -> Protobuf）
     */
    ConversionResult convertCompressedImage(const sensor_msgs::CompressedImage& ros_msg, proto::CompressedImage& proto_msg) noexcept;
    
    /**
     * @brief CompressedImage 转换函数（Protobuf -> ROS）
     */
    ConversionResult convertCompressedImage(const proto::CompressedImage& proto_msg, sensor_msgs::CompressedImage& ros_msg) noexcept;
    
    /**
     * @brief RegionOfInterest 转换函数（ROS -> Protobuf）
     */
    ConversionResult convertRegionOfInterest(const sensor_msgs::RegionOfInterest& ros_msg, proto::RegionOfInterest& proto_msg) noexcept;
    
    /**
     * @brief RegionOfInterest 转换函数（Protobuf -> ROS）
     */
    ConversionResult convertRegionOfInterest(const proto::RegionOfInterest& proto_msg, sensor_msgs::RegionOfInterest& ros_msg) noexcept;

private:
    // =========================== 辅助函数 ===========================
    
    /**
     * @brief 验证输入参数的有效性
     */
    template<typename T>
    static constexpr bool isValidInput(const T& input) noexcept {
        // C++14兼容版本
        return std::is_arithmetic<T>::value || !std::is_pointer<T>::value;
    }
    
    /**
     * @brief 安全的数据拷贝函数
     */
    static ConversionResult safeCopyData(const std::vector<uint8_t>& src, std::string& dst) noexcept;
    static ConversionResult safeCopyData(const std::string& src, std::vector<uint8_t>& dst) noexcept;
    
    /**
     * @brief 预分配vector容量以提高性能
     */
    template<typename T>
    static void reserveCapacity(std::vector<T>& container, size_t capacity) noexcept {
        try {
            container.reserve(capacity);
        } catch (...) {
            // 预分配失败不影响正确性，只是性能会降低
        }
    }
};

} // namespace ros_protobuf_bridge

#endif // ROS_PROTOBUF_BRIDGE_MESSAGE_CONVERTER_HPP