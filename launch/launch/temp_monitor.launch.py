# temperature_monitor/launch/temp_monitor.launch.py
from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        Node(
            package='temperature_monitor',
            executable='temp_publisher',
            name='publisher_node',
            output='screen'
        ),
        Node(
            package='temperature_monitor',
            executable='temp_subscriber',
            name='subscriber_node',
            output='screen'
        )
    ])