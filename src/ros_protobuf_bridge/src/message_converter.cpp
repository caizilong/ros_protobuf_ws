#include "ros_protobuf_bridge/message_converter.hpp"
#include "ros_protobuf_bridge/utils.hpp"
#include <cstring>
#include <algorithm>
#include <cassert>

namespace ros_protobuf_bridge {

// =========================== 辅助函数实现 ===========================

MessageConverter::ConversionResult MessageConverter::safeCopyData(
    const std::vector<uint8_t>& src, std::string& dst) noexcept {
    try {
        dst.resize(src.size());
        if (!src.empty()) {
            std::memcpy(&dst[0], src.data(), src.size());
        }
        return ConversionResult::SUCCESS;
    } catch (const std::bad_alloc&) {
        return ConversionResult::MEMORY_ERROR;
    } catch (...) {
        return ConversionResult::UNKNOWN_ERROR;
    }
}

MessageConverter::ConversionResult MessageConverter::safeCopyData(
    const std::string& src, std::vector<uint8_t>& dst) noexcept {
    try {
        dst.resize(src.size());
        if (!src.empty()) {
            std::memcpy(dst.data(), src.data(), src.size());
        }
        return ConversionResult::SUCCESS;
    } catch (const std::bad_alloc&) {
        return ConversionResult::MEMORY_ERROR;
    } catch (...) {
        return ConversionResult::UNKNOWN_ERROR;
    }
}

// =========================== 几何消息转换实现 ===========================

MessageConverter::ConversionResult MessageConverter::convertVector3(
    const geometry_msgs::Vector3& ros_msg, 
    proto::Vector3& proto_msg) noexcept {
    try {
        proto_msg.set_x(ros_msg.x);
        proto_msg.set_y(ros_msg.y);
        proto_msg.set_z(ros_msg.z);
        return ConversionResult::SUCCESS;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

MessageConverter::ConversionResult MessageConverter::convertVector3(
    const proto::Vector3& proto_msg, 
    geometry_msgs::Vector3& ros_msg) noexcept {
    try {
        ros_msg.x = proto_msg.x();
        ros_msg.y = proto_msg.y();
        ros_msg.z = proto_msg.z();
        return ConversionResult::SUCCESS;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

// Point 转换函数 - 使用相同的 protobuf 结构
MessageConverter::ConversionResult MessageConverter::convertPoint(
    const geometry_msgs::Point& ros_msg, 
    proto::Vector3& proto_msg) noexcept {
    try {
        proto_msg.set_x(ros_msg.x);
        proto_msg.set_y(ros_msg.y);
        proto_msg.set_z(ros_msg.z);
        return ConversionResult::SUCCESS;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

MessageConverter::ConversionResult MessageConverter::convertPoint(
    const proto::Vector3& proto_msg, 
    geometry_msgs::Point& ros_msg) noexcept {
    try {
        ros_msg.x = proto_msg.x();
        ros_msg.y = proto_msg.y();
        ros_msg.z = proto_msg.z();
        return ConversionResult::SUCCESS;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

MessageConverter::ConversionResult MessageConverter::convertQuaternion(
    const geometry_msgs::Quaternion& ros_msg, 
    proto::Quaternion& proto_msg) noexcept {
    try {
        proto_msg.set_x(ros_msg.x);
        proto_msg.set_y(ros_msg.y);
        proto_msg.set_z(ros_msg.z);
        proto_msg.set_w(ros_msg.w);
        return ConversionResult::SUCCESS;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

MessageConverter::ConversionResult MessageConverter::convertQuaternion(
    const proto::Quaternion& proto_msg, 
    geometry_msgs::Quaternion& ros_msg) noexcept {
    try {
        ros_msg.x = proto_msg.x();
        ros_msg.y = proto_msg.y();
        ros_msg.z = proto_msg.z();
        ros_msg.w = proto_msg.w();
        return ConversionResult::SUCCESS;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

MessageConverter::ConversionResult MessageConverter::convertPose(
    const geometry_msgs::Pose& ros_msg, 
    proto::Pose& proto_msg) noexcept {
    // 使用 Point 转换函数
    auto result = convertPoint(ros_msg.position, *proto_msg.mutable_position());
    if (result != ConversionResult::SUCCESS) {
        return result;
    }
    
    result = convertQuaternion(ros_msg.orientation, *proto_msg.mutable_orientation());
    return result;
}

MessageConverter::ConversionResult MessageConverter::convertPose(
    const proto::Pose& proto_msg, 
    geometry_msgs::Pose& ros_msg) noexcept {
    // 使用 Point 转换函数
    auto result = convertPoint(proto_msg.position(), ros_msg.position);
    if (result != ConversionResult::SUCCESS) {
        return result;
    }
    
    result = convertQuaternion(proto_msg.orientation(), ros_msg.orientation);
    return result;
}

// =========================== 传感器消息转换实现 ===========================

MessageConverter::ConversionResult MessageConverter::convertLaserScan(
    const sensor_msgs::LaserScan& ros_msg, 
    proto::LaserScan& proto_msg) noexcept {
    try {
        // 时间戳转换
        proto_msg.set_stamp(rosTimeToUint64(ros_msg.header.stamp));
        proto_msg.set_frame_id(ros_msg.header.frame_id);
        
        // 基本参数
        proto_msg.set_angle_min(ros_msg.angle_min);
        proto_msg.set_angle_max(ros_msg.angle_max);
        proto_msg.set_angle_increment(ros_msg.angle_increment);
        proto_msg.set_time_increment(ros_msg.time_increment);
        proto_msg.set_scan_time(ros_msg.scan_time);
        proto_msg.set_range_min(ros_msg.range_min);
        proto_msg.set_range_max(ros_msg.range_max);
        
        // 优化的ranges数据复制
        if (!ros_msg.ranges.empty()) {
            proto_msg.mutable_ranges()->Reserve(ros_msg.ranges.size());
            for (const auto& range : ros_msg.ranges) {
                proto_msg.add_ranges(range);
            }
        }
        
        // 优化的intensities数据复制
        if (!ros_msg.intensities.empty()) {
            proto_msg.mutable_intensities()->Reserve(ros_msg.intensities.size());
            for (const auto& intensity : ros_msg.intensities) {
                proto_msg.add_intensities(intensity);
            }
        }
        
        return ConversionResult::SUCCESS;
    } catch (const std::bad_alloc&) {
        return ConversionResult::MEMORY_ERROR;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

MessageConverter::ConversionResult MessageConverter::convertLaserScan(
    const proto::LaserScan& proto_msg, 
    sensor_msgs::LaserScan& ros_msg) noexcept {
    try {
        // 时间戳转换
        ros_msg.header.stamp = uint64ToRosTime(proto_msg.stamp());
        ros_msg.header.frame_id = proto_msg.frame_id();
        
        // 基本参数
        ros_msg.angle_min = proto_msg.angle_min();
        ros_msg.angle_max = proto_msg.angle_max();
        ros_msg.angle_increment = proto_msg.angle_increment();
        ros_msg.time_increment = proto_msg.time_increment();
        ros_msg.scan_time = proto_msg.scan_time();
        ros_msg.range_min = proto_msg.range_min();
        ros_msg.range_max = proto_msg.range_max();
        
        // 优化的ranges数据复制 - 使用预分配
        ros_msg.ranges.clear();
        reserveCapacity(ros_msg.ranges, proto_msg.ranges_size());
        for (int i = 0; i < proto_msg.ranges_size(); ++i) {
            ros_msg.ranges.push_back(proto_msg.ranges(i));
        }
        
        // 优化的intensities数据复制 - 使用预分配
        ros_msg.intensities.clear();
        reserveCapacity(ros_msg.intensities, proto_msg.intensities_size());
        for (int i = 0; i < proto_msg.intensities_size(); ++i) {
            ros_msg.intensities.push_back(proto_msg.intensities(i));
        }
        
        return ConversionResult::SUCCESS;
    } catch (const std::bad_alloc&) {
        return ConversionResult::MEMORY_ERROR;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

// =========================== 相机消息转换实现 ===========================

// Image 转换函数
MessageConverter::ConversionResult MessageConverter::convertImage(
    const sensor_msgs::Image& ros_msg,
    proto::Image& proto_msg) noexcept {
    try {
        // 时间戳转换
        proto_msg.set_stamp(rosTimeToUint64(ros_msg.header.stamp));
        proto_msg.set_frame_id(ros_msg.header.frame_id);
        
        // 图像基本信息
        proto_msg.set_height(ros_msg.height);
        proto_msg.set_width(ros_msg.width);
        proto_msg.set_encoding(ros_msg.encoding);
        proto_msg.set_is_bigendian(ros_msg.is_bigendian ? 1 : 0);
        proto_msg.set_step(ros_msg.step);
        
        // 优化的图像数据复制 - 避免不必要的内存拷贝
        if (!ros_msg.data.empty()) {
            proto_msg.set_data(ros_msg.data.data(), ros_msg.data.size());
        } else {
            proto_msg.clear_data();
        }
        
        return ConversionResult::SUCCESS;
    } catch (const std::bad_alloc&) {
        return ConversionResult::MEMORY_ERROR;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

MessageConverter::ConversionResult MessageConverter::convertImage(
    const proto::Image& proto_msg,
    sensor_msgs::Image& ros_msg) noexcept {
    try {
        // 时间戳转换
        ros_msg.header.stamp = uint64ToRosTime(proto_msg.stamp());
        ros_msg.header.frame_id = proto_msg.frame_id();
        
        // 图像基本信息
        ros_msg.height = proto_msg.height();
        ros_msg.width = proto_msg.width();
        ros_msg.encoding = proto_msg.encoding();
        ros_msg.is_bigendian = proto_msg.is_bigendian() != 0;
        ros_msg.step = proto_msg.step();
        
        // 优化的图像数据复制
        const std::string& data = proto_msg.data();
        if (!data.empty()) {
            ros_msg.data.resize(data.size());
            std::memcpy(ros_msg.data.data(), data.data(), data.size());
        } else {
            ros_msg.data.clear();
        }
        
        return ConversionResult::SUCCESS;
    } catch (const std::bad_alloc&) {
        return ConversionResult::MEMORY_ERROR;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

// CameraInfo 转换函数
MessageConverter::ConversionResult MessageConverter::convertCameraInfo(
    const sensor_msgs::CameraInfo& ros_msg,
    proto::CameraInfo& proto_msg) noexcept {
    try {
        // 时间戳转换
        proto_msg.set_stamp(rosTimeToUint64(ros_msg.header.stamp));
        proto_msg.set_frame_id(ros_msg.header.frame_id);
        
        // 图像尺寸
        proto_msg.set_height(ros_msg.height);
        proto_msg.set_width(ros_msg.width);
        
        // 畸变模型和参数
        proto_msg.set_distortion_model(ros_msg.distortion_model);
        proto_msg.mutable_d()->Reserve(ros_msg.D.size());
        for (const auto& d : ros_msg.D) {
            proto_msg.add_d(d);
        }
        
        // 相机内参矩阵 K (3x3)
        proto_msg.mutable_k()->Reserve(9);
        for (int i = 0; i < 9; ++i) {
            proto_msg.add_k(ros_msg.K[i]);
        }
        
        // 旋转矩阵 R (3x3)
        proto_msg.mutable_r()->Reserve(9);
        for (int i = 0; i < 9; ++i) {
            proto_msg.add_r(ros_msg.R[i]);
        }
        
        // 投影矩阵 P (3x4)
        proto_msg.mutable_p()->Reserve(12);
        for (int i = 0; i < 12; ++i) {
            proto_msg.add_p(ros_msg.P[i]);
        }
        
        // 分箱信息
        proto_msg.set_binning_x(ros_msg.binning_x);
        proto_msg.set_binning_y(ros_msg.binning_y);
        
        // 感兴趣区域
        auto roi_result = convertRegionOfInterest(ros_msg.roi, *proto_msg.mutable_roi());
        if (roi_result != ConversionResult::SUCCESS) {
            return roi_result;
        }
        
        return ConversionResult::SUCCESS;
    } catch (const std::bad_alloc&) {
        return ConversionResult::MEMORY_ERROR;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

MessageConverter::ConversionResult MessageConverter::convertCameraInfo(
    const proto::CameraInfo& proto_msg,
    sensor_msgs::CameraInfo& ros_msg) noexcept {
    try {
        // 时间戳转换
        ros_msg.header.stamp = uint64ToRosTime(proto_msg.stamp());
        ros_msg.header.frame_id = proto_msg.frame_id();
        
        // 图像尺寸
        ros_msg.height = proto_msg.height();
        ros_msg.width = proto_msg.width();
        
        // 畸变模型和参数
        ros_msg.distortion_model = proto_msg.distortion_model();
        ros_msg.D.clear();
        reserveCapacity(ros_msg.D, proto_msg.d_size());
        for (int i = 0; i < proto_msg.d_size(); ++i) {
            ros_msg.D.push_back(proto_msg.d(i));
        }
        
        // 相机内参矩阵 K (3x3) - 边界检查
        for (int i = 0; i < 9 && i < proto_msg.k_size(); ++i) {
            ros_msg.K[i] = proto_msg.k(i);
        }
        
        // 旋转矩阵 R (3x3) - 边界检查
        for (int i = 0; i < 9 && i < proto_msg.r_size(); ++i) {
            ros_msg.R[i] = proto_msg.r(i);
        }
        
        // 投影矩阵 P (3x4) - 边界检查
        for (int i = 0; i < 12 && i < proto_msg.p_size(); ++i) {
            ros_msg.P[i] = proto_msg.p(i);
        }
        
        // 分箱信息
        ros_msg.binning_x = proto_msg.binning_x();
        ros_msg.binning_y = proto_msg.binning_y();
        
        // 感兴趣区域
        auto roi_result = convertRegionOfInterest(proto_msg.roi(), ros_msg.roi);
        if (roi_result != ConversionResult::SUCCESS) {
            return roi_result;
        }
        
        return ConversionResult::SUCCESS;
    } catch (const std::bad_alloc&) {
        return ConversionResult::MEMORY_ERROR;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

// CompressedImage 转换函数
MessageConverter::ConversionResult MessageConverter::convertCompressedImage(
    const sensor_msgs::CompressedImage& ros_msg,
    proto::CompressedImage& proto_msg) noexcept {
    try {
        // 时间戳转换
        proto_msg.set_stamp(rosTimeToUint64(ros_msg.header.stamp));
        proto_msg.set_frame_id(ros_msg.header.frame_id);
        
        // 压缩图像信息
        proto_msg.set_format(ros_msg.format);
        if (!ros_msg.data.empty()) {
            proto_msg.set_data(ros_msg.data.data(), ros_msg.data.size());
        } else {
            proto_msg.clear_data();
        }
        
        return ConversionResult::SUCCESS;
    } catch (const std::bad_alloc&) {
        return ConversionResult::MEMORY_ERROR;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

MessageConverter::ConversionResult MessageConverter::convertCompressedImage(
    const proto::CompressedImage& proto_msg,
    sensor_msgs::CompressedImage& ros_msg) noexcept {
    try {
        // 时间戳转换
        ros_msg.header.stamp = uint64ToRosTime(proto_msg.stamp());
        ros_msg.header.frame_id = proto_msg.frame_id();
        
        // 压缩图像信息
        ros_msg.format = proto_msg.format();
        const std::string& data = proto_msg.data();
        if (!data.empty()) {
            ros_msg.data.resize(data.size());
            std::memcpy(ros_msg.data.data(), data.data(), data.size());
        } else {
            ros_msg.data.clear();
        }
        
        return ConversionResult::SUCCESS;
    } catch (const std::bad_alloc&) {
        return ConversionResult::MEMORY_ERROR;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

// RegionOfInterest 转换函数
MessageConverter::ConversionResult MessageConverter::convertRegionOfInterest(
    const sensor_msgs::RegionOfInterest& ros_msg,
    proto::RegionOfInterest& proto_msg) noexcept {
    try {
        proto_msg.set_x_offset(ros_msg.x_offset);
        proto_msg.set_y_offset(ros_msg.y_offset);
        proto_msg.set_height(ros_msg.height);
        proto_msg.set_width(ros_msg.width);
        proto_msg.set_do_rectify(ros_msg.do_rectify);
        
        return ConversionResult::SUCCESS;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

MessageConverter::ConversionResult MessageConverter::convertRegionOfInterest(
    const proto::RegionOfInterest& proto_msg,
    sensor_msgs::RegionOfInterest& ros_msg) noexcept {
    try {
        ros_msg.x_offset = proto_msg.x_offset();
        ros_msg.y_offset = proto_msg.y_offset();
        ros_msg.height = proto_msg.height();
        ros_msg.width = proto_msg.width();
        ros_msg.do_rectify = proto_msg.do_rectify();
        
        return ConversionResult::SUCCESS;
    } catch (...) {
        return ConversionResult::PROTOBUF_ERROR;
    }
}

// =========================== 便捷函数实现 ===========================

// 模板特化实现将在头文件中提供

} // namespace ros_protobuf_bridge