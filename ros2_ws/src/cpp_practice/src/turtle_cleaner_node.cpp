#include "rclcpp/rclcpp.hpp"

//void move(double speed, double distance, bool isForward);

//rclcpp::Publisher velocity_publisher

int main(int argc, char * argv[]){
    rclcpp::init(argc, argv);

    //var name = library:function<input>();
    //starts up the node by auto detecting variable type, making a shared pointer to it, and creating a node called "turtle Cleaner"
    auto node = std::make_shared<rclcpp::Node>("Turtle_Cleaner");

    //kind of like print, information to be output when info called on node
    RCLCPP_INFO(node->get_logger(), "turtle cleaner node started");

    //keep node alive
    rclcpp::spin(node);

    //kill node
    rclcpp::shutdown();
    
    return 0;
}

/*
void move(double speed, double distance, bool isForward){
    geometry_msgs::Twist vel_msg;
    
    velocity_publisher = node.advertise<geometry_msgs::Twist>("/turtle1/cmd_vel", 10);
}
    */