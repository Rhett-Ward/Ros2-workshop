#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim_msgs/msg/pose.hpp"

class HelloTurtleNode : public rclcpp::Node{
    public: HelloTurtleNode() 
    : Node("hello_turtle_node"), count_(0)
    {
        TurtleSub_ = this->create_subscription<turtlesim_msgs::msg::Pose>("/turtle1/pose",10,
            [this](const turtlesim_msgs::msg::Pose::SharedPtr msg){
                CPose = *msg;
                CPose.x = msg->x;
                CPose.y = msg->y;
                CPose.theta = msg->theta;
            });
        GeoPub_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
        timer_ = this->create_wall_timer(
            std::chrono::seconds(1), 
            [this](){
                count_++;
                auto msg = geometry_msgs::msg::Twist();
                msg.linear.x = count_;
                msg.angular.z = count_;
                GeoPub_ -> publish(msg);
                RCLCPP_INFO(this->get_logger(), "x: %f y: %f z: %f", CPose.x, CPose.y, CPose.theta);
                switch(count_){ 
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5: RCLCPP_INFO(this->get_logger(), "Hello, Turtle! Tick #%d", count_); break;
                    default: RCLCPP_INFO(this->get_logger(), "I am Turtle! Tick #%d", count_); break;
                    
                }
            });
    }
    private:
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr GeoPub_;
    rclcpp::Subscription<turtlesim_msgs::msg::Pose>::SharedPtr TurtleSub_;
    turtlesim_msgs::msg::Pose CPose;
    int count_;
};

int main(int argc, char ** argv){
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<HelloTurtleNode>());
    rclcpp::shutdown();
    return 0;
}
