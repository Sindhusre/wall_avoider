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
    
    if (msg.x > 0 && msg.x < 11 && msg.y > 0 && msg.y < 11) {
       
        cmd.linear.x = 1.5;
      
    } else {
       while(std::chrono::steady_clock ::now()<deadline){
        cmd.linear.x=-1.5;
       }
      
     // i have to add teh chrono function here for oen second 
    
      if (msg.theta <= 0.0) {
        
        cmd.angular.z = 1.5708;
        
           //anti-clockwise (+90 deg in rad/s)
      } else {
        cmd.angular.z = -1.5708;  //clockwise (-90 deg in rad/s)
        
      }
      
    }
       
    publisher_->publish(cmd);
  }

  private:
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::Subscription<turtlesim_msgs::msg::Pose>::SharedPtr subscriber_;
  auto deadline=std::chrono::steady_clock::now()+2s;

};
int main(int argc,char *argv[]){

    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<Controller>());
    rclcpp::shutdown();
    return 0;
}
        
        
