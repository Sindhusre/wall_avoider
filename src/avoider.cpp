#include<chrono>
#include<memory>
#include<string>
#include<random>
#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "/opt/ros/lyrical/include/turtlesim_msgs/turtlesim_msgs/msg/pose.hpp"
class generating {

};

class Controller : public rclcpp::Node{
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
    std::random_device random;
    std::mt19937 gen(random());
    std::uniform_int_distribution<int>dist(-2,2);
    if (msg.x > 0.5 && msg.x < 10.8 && msg.y > 0.5 && msg.y < 10.8) {
      auto now = std::chrono::steady_clock::now();
      if(now-before >= std::chrono::seconds(1)){
      before=now;
      
      cmd.linear.x=dist(gen);
      cmd.angular.z=dist(gen);
      std::cout <<cmd.linear.x<<","<<cmd.angular.z<<std::endl;
      publisher_->publish(cmd);
    
    }
  } else{
    
      
      
      cmd.linear.x=1.5;
      cmd.angular.z=dist(gen);
      publisher_->publish(cmd);
    
    }
   
    //std::this_thread::sleep_for(std::chrono::seconds(1));
  }

  private:
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
  rclcpp::Subscription<turtlesim_msgs::msg::Pose>::SharedPtr subscriber_;
  std::chrono::steady_clock::time_point before =
      std::chrono::steady_clock::now() - std::chrono::seconds(2);

};
int main(int argc,char *argv[]){

    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<Controller>());
    rclcpp::shutdown();
    return 0;
}
        
        
