#ifndef TURTLE_CLEANER_CPP__TURTLE_CLEANER_NODE_HPP_
#define TURTLE_CLEANER_CPP__TURTLE_CLEANER_NODE_HPP_

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim_msgs/msg/pose.hpp"

namespace turtle_cleaner_cpp
{
    enum class CleanState{
        DRIVING,
        TURN_TO_CHANGE,
        TURN_TO_DRIVE,
        CHANGING,
        FINISHED,
        RESET
    };

    class TurtleCleanerNode: public rclcpp::Node{
        public:
        TurtleCleanerNode();

        private:
        void Callback(const turtlesim_msgs::msg::Pose::SharedPtr msg);
        void control_loop();
        void send_velocity(double x, double z);
        double normalize(double angle) const;

        rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr TurtlePub_;
        rclcpp::Subscription<turtlesim_msgs::msg::Pose>::SharedPtr TurtleSub_;
        rclcpp::TimerBase::SharedPtr Timer_;

        turtlesim_msgs::msg::Pose Cpose;
        bool recieved_{false};

        CleanState state_{CleanState::DRIVING};
        double target_yaw_{0.0};
        double row_start_y_{0.0};
        bool sweeping_right_{true};
        int count_;
    };

} //namespace Turtle_Cleaner_CPP end

#endif