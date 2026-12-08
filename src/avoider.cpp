#include<chrono>
#include<memory>
#include<string>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "/opt/ros/lyrical/include/turtlesim_msgs/turtlesim_msgs/msg/pose.hpp"


class Controller : public rclcpp::Node {
public:
  Controller() : Node("wallavoider") {
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
    subscriber_ = this->create_subscription<turtlesim_msgs::msg::Pose>(
      "/turtle1/pose", 10,
      [this](const turtlesim_msgs::msg::Pose & msg) {
        this->pose_callback(msg);
      });
  }

  void pose_callback(const turtlesim_msgs::msg::Pose & msg) {
    auto cmd = geometry_msgs::msg::Twist();
    
    if (msg.x > 0.5 && msg.x < 10.8 && msg.y > 0.5 && msg.y < 10.8) {
       
        cmd.linear.x = 1.5;
      
    } else{
    
      
      
      cmd.linear.x=1.5;
      cmd.angular.z=1.5;
      
    
    }


    
       
      
    
       
    publisher_->publish(cmd);
    //std::this_thread::sleep_for(std::chrono::seconds(1));
  }

  private:
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::Subscription<turtlesim_msgs::msg::Pose>::SharedPtr subscriber_;
  std::chrono::steady_clock::time_point deadline=std::chrono::steady_clock::now()+std::chrono::seconds(2);
  std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();

};
int main(int argc,char *argv[]){

    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<Controller>());
    rclcpp::shutdown();
    return 0;
}
        
        
