#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "ros_robot_controller_msgs/msg/motors_state.hpp"
#include "ros_robot_controller_msgs/msg/motor_state.hpp"
#include <cmath>

class Cmd_2_Motor : public rclcpp::Node
{
    public:
        Cmd_2_Motor() : Node("cmd_2_motor_node")
        {
            cmd_vel_subscriber_ = this->create_subscription<geometry_msgs::msg::Twist>(
                "cmd_vel",
                10,
                std::bind(&Cmd_2_Motor::cmdVelCallback, this, std::placeholders::_1));

            motor_status_publisher_ = this->create_publisher<ros_robot_controller_msgs::msg::MotorsState>(
                "ros_robot_controller/set_motor",
                10
            );

            RCLCPP_INFO(this->get_logger(), "Cmd_2_Motor Node has been started.");

            // motor_timer_ = this->create_wall_timer(std::chrono::seconds(1),
            //     std::bind(&Cmd_2_Motor::publishMotorStatus, this));

        }

    private:
        const double wheel_radius_ = 0.03;
        const double wheel_separation_ = 0.1088;

        rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_subscriber_;
        rclcpp::Publisher<ros_robot_controller_msgs::msg::MotorsState>::SharedPtr motor_status_publisher_;
        // rclcpp::TimerBase::SharedPtr motor_timer_;

        void cmdVelCallback(const geometry_msgs::msg::Twist::SharedPtr msg)
        {
            double linear_velocity = msg -> linear.x;
            double angular_velocity = msg -> angular.z;

            // Calculating Wheel Velocities for a Differential Drive Robot
            // 
            // v_left  = v - (ω * L) / 2
            // v_right = v + (ω * L) / 2
            // where:
            // v     = linear velocity of the robot
            // ω     = angular velocity of the robot
            // L     = distance between the wheels (wheel separation)

            double v_left = linear_velocity - (angular_velocity * wheel_separation_ / 2);
            double v_right = linear_velocity + (angular_velocity * wheel_separation_ / 2);

            // Converting between velocity and rps
            // RPS = Velocity / 2πr
            // where:
            // RPS = revolutions per second
            // r   = wheel radius

            double rps_left = v_left / (2 * M_PI * wheel_radius_);
            double rps_right = v_right / (2 * M_PI * wheel_radius_);

            // Converting RPS to RPM
            // RPM = RPS * 60
            // where:
            // RPM = revolutions per minute

            double rpm_left = rps_left * 60;
            double rpm_right = rps_right * 60;
            RCLCPP_INFO(this->get_logger(), 
            "\n--- Motor Status ---\n"
            "Motor ID: 1 [Left Front]  | RPM: %.2f\n"
            "Motor ID: 3 [Left Rear]   | RPM: %.2f\n"
            "Motor ID: 2 [Right Front] | RPM: %.2f\n"
            "Motor ID: 4 [Right Rear]  | RPM: %.2f\n"
            "--------------------",
            rpm_left, rpm_left, rpm_right, rpm_right);

            // Prepare MotorsState message
            auto motor_msg = ros_robot_controller_msgs::msg::MotorsState();

            // Prepare motor states
            motor_msg.data.push_back(publishMotorStatus(1, rps_left));
            motor_msg.data.push_back(publishMotorStatus(2, rps_right));
            motor_msg.data.push_back(publishMotorStatus(3, rps_left));
            motor_msg.data.push_back(publishMotorStatus(4, rps_right));

            // Publish motor states
            motor_status_publisher_->publish(motor_msg);
        }

        ros_robot_controller_msgs::msg::MotorState publishMotorStatus(uint16_t id, double rps)
        {
            ros_robot_controller_msgs::msg::MotorState state;
            state.id = id;
            state.rps = rps;
            return state;
        }
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<Cmd_2_Motor>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}