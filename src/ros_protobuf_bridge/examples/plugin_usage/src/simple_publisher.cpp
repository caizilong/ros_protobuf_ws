#include <ros/ros.h>
#include <sensor_msgs/LaserScan.h>
#include <geometry_msgs/Pose.h>

// 包含ROS Protobuf Bridge库
#include <ros_protobuf_bridge/message_converter.hpp>

// 包含生成的protobuf头文件
#include "sensor.pb.h"
#include "geometry.pb.h"

class SimplePublisher {
public:
    SimplePublisher() : nh_(), converter_() {
        // 创建发布者
        laser_pub_ = nh_.advertise<sensor_msgs::LaserScan>("laser_scan", 10);
        pose_pub_ = nh_.advertise<geometry_msgs::Pose>("robot_pose", 10);
        
        // 设置定时器
        timer_ = nh_.createTimer(ros::Duration(0.1), &SimplePublisher::publishData, this);
        
        ROS_INFO("Simple Publisher with ROS Protobuf Bridge initialized");
    }

private:
    void publishData(const ros::TimerEvent&) {
        publishLaserScan();
        publishPose();
    }
    
    void publishLaserScan() {
        // 创建ROS激光雷达消息
        sensor_msgs::LaserScan laser_msg;
        laser_msg.header.stamp = ros::Time::now();
        laser_msg.header.frame_id = "laser_frame";
        laser_msg.angle_min = -M_PI;
        laser_msg.angle_max = M_PI;
        laser_msg.angle_increment = M_PI / 180.0;
        laser_msg.range_min = 0.1;
        laser_msg.range_max = 10.0;
        
        // 生成示例数据
        int num_readings = 360;
        laser_msg.ranges.resize(num_readings);
        laser_msg.intensities.resize(num_readings);
        
        for (int i = 0; i < num_readings; ++i) {
            laser_msg.ranges[i] = 5.0 + sin(ros::Time::now().toSec() + i * 0.01);
            laser_msg.intensities[i] = 100.0;
        }
        
        // 演示ROS到Protobuf的转换
        ros_protobuf_bridge::proto::LaserScan proto_laser;
        if (converter_.convertLaserScan(laser_msg, proto_laser)) {
            // 序列化演示
            std::string serialized_data;
            if (proto_laser.SerializeToString(&serialized_data)) {
                ROS_DEBUG("LaserScan serialized to %zu bytes", serialized_data.size());
                
                // 反序列化验证
                ros_protobuf_bridge::proto::LaserScan deserialized_laser;
                if (deserialized_laser.ParseFromString(serialized_data)) {
                    sensor_msgs::LaserScan recovered_msg;
                    if (converter_.convertLaserScan(deserialized_laser, recovered_msg)) {
                        ROS_DEBUG("Round-trip conversion successful");
                    }
                }
            }
        }
        
        // 发布ROS消息
        laser_pub_.publish(laser_msg);
    }
    
    void publishPose() {
        // 创建ROS位姿消息
        geometry_msgs::Pose pose_msg;
        
        double t = ros::Time::now().toSec();
        pose_msg.position.x = cos(t * 0.5);
        pose_msg.position.y = sin(t * 0.5);
        pose_msg.position.z = 0.0;
        
        pose_msg.orientation.x = 0.0;
        pose_msg.orientation.y = 0.0;
        pose_msg.orientation.z = sin(t * 0.25);
        pose_msg.orientation.w = cos(t * 0.25);
        
        // 演示几何消息转换
        ros_protobuf_bridge::proto::Pose proto_pose;
        if (converter_.convertPose(pose_msg, proto_pose)) {
            ROS_DEBUG("Pose converted to protobuf: pos(%.2f, %.2f, %.2f)", 
                     proto_pose.position().x(), 
                     proto_pose.position().y(), 
                     proto_pose.position().z());
        }
        
        // 发布ROS消息
        pose_pub_.publish(pose_msg);
    }
    
    ros::NodeHandle nh_;
    ros::Publisher laser_pub_;
    ros::Publisher pose_pub_;
    ros::Timer timer_;
    ros_protobuf_bridge::MessageConverter converter_;
};

int main(int argc, char** argv) {
    ros::init(argc, argv, "simple_publisher");
    
    try {
        SimplePublisher publisher;
        ros::spin();
    } catch (const std::exception& e) {
        ROS_ERROR("Exception in simple_publisher: %s", e.what());
        return 1;
    }
    
    return 0;
}