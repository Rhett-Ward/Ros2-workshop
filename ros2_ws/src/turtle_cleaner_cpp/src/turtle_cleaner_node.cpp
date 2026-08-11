#include <turtle_cleaner_node.hpp>

/*
Turtle Cleaner CPP
CPP and Ros2 Learning project, Inspired by the old Ros1 learning project, TurtleCleaner
Started on August 4th 2026.
*/

namespace{
    double kLinearSpeed = 2.0;
    double kAngularSpeed = 1.5;
    double kBoundaryMargin = .0001;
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
    turtle_cleaner_cpp::CleanState s;
    double temp_theta;
    double temp_x;
    double temp_y;
    bool hit_wall;
    switch (s) {

    case CleanState::DRIVING: {
        if(Cpose.y == kMaxY){
            s = CleanState::FINISHED;
            break;
        }
            switch (int(normalize(Cpose.theta)/M_PI)){
            case 1:
            {
                while (Cpose.x != (kMaxX - kBoundaryMargin))
                {
                    hit_wall = false;
                }
                hit_wall = true;
                break;
            }
            case -1:
            {
                while (Cpose.x != (kMinX + kBoundaryMargin))
                {/*facing left*/
                    hit_wall = false;
                }
                hit_wall = true;
                break;
            }
            default:
                RCLCPP_INFO(this->get_logger(), "ERROR, INCORRECT ANGLE");
                break;
            }
            if (hit_wall){
                send_velocity(0.0, 0.0);
                temp_y = Cpose.y;
                target_yaw_ = -M_PI_2;
                s = CleanState::TURN_TO_CHANGE;
            } else {
                send_velocity(kLinearSpeed, 0.0);
            }
            break;
    }

        case CleanState::CHANGING: {
            double diff = temp_y - Cpose.y;
            while(diff != 1){
                send_velocity(1.0, 0.0);
                diff = temp_y - Cpose.y;
                if(diff > 1.0){
                    send_velocity(-1.0, 0.0);
                }
            }
            send_velocity(0.0, 0.0);
            s = CleanState::TURN_TO_DRIVE;
            break;
        }
        case CleanState::TURN_TO_CHANGE: {
        while(normalize(target_yaw_ + Cpose.theta) != 0){
                send_velocity(0.0, kAngularSpeed);
            }
            send_velocity(0.0, 0.0);
            s = CleanState::CHANGING;
            break;
        }
        case CleanState::TURN_TO_DRIVE: {
            target_yaw_ = 0;
            while(normalize(target_yaw_ + Cpose.theta) != 0){
                send_velocity(0.0, kAngularSpeed);
            }
            send_velocity(0.0, 0.0);
            s = CleanState::DRIVING;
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
    msg.linear.x = 0; // Linear velocity.
    msg.angular.z = 0; // Angular velocity.

    TurtlePub_->publish(msg); // Publish message.

}

class TurtleCleanerNode : public rclcpp::Node{
    public: TurtleCleanerNode()
    : Node("This turtle Cleans"), count_(0)
    {
        TurtlePub_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);

        TurtleSub_ = this->create_subscription<turtlesim_msgs::msg::Pose>("/turtle1/cmd_vel", 10, Callback);

        Timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100),
            [this](){
                count_++;
                control_loop();
            });

    } 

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

    turtle_cleaner_cpp::CleanState state_{turtle_cleaner_cpp::CleanState::DRIVING};
    double target_yaw_{0.0};
    double row_start_y_{0.0};
    bool sweeping_right_{true};

    int count_;

};

int main(int argc, char** argv){
    rclcpp::init(argc,argv);

    rclcpp::spin(std::make_shared<TurtleCleanerNode>());

    rclcpp::shutdown();

    return 0;
}