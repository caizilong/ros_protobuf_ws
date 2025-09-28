#include <iostream>
#include "camera.pb.h"
#include "geometry.pb.h"
#include "sensor.pb.h"

int main() {
    std::cout << "Testing Protobuf message generation..." << std::endl;
    
    // 测试相机消息
    ros_protobuf_bridge::proto::Image image;
    image.set_width(640);
    image.set_height(480);
    image.set_encoding("rgb8");
    image.set_frame_id("camera_frame");
    
    std::cout << "Created Image message: " << image.width() << "x" << image.height() << std::endl;
    
    // 测试CameraInfo消息
    ros_protobuf_bridge::proto::CameraInfo camera_info;
    camera_info.set_width(640);
    camera_info.set_height(480);
    camera_info.set_distortion_model("plumb_bob");
    
    // 添加内参矩阵
    for (int i = 0; i < 9; ++i) {
        camera_info.add_k(i == 0 || i == 4 || i == 8 ? 1.0 : 0.0);
    }
    
    std::cout << "Created CameraInfo message with " << camera_info.k_size() << " K matrix elements" << std::endl;
    
    // 测试压缩图像
    ros_protobuf_bridge::proto::CompressedImage compressed;
    compressed.set_format("jpeg");
    compressed.set_frame_id("camera_frame");
    compressed.set_data("test_jpeg_data");
    
    std::cout << "Created CompressedImage message: format=" << compressed.format() << std::endl;
    
    // 测试几何消息
    ros_protobuf_bridge::proto::Vector3 vec;
    vec.set_x(1.0);
    vec.set_y(2.0);
    vec.set_z(3.0);
    
    std::cout << "Created Vector3: (" << vec.x() << ", " << vec.y() << ", " << vec.z() << ")" << std::endl;
    
    // 测试激光雷达消息
    ros_protobuf_bridge::proto::LaserScan scan;
    scan.set_frame_id("laser_frame");
    scan.set_angle_min(-1.57);
    scan.set_angle_max(1.57);
    scan.add_ranges(5.0);
    scan.add_ranges(6.0);
    
    std::cout << "Created LaserScan with " << scan.ranges_size() << " range measurements" << std::endl;
    
    std::cout << "All Protobuf messages created successfully!" << std::endl;
    return 0;
}