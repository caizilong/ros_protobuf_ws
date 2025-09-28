#ifndef ROS_PROTOBUF_BRIDGE_BASE_HPP
#define ROS_PROTOBUF_BRIDGE_BASE_HPP

#include <ros/ros.h>
#include <google/protobuf/message.h>

namespace ros_protobuf_bridge {

class BridgeBase {
public:
    BridgeBase() = default;
    virtual ~BridgeBase() = default;
    
    // 模板方法，提供通用接口
    template<typename RosType, typename ProtoType>
    bool convertRosToProtobuf(const RosType& ros_msg, ProtoType& proto_msg) {
        return rosToProtobufImpl(ros_msg, proto_msg);
    }
    
    template<typename ProtoType, typename RosType>
    bool convertProtobufToRos(const ProtoType& proto_msg, RosType& ros_msg) {
        return protobufToRosImpl(proto_msg, ros_msg);
    }

protected:
    // 具体的转换实现由子类提供
    template<typename RosType, typename ProtoType>
    bool rosToProtobufImpl(const RosType& ros_msg, ProtoType& proto_msg) {
        // 这里应该由具体的转换器实现
        // 为了编译通过，我们提供一个默认实现
        return false;
    }
    
    template<typename ProtoType, typename RosType>
    bool protobufToRosImpl(const ProtoType& proto_msg, RosType& ros_msg) {
        // 这里应该由具体的转换器实现
        // 为了编译通过，我们提供一个默认实现
        return false;
    }
};

} // namespace ros_protobuf_bridge

#endif // ROS_PROTOBUF_BRIDGE_BASE_HPP