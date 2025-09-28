#include "ros_protobuf_bridge/message_converter.hpp"
#include "ros_protobuf_bridge/utils.hpp"
#include <chrono>
#include <vector>
#include <iostream>
#include <iomanip>
#include <numeric>
#include <algorithm>
#include <random>

/**
 * @brief 性能基准测试工具类
 * 
 * 该类提供对ROS-Protobuf消息转换性能的全面测试和分析。
 * 包括吞吐量测试、延迟测试、内存使用分析等。
 */
class PerformanceBenchmark {
public:
    struct BenchmarkResult {
        double avg_time_us;      ///< 平均时间（微秒）
        double min_time_us;      ///< 最小时间（微秒）
        double max_time_us;      ///< 最大时间（微秒）
        double std_dev_us;       ///< 标准差（微秒）
        double throughput_ops;   ///< 吞吐量（操作/秒）
        size_t total_operations; ///< 总操作数
        size_t failed_operations;///< 失败操作数
    };

private:
    ros_protobuf_bridge::MessageConverter converter_;
    std::mt19937 rng_;

public:
    PerformanceBenchmark() : rng_(std::random_device{}()) {}

    /**
     * @brief 执行Vector3转换性能测试
     */
    BenchmarkResult benchmarkVector3Conversion(size_t iterations = 100000) {
        std::vector<double> times;
        times.reserve(iterations);
        
        size_t failed = 0;
        
        // 预热
        for (size_t i = 0; i < 1000; ++i) {
            geometry_msgs::Vector3 ros_msg;
            ros_protobuf_bridge::proto::Vector3 proto_msg;
            converter_.convertVector3(ros_msg, proto_msg);
        }
        
        std::cout << "测试Vector3转换性能 (" << iterations << " 次迭代)..." << std::endl;
        
        for (size_t i = 0; i < iterations; ++i) {
            geometry_msgs::Vector3 ros_msg;
            ros_msg.x = static_cast<double>(rng_()) / rng_.max();
            ros_msg.y = static_cast<double>(rng_()) / rng_.max();
            ros_msg.z = static_cast<double>(rng_()) / rng_.max();
            
            ros_protobuf_bridge::proto::Vector3 proto_msg;
            
            auto start = std::chrono::high_resolution_clock::now();
            auto result = converter_.convertVector3(ros_msg, proto_msg);
            auto end = std::chrono::high_resolution_clock::now();
            
            if (result != ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
                failed++;
            }
            
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            times.push_back(duration.count());
        }
        
        return calculateStatistics(times, iterations, failed);
    }

    /**
     * @brief 执行LaserScan转换性能测试（大数据量）
     */
    BenchmarkResult benchmarkLaserScanConversion(size_t iterations = 10000, size_t scan_size = 1080) {
        std::vector<double> times;
        times.reserve(iterations);
        
        size_t failed = 0;
        
        std::cout << "测试LaserScan转换性能 (" << iterations << " 次迭代, " 
                  << scan_size << " 个数据点)..." << std::endl;
        
        for (size_t i = 0; i < iterations; ++i) {
            sensor_msgs::LaserScan ros_msg;
            ros_msg.header.stamp = ros::Time::now();
            ros_msg.header.frame_id = "laser_frame";
            ros_msg.angle_min = -M_PI;
            ros_msg.angle_max = M_PI;
            ros_msg.angle_increment = 2 * M_PI / scan_size;
            ros_msg.range_min = 0.1;
            ros_msg.range_max = 30.0;
            
            // 生成随机扫描数据
            ros_msg.ranges.resize(scan_size);
            ros_msg.intensities.resize(scan_size);
            
            std::uniform_real_distribution<float> range_dist(0.1f, 30.0f);
            std::uniform_real_distribution<float> intensity_dist(0.0f, 1.0f);
            
            for (size_t j = 0; j < scan_size; ++j) {
                ros_msg.ranges[j] = range_dist(rng_);
                ros_msg.intensities[j] = intensity_dist(rng_);
            }
            
            ros_protobuf_bridge::proto::LaserScan proto_msg;
            
            auto start = std::chrono::high_resolution_clock::now();
            auto result = converter_.convertLaserScan(ros_msg, proto_msg);
            auto end = std::chrono::high_resolution_clock::now();
            
            if (result != ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
                failed++;
            }
            
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            times.push_back(duration.count());
        }
        
        return calculateStatistics(times, iterations, failed);
    }

    /**
     * @brief 执行Image转换性能测试（图像数据）
     */
    BenchmarkResult benchmarkImageConversion(size_t iterations = 1000, 
                                           uint32_t width = 640, 
                                           uint32_t height = 480) {
        std::vector<double> times;
        times.reserve(iterations);
        
        size_t failed = 0;
        size_t image_size = width * height * 3; // RGB图像
        
        std::cout << "测试Image转换性能 (" << iterations << " 次迭代, " 
                  << width << "x" << height << " RGB图像)..." << std::endl;
        
        for (size_t i = 0; i < iterations; ++i) {
            sensor_msgs::Image ros_msg;
            ros_msg.header.stamp = ros::Time::now();
            ros_msg.header.frame_id = "camera_frame";
            ros_msg.height = height;
            ros_msg.width = width;
            ros_msg.encoding = "rgb8";
            ros_msg.is_bigendian = false;
            ros_msg.step = width * 3;
            
            // 生成随机图像数据
            ros_msg.data.resize(image_size);
            std::uniform_int_distribution<uint8_t> pixel_dist(0, 255);
            
            for (size_t j = 0; j < image_size; ++j) {
                ros_msg.data[j] = pixel_dist(rng_);
            }
            
            ros_protobuf_bridge::proto::Image proto_msg;
            
            auto start = std::chrono::high_resolution_clock::now();
            auto result = converter_.convertImage(ros_msg, proto_msg);
            auto end = std::chrono::high_resolution_clock::now();
            
            if (result != ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
                failed++;
            }
            
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            times.push_back(duration.count());
        }
        
        return calculateStatistics(times, iterations, failed);
    }

    /**
     * @brief 执行内存使用分析
     */
    void analyzeMemoryUsage() {
        std::cout << "\n=== 内存使用分析 ===" << std::endl;
        
        // 分析不同消息类型的内存占用
        std::cout << "消息类型大小分析:" << std::endl;
        std::cout << "  - MessageConverter:     " << sizeof(ros_protobuf_bridge::MessageConverter) << " bytes" << std::endl;
        std::cout << "  - Vector3 (ROS):        " << sizeof(geometry_msgs::Vector3) << " bytes" << std::endl;
        std::cout << "  - LaserScan (ROS):      " << sizeof(sensor_msgs::LaserScan) << " bytes (+ 动态数据)" << std::endl;
        std::cout << "  - Image (ROS):          " << sizeof(sensor_msgs::Image) << " bytes (+ 图像数据)" << std::endl;
        
        // 测试动态内存分配
        std::cout << "\n动态内存分配测试:" << std::endl;
        
        // LaserScan内存使用
        sensor_msgs::LaserScan large_scan;
        large_scan.ranges.resize(10000);
        large_scan.intensities.resize(10000);
        
        size_t scan_memory = sizeof(large_scan) + 
                           large_scan.ranges.size() * sizeof(float) + 
                           large_scan.intensities.size() * sizeof(float);
        
        std::cout << "  - 大型LaserScan (10K点): " << scan_memory << " bytes" << std::endl;
        
        // Image内存使用
        sensor_msgs::Image large_image;
        large_image.data.resize(1920 * 1080 * 3); // Full HD RGB
        
        size_t image_memory = sizeof(large_image) + large_image.data.size();
        std::cout << "  - Full HD RGB图像:      " << image_memory << " bytes ("
                  << image_memory / (1024 * 1024) << " MB)" << std::endl;
    }

    /**
     * @brief 打印基准测试结果
     */
    void printResults(const std::string& test_name, const BenchmarkResult& result) {
        std::cout << "\n=== " << test_name << " 结果 ===" << std::endl;
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "平均时间:     " << result.avg_time_us << " μs" << std::endl;
        std::cout << "最小时间:     " << result.min_time_us << " μs" << std::endl;
        std::cout << "最大时间:     " << result.max_time_us << " μs" << std::endl;
        std::cout << "标准差:       " << result.std_dev_us << " μs" << std::endl;
        std::cout << std::scientific << std::setprecision(2);
        std::cout << "吞吐量:       " << result.throughput_ops << " ops/s" << std::endl;
        std::cout << std::fixed << std::setprecision(0);
        std::cout << "总操作数:     " << result.total_operations << std::endl;
        std::cout << "失败操作数:   " << result.failed_operations;
        if (result.total_operations > 0) {
            double fail_rate = (double)result.failed_operations / result.total_operations * 100.0;
            std::cout << " (" << std::setprecision(2) << fail_rate << "%)";
        }
        std::cout << std::endl;
    }

private:
    BenchmarkResult calculateStatistics(const std::vector<double>& times, 
                                       size_t total_ops, 
                                       size_t failed_ops) {
        BenchmarkResult result;
        result.total_operations = total_ops;
        result.failed_operations = failed_ops;
        
        if (times.empty()) {
            result.avg_time_us = result.min_time_us = result.max_time_us = 
                result.std_dev_us = result.throughput_ops = 0.0;
            return result;
        }
        
        // 计算基本统计量
        result.avg_time_us = std::accumulate(times.begin(), times.end(), 0.0) / times.size();
        result.min_time_us = *std::min_element(times.begin(), times.end());
        result.max_time_us = *std::max_element(times.begin(), times.end());
        
        // 计算标准差
        double variance = 0.0;
        for (double time : times) {
            variance += (time - result.avg_time_us) * (time - result.avg_time_us);
        }
        result.std_dev_us = std::sqrt(variance / times.size());
        
        // 计算吞吐量（操作/秒）
        result.throughput_ops = 1000000.0 / result.avg_time_us; // 微秒转秒
        
        return result;
    }
};

/**
 * @brief 主函数 - 执行完整的性能基准测试套件
 */
int main() {
    std::cout << "ROS-Protobuf Bridge 性能基准测试" << std::endl;
    std::cout << "================================" << std::endl;
    
    PerformanceBenchmark benchmark;
    
    // 执行各种性能测试
    auto vector3_result = benchmark.benchmarkVector3Conversion();
    benchmark.printResults("Vector3转换", vector3_result);
    
    auto laser_result = benchmark.benchmarkLaserScanConversion();
    benchmark.printResults("LaserScan转换", laser_result);
    
    auto image_result = benchmark.benchmarkImageConversion();
    benchmark.printResults("Image转换", image_result);
    
    // 内存使用分析
    benchmark.analyzeMemoryUsage();
    
    std::cout << "\n=== 性能建议 ===" << std::endl;
    std::cout << "1. 对于高频小消息(Vector3)，建议批量处理以减少函数调用开销" << std::endl;
    std::cout << "2. 对于大数据消息(LaserScan/Image)，建议使用内存池来减少分配开销" << std::endl;
    std::cout << "3. 在Release模式下编译可获得最佳性能" << std::endl;
    std::cout << "4. 考虑使用move语义来减少数据拷贝" << std::endl;
    
    return 0;
}