from launch import LaunchDescription
from launch.actions import ExecuteProcess
from launch_ros.actions import Node

def generate_launch_description():
    turtlesim_node=Node(
        package='turtlesim',
        executable='turtlesim_node',
        name='sim'
    )
    
    wallavoider_node=Node(
        package='wallavoider',
        executable='wallavoider',
        name='controlling_node',
        output='screen'
        
        
    )
    turtle_pose= ExecuteProcess(
        cmd=['ros2' ,'topic','echo','turtle1/pose'],
        output='screen'
    )
        
    return LaunchDescription([
        turtlesim_node,
        wallavoider_node,
        turtle_pose
    ])