#include <ros/ros.h>
#include <sensor_msgs/Image.h>
#include <sensor_msgs/CameraInfo.h>
#include <sensor_msgs/CompressedImage.h>
#include "ros_protobuf_bridge/message_converter.hpp"
#include "camera.pb.h"

int main(int argc, char** argv) {
    ros::init(argc, argv, "camera_publisher");
    ros::NodeHandle nh;
    
    ros::Publisher image_pub = nh.advertise<sensor_msgs::Image>("camera/image", 10);
    ros::Publisher camera_info_pub = nh.advertise<sensor_msgs::CameraInfo>("camera/camera_info", 10);
    ros::Publisher compressed_pub = nh.advertise<sensor_msgs::CompressedImage>("camera/compressed", 10);
    ros::Rate rate(10); // 10 Hz
    
    ros_protobuf_bridge::MessageConverter converter;
    
    int count = 0;
    while (ros::ok()) {
        // 创建 Image 消息
        sensor_msgs::Image image_msg;
        image_msg.header.stamp = ros::Time::now();
        image_msg.header.frame_id = "camera_frame";
        image_msg.height = 480;
        image_msg.width = 640;
        image_msg.encoding = "rgb8";
        image_msg.is_bigendian = false;
        image_msg.step = 640 * 3; // RGB图像，每个像素3字节
        
        // 生成一些示例图像数据
        image_msg.data.resize(image_msg.height * image_msg.step);
        for (size_t i = 0; i < image_msg.data.size(); i += 3) {
            image_msg.data[i] = (count * 10 + i/3) % 255;     // R
            image_msg.data[i+1] = (count * 20 + i/3) % 255;   // G  
            image_msg.data[i+2] = (count * 30 + i/3) % 255;   // B
        }
        
        // 转换为 Protobuf 消息
        ros_protobuf_bridge::proto::Image proto_image;
        if (converter.convertImage(image_msg, proto_image) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
            ROS_INFO("Successfully converted Image to Protobuf, size: %zu bytes", 
                     proto_image.data().size());
            
            // 可以进行序列化
            std::string serialized_image;
            if (proto_image.SerializeToString(&serialized_image)) {
                ROS_INFO("Image serialized, total size: %zu bytes", serialized_image.size());
            }
        }
        
        // 创建 CameraInfo 消息
        sensor_msgs::CameraInfo camera_info;
        camera_info.header.stamp = ros::Time::now();
        camera_info.header.frame_id = "camera_frame";
        camera_info.height = 480;
        camera_info.width = 640;
        camera_info.distortion_model = "plumb_bob";
        
        // 示例相机内参
        camera_info.D = {0.1, -0.2, 0.001, 0.002, 0.0};
        camera_info.K = {525.0, 0.0, 320.0,
                        0.0, 525.0, 240.0,
                        0.0, 0.0, 1.0};
        camera_info.R = {1.0, 0.0, 0.0,
                        0.0, 1.0, 0.0,
                        0.0, 0.0, 1.0};
        camera_info.P = {525.0, 0.0, 320.0, 0.0,
                        0.0, 525.0, 240.0, 0.0,
                        0.0, 0.0, 1.0, 0.0};
        
        // 转换 CameraInfo
        ros_protobuf_bridge::proto::CameraInfo proto_camera_info;
        if (converter.convertCameraInfo(camera_info, proto_camera_info) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
            ROS_INFO("Successfully converted CameraInfo to Protobuf");
        }
        
        // 创建 CompressedImage 消息
        sensor_msgs::CompressedImage compressed_msg;
        compressed_msg.header.stamp = ros::Time::now();
        compressed_msg.header.frame_id = "camera_frame";
        compressed_msg.format = "jpeg";
        
        // 生成一些示例压缩数据
        std::string fake_jpeg_data = "fake_jpeg_data_" + std::to_string(count);
        compressed_msg.data.assign(fake_jpeg_data.begin(), fake_jpeg_data.end());
        
        // 转换 CompressedImage
        ros_protobuf_bridge::proto::CompressedImage proto_compressed;
        if (converter.convertCompressedImage(compressed_msg, proto_compressed) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
            ROS_INFO("Successfully converted CompressedImage to Protobuf");
        }
        
        // 发布 ROS 消息
        image_pub.publish(image_msg);
        camera_info_pub.publish(camera_info);
        compressed_pub.publish(compressed_msg);
        
        ROS_INFO("Published camera messages %d", count++);
        rate.sleep();
    }
    
    return 0;
}