#include </home/orb-ros/Ros2-workshop/ros2_ws/src/turtle_cleaner_cpp/include/turtle_cleaner_cpp/turtle_cleaner_node.hpp>

/*
Turtle Cleaner CPP
CPP and Ros2 Learn ing project, Inspired by the old Ros1 learning project, TurtleCleaner
Started on August 4th 2026.
*/  

namespace{
    double kLinearSpeed = 2.0;
    double kAngularSpeed =  .1;
    double kBoundaryMargin = .01;
    double kMinX = 0.0;
    double kMaxX = 11.09;
    double kMaxY = 11.1;
    double kMinY = 0;
}

double turtle_cleaner_cpp::TurtleCleanerNode::normalize(double angle) const
        {
            while (angle > M_PI) {angle -= 2.0 * M_PI;}
            while (angle < -M_PI) {angle += 2.0 * M_PI;}
            return angle;
        }

void turtle_cleaner_cpp::TurtleCleanerNode::Callback(const turtlesim_msgs::msg::Pose::SharedPtr msg){
    Cpose = *msg;
    Cpose.x = msg->x;
    Cpose.y = msg->y;
    Cpose.theta = msg->theta;
    Cpose.angular_velocity = msg->angular_velocity;
    Cpose.linear_velocity = msg->linear_velocity;
}

void turtle_cleaner_cpp::TurtleCleanerNode::control_loop(){
    double temp_theta;
    double temp_x;
    double temp_y;
    bool hit_wall;
    switch (turtle_cleaner_cpp::TurtleCleanerNode::state_){
        case CleanState::DRIVING: {
            if(Cpose.y == kMaxY){
                turtle_cleaner_cpp::TurtleCleanerNode::state_ = CleanState::FINISHED;
                break;
            }

                #pragma region Driving Checks
                switch (int(normalize(Cpose.theta)/M_PI)){
                    case 0:
                    {
                        if (Cpose.x < (kMaxX - kBoundaryMargin)) // if current pos is less then max pos, then not hitting wall
                        {
                            RCLCPP_INFO(this->get_logger(), "Current X: %f", Cpose.x); //track current x for debugging
                            hit_wall = false;
                        } else {
                            RCLCPP_INFO(this->get_logger(), "Right Wall X: %f", Cpose.x); //Stats for debugging
                            hit_wall = true;
                        }
                        break; // Break free from normalize switch statement
                    }

                    case -1: // supposed to be for facing left
                    {
                        if (Cpose.x != (kMinX + kBoundaryMargin))
                        {/*facing left*/
                            hit_wall = false;
                        } else{
                            hit_wall = true;
                        }
                    break;
                    }

                    default:
                    {
                        //Debug Prints
                        RCLCPP_INFO(this->get_logger(), "ERROR, INCORRECT ANGLE");
                        RCLCPP_INFO(this->get_logger(), "ERROR, Angle: %f", Cpose.theta);
                        RCLCPP_INFO(this->get_logger(), "ERROR, Result: %d", int(normalize(Cpose.theta)/M_PI));
                        break;
                    }
                }
                #pragma endregion Driving Checks

                //Outside of normalize switch, still in Driving state
                if (hit_wall){ // If hitting wall, stop and change state to turn to change
                    send_velocity(0.0, 0.0); // stop motion
                    temp_y = Cpose.y; // store current level
                    target_yaw_ = -M_PI_2; // set the yaw to turn downwards
                    RCLCPP_INFO(this->get_logger(), "Target Yaw %f", target_yaw_); // Debugging print
                    RCLCPP_INFO(this->get_logger(), "Driving -> Changing"); // Debugging / Progress tracking print
                    turtle_cleaner_cpp::TurtleCleanerNode::state_ = CleanState::TURN_TO_CHANGE; // Change state to turn to change
                } else {
                    send_velocity(kLinearSpeed, 0.0);
                }
            break;
        }

        case CleanState::CHANGING: {
            double diff = temp_y - Cpose.y;
            if(diff > 0.0 || diff < 0.0){
                RCLCPP_INFO(this->get_logger(), "Diff: %f", diff); // Debugging print 
                send_velocity(1.0, 0.0);
                diff = temp_y - Cpose.y;
                if(diff > 1.0) {
                    RCLCPP_INFO(this->get_logger(), "Diff 1.0: %f", diff);
                    send_velocity(-1.0, 0.0);
                }
            } else {
                RCLCPP_INFO(this->get_logger(), "Diff else: %f", diff);
                send_velocity(0.0, 0.0);
                turtle_cleaner_cpp::TurtleCleanerNode::state_ = CleanState::TURN_TO_DRIVE;
            }
            break;
        }

        case CleanState::TURN_TO_CHANGE: {
            target_yaw_ = (((int) target_yaw_ * 100) / 100);
            if(normalize(target_yaw_ + Cpose.theta) != 0){
                RCLCPP_INFO(this->get_logger(), "Normalized yaw: %f", normalize(target_yaw_ + Cpose.theta));
                send_velocity(0.0, kAngularSpeed);
            }else{
            send_velocity(0.0, 0.0);
            turtle_cleaner_cpp::TurtleCleanerNode::state_ = CleanState::CHANGING;
            }
            break;
        }

        case CleanState::TURN_TO_DRIVE: {
            if(normalize(target_yaw_ + Cpose.theta) != 0){
                send_velocity(0.0, kAngularSpeed);
            } else {
                send_velocity(0.0, 0.0);
                turtle_cleaner_cpp::TurtleCleanerNode::state_ = CleanState::DRIVING;
            }
                break;
            }

        case CleanState::FINISHED: {
            return;
        }

        case CleanState::RESET: {
            
        }
    }
}

void turtle_cleaner_cpp::TurtleCleanerNode::send_velocity(double x, double z){

    auto msg = geometry_msgs::msg::Twist(); // Create Message.
    msg.linear.x = x; // Linear velocity.
    msg.angular.z = z; // Angular velocity.

    TurtlePub_->publish(msg); // Publish message.

}

    turtle_cleaner_cpp::TurtleCleanerNode::TurtleCleanerNode()
    : Node("This_turtle_Cleans"), count_(0)
    {
        TurtlePub_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);

        TurtleSub_ = this->create_subscription<turtlesim_msgs::msg::Pose>("/turtle1/pose", 10, 
        [this](const turtlesim_msgs::msg::Pose::SharedPtr msg) {this-> Callback(msg);});

        Timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100),
            [this](){
                count_++;
                control_loop();
            });

    };

int main(int argc, char** argv){
    rclcpp::init(argc,argv);

    rclcpp::spin(std::make_shared<turtle_cleaner_cpp::TurtleCleanerNode>());

    rclcpp::shutdown();

    return 0;
}