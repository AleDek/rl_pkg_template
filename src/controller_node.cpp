#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float32.hpp>

#include <Eigen/Dense>


using namespace std::chrono_literals;

class Controller : public rclcpp::Node
{
    private:
        // Parametri
        double control_freq_;  
        std::string robot_frame_;

        // Dati
        double  fb_data_;
        std::mutex fb_mutex_;
        double  setpoint_;

        std_msgs::msg::Float32 u_msg_;
        double K_; 

        // ROS
        // tf2_ros::Buffer tf_buffer_;
        // tf2_ros::TransformListener tf_listener_;
        rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr feedback_sub_;
        rclcpp::Publisher<std_msgs::msg::Float32>::SharedPtr actuator_pub_;
        rclcpp::TimerBase::SharedPtr control_timer_;
        
    public:
        Controller() : Node("controller_node")
        {
            // Parametri configurabili
            declare_parameter("control_frequency", 20.0);
            declare_parameter("robot_frame", "base_link");

            // Inizializza parametri
            robot_frame_ = get_parameter("robot_frame").as_string();
            control_freq_ = get_parameter("control_frequency").as_double();

            // Subscriber
            feedback_sub_ = create_subscription<std_msgs::msg::Float32>("feedback", 1, std::bind(&Controller::feedback_cb, this, std::placeholders::_1));
            
            // Publisher
            actuator_pub_ = create_publisher<std_msgs::msg::Float32>("actuator", 10);

            //initialize state
            setpoint_ = 5.0;
            K_ = 1.0;

            // Timer per controllo
            control_timer_ = create_wall_timer(std::chrono::duration<double>(1.0 / control_freq_), std::bind(&Controller::control_loop, this));
        }

    private:
        
        void feedback_cb(const std_msgs::msg::Float32::UniquePtr msg)
        {
            std::lock_guard<std::mutex> lock(fb_mutex_);
            fb_data_ = msg->data;
        }

        void control_loop()
        {   
            
            {
                std::lock_guard<std::mutex> lock(fb_mutex_);
                u_msg_.data = K_* setpoint_ - fb_data_;

            }
            
            actuator_pub_->publish(u_msg_);
        }
   
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Controller>());
    rclcpp::shutdown();
    return 0;
}