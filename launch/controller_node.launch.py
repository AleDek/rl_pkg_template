from launch import LaunchDescription
import launch_ros.actions
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration

def generate_launch_description():
    return LaunchDescription([
        # 'use_sim_time' will be set on all nodes following the line above
        # uncomment ONLY when work with simulation (e.g. gazebo) to use published clock instead of current time
        #launch_ros.actions.SetParameter(name='use_sim_time', value=True), 

        # Nodo controller
        Node(
            package='rl_pkg_template',
            executable='controller_node',
            name='controller_node',
            output='screen',
            parameters=[
                {
                    'control_frequency': 20.0,
                    'robot_frame': "base_link"
                }
            ],
            remappings=[
                ('feedback', '/my_feedback'),
                ('actuator', '/my_actuator')
            ]
        )
    ])
