#include <ros/ros.h>
#include <sensor_msgs/Image.h>
#include <sensor_msgs/CameraInfo.h>
#include <sensor_msgs/CompressedImage.h>
#include "ros_protobuf_bridge/message_converter.hpp"
#include "camera.pb.h"

class CameraSubscriber {
public:
    CameraSubscriber() {
        image_sub_ = nh_.subscribe("camera/image", 10, &CameraSubscriber::imageCallback, this);
        camera_info_sub_ = nh_.subscribe("camera/camera_info", 10, &CameraSubscriber::cameraInfoCallback, this);
        compressed_sub_ = nh_.subscribe("camera/compressed", 10, &CameraSubscriber::compressedCallback, this);
    }
    
private:
    void imageCallback(const sensor_msgs::Image::ConstPtr& msg) {
        ROS_INFO("Received Image: %dx%d, encoding: %s", msg->width, msg->height, msg->encoding.c_str());
        
        // 将 ROS 消息转换为 Protobuf 消息
        ros_protobuf_bridge::proto::Image proto_image;
        if (converter_.convertImage(*msg, proto_image) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
            ROS_INFO("Converted to Protobuf: %dx%d, data size: %zu bytes", 
                     proto_image.width(), proto_image.height(), proto_image.data().size());
            
            // 验证往返转换
            sensor_msgs::Image verify_msg;
            if (converter_.convertImage(proto_image, verify_msg) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
                bool same_size = (verify_msg.data.size() == msg->data.size());
                bool same_encoding = (verify_msg.encoding == msg->encoding);
                ROS_INFO("Round-trip conversion: size_match=%s, encoding_match=%s", 
                         same_size ? "true" : "false", same_encoding ? "true" : "false");
            }
        }
    }
    
    void cameraInfoCallback(const sensor_msgs::CameraInfo::ConstPtr& msg) {
        ROS_INFO("Received CameraInfo: %dx%d, model: %s", 
                 msg->width, msg->height, msg->distortion_model.c_str());
        
        // 转换为 Protobuf
        ros_protobuf_bridge::proto::CameraInfo proto_info;
        if (converter_.convertCameraInfo(*msg, proto_info) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
            ROS_INFO("Converted CameraInfo: K matrix has %d elements, D has %d elements", 
                     proto_info.k_size(), proto_info.d_size());
            
            // 验证往返转换
            sensor_msgs::CameraInfo verify_msg;
            if (converter_.convertCameraInfo(proto_info, verify_msg) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
                bool same_model = (verify_msg.distortion_model == msg->distortion_model);
                bool same_d_size = (verify_msg.D.size() == msg->D.size());
                ROS_INFO("CameraInfo round-trip: model_match=%s, D_size_match=%s",
                         same_model ? "true" : "false", same_d_size ? "true" : "false");
            }
        }
    }
    
    void compressedCallback(const sensor_msgs::CompressedImage::ConstPtr& msg) {
        ROS_INFO("Received CompressedImage: format=%s, size=%zu bytes", 
                 msg->format.c_str(), msg->data.size());
        
        // 转换为 Protobuf
        ros_protobuf_bridge::proto::CompressedImage proto_compressed;
        if (converter_.convertCompressedImage(*msg, proto_compressed) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
            ROS_INFO("Converted CompressedImage: format=%s, size=%zu bytes",
                     proto_compressed.format().c_str(), proto_compressed.data().size());
            
            // 验证往返转换
            sensor_msgs::CompressedImage verify_msg;
            if (converter_.convertCompressedImage(proto_compressed, verify_msg) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
                bool same_format = (verify_msg.format == msg->format);
                bool same_size = (verify_msg.data.size() == msg->data.size());
                ROS_INFO("CompressedImage round-trip: format_match=%s, size_match=%s",
                         same_format ? "true" : "false", same_size ? "true" : "false");
            }
        }
    }
    
    ros::NodeHandle nh_;
    ros::Subscriber image_sub_;
    ros::Subscriber camera_info_sub_;
    ros::Subscriber compressed_sub_;
    ros_protobuf_bridge::MessageConverter converter_;
};

int main(int argc, char** argv) {
    ros::init(argc, argv, "camera_subscriber");
    
    CameraSubscriber subscriber;
    
    ROS_INFO("Camera subscriber started, waiting for messages...");
    ros::spin();
    
    return 0;
}