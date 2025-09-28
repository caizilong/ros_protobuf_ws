#ifndef ROS_PROTOBUF_BRIDGE_UTILS_HPP
#define ROS_PROTOBUF_BRIDGE_UTILS_HPP

#include <ros/time.h>
#include <ros/duration.h>

namespace ros_protobuf_bridge {

inline uint64_t rosTimeToUint64(const ros::Time& time) {
    return static_cast<uint64_t>(time.sec) * 1000000000ULL + static_cast<uint64_t>(time.nsec);
}

inline ros::Time uint64ToRosTime(uint64_t timestamp) {
    ros::Time time;
    time.sec = static_cast<uint32_t>(timestamp / 1000000000ULL);
    time.nsec = static_cast<uint32_t>(timestamp % 1000000000ULL);
    return time;
}

} // namespace ros_protobuf_bridge

#endif // ROS_PROTOBUF_BRIDGE_UTILS_HPP