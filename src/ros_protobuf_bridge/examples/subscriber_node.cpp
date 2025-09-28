#include <ros/ros.h>
#include <sensor_msgs/LaserScan.h>
#include "ros_protobuf_bridge/message_converter.hpp"
#include "sensor.pb.h"

class LaserScanSubscriber {
public:
    LaserScanSubscriber() {
        ros_sub_ = nh_.subscribe("ros_scan", 10, &LaserScanSubscriber::scanCallback, this);
    }
    
private:
    void scanCallback(const sensor_msgs::LaserScan::ConstPtr& msg) {
        ROS_INFO("Received LaserScan: %zu ranges", msg->ranges.size());
        
        // 将 ROS 消息转换为 Protobuf 消息
        ros_protobuf_bridge::proto::LaserScan proto_scan;
        if (converter_.convertLaserScan(*msg, proto_scan) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
            ROS_INFO("Converted to Protobuf: %d ranges", proto_scan.ranges_size());
            
            // 可以在这里对 Protobuf 消息进行处理
            
            // 将 Protobuf 消息转换回 ROS 消息进行验证
            sensor_msgs::LaserScan verify_msg;
            if (converter_.convertLaserScan(proto_scan, verify_msg) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
                ROS_INFO("Round-trip conversion successful");
            }
        }
    }
    
    ros::NodeHandle nh_;
    ros::Subscriber ros_sub_;
    ros_protobuf_bridge::MessageConverter converter_;
};

int main(int argc, char** argv) {
    ros::init(argc, argv, "protobuf_subscriber");
    
    LaserScanSubscriber subscriber;
    
    ros::spin();
    
    return 0;
}