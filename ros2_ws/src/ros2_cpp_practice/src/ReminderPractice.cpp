#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim_msgs/msg/pose.hpp"

class HelloTurtleNode : public rclcpp::Node{
    public: HelloTurtleNode()
    : Node ("helloturtlenode"),count_(0){

        PracSub_ = this->create_subscription<turtlesim_msgs::msg::Pose>("/turtle1/pose",10,
        [this](const turtlesim_msgs::msg::Pose::SharedPtr msg){
            Cpose = *msg;
            Cpose.x = msg->x;
            Cpose.y = msg->y;
            Cpose.theta = msg->theta;
            Cpose.angular_velocity = msg->angular_velocity;
            Cpose.linear_velocity = msg->linear_velocity;
        });

        PracPub_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);

        timer_ = this->create_wall_timer(
            std::chrono::seconds(1),
            [this](){
                count_++;
                auto msg = geometry_msgs::msg::Twist();
                msg.linear.x = count_;
                msg.angular.z = count_;
                PracPub_->publish(msg);
                RCLCPP_INFO(this->get_logger(), "the current count is: %d", count_);
                RCLCPP_INFO(this->get_logger(), "x: %f y: %f z: %f", Cpose.x, Cpose.y, Cpose.theta);
            }
        );
    }

    private:
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr PracPub_;
    rclcpp::Subscription<turtlesim_msgs::msg::Pose>::SharedPtr PracSub_;
    turtlesim_msgs::msg::Pose Cpose;
    int count_;
    rclcpp::TimerBase::SharedPtr timer_;
};


int main(int argc, char ** argv){

    rclcpp::init(argc, argv);

    rclcpp::spin(std::make_shared<HelloTurtleNode>());

    rclcpp::shutdown();

    return 0;

}