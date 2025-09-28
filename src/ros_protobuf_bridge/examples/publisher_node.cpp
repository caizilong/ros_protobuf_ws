#include <ros/ros.h>
#include <sensor_msgs/LaserScan.h>
#include "ros_protobuf_bridge/message_converter.hpp"
#include "sensor.pb.h"

int main(int argc, char** argv) {
    ros::init(argc, argv, "protobuf_publisher");
    ros::NodeHandle nh;
    
    ros::Publisher ros_pub = nh.advertise<sensor_msgs::LaserScan>("ros_scan", 10);
    ros::Rate rate(10); // 10 Hz
    
    ros_protobuf_bridge::MessageConverter converter;
    
    int count = 0;
    while (ros::ok()) {
        // 创建 ROS 消息
        sensor_msgs::LaserScan ros_scan;
        ros_scan.header.stamp = ros::Time::now();
        ros_scan.header.frame_id = "laser_frame";
        ros_scan.angle_min = -1.57;
        ros_scan.angle_max = 1.57;
        ros_scan.angle_increment = 3.14 / 180;
        ros_scan.time_increment = 0.0;
        ros_scan.scan_time = 0.1;
        ros_scan.range_min = 0.1;
        ros_scan.range_max = 10.0;
        
        // 生成一些示例数据
        int num_readings = 181; // 从 -90 到 90 度
        ros_scan.ranges.resize(num_readings);
        ros_scan.intensities.resize(num_readings);
        for(int i = 0; i < num_readings; ++i){
            ros_scan.ranges[i] = 5.0 + 2.0 * sin(count * 0.1 + i * 0.1);
            ros_scan.intensities[i] = 100.0;
        }
        
        // 转换为 Protobuf 消息
        ros_protobuf_bridge::proto::LaserScan proto_scan;
        if (converter.convertLaserScan(ros_scan, proto_scan) == ros_protobuf_bridge::MessageConverter::ConversionResult::SUCCESS) {
            ROS_INFO("Successfully converted ROS message to Protobuf");
            
            // 这里可以进行 Protobuf 消息的序列化、传输等操作
            std::string serialized_data;
            if (proto_scan.SerializeToString(&serialized_data)) {
                ROS_INFO("Protobuf message serialized, size: %zu bytes", serialized_data.size());
            }
        }
        
        // 发布 ROS 消息
        ros_pub.publish(ros_scan);
        
        ROS_INFO("Published LaserScan message %d", count++);
        rate.sleep();
    }
    
    return 0;
}