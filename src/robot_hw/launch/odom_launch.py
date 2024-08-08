import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node

def generate_launch_description():
    # Define package directories
    nav2_launch_dir = os.path.join(get_package_share_directory('nav2_bringup'), 'launch')
    robot_hw_dir = get_package_share_directory('robot_hw')
    
    # Define paths to parameter files
    params_file = os.path.join(robot_hw_dir, 'config', 'nav2_params.yaml')

    # Include the localization launch file from nav2_bringup
    # localization_launch_cmd = IncludeLaunchDescription(
    #     PythonLaunchDescriptionSource(
    #         os.path.join(nav2_launch_dir, 'slam_launch.py')),
    #         launch_arguments={
    #             'params_file': params_file,
    #             'use_sim_time': LaunchConfiguration('use_sim_time')
    #         }.items()
    # )

    # Define the launch description
    return LaunchDescription([
        # Declare launch arguments
        # DeclareLaunchArgument(
        #     'use_sim_time',
        #     default_value='true',
        #     description='Use simulation (Gazebo) clock if true'
        # ),
        # DeclareLaunchArgument(
        #     'autostart',
        #     default_value='true',
        #     description='Automatically startup the nav2 stack'
        # ),
        # Define nodes to be launched
        Node(
            package='robot_hw',
            executable='fake_odom.py',
            name='Robot_Hardware_Mockup',
            output='screen'
        ),
        Node(
            package='robot_hw',
            executable='robot_controller.py',
            name='Robot_Controller',
            output='screen',
        ),

        # Node(
        #     package='rviz2',
        #     executable='rviz2',
        #     name='rviz2',
        #     output='screen',
        #     arguments=['-d', os.path.join(robot_hw_dir, 'config', 'rviz_config.rviz')]
        # ),
        # Node(
        #     package='sick_safetyscanners2',
        #     executable='sick_safetyscanners2_node',
        #     name='sick_safetyscanners2_node',
        #     output='screen',
        #     emulate_tty=True,
        #     parameters=[{
        #         "frame_id": "scan",
        #         "sensor_ip": "192.168.1.10",
        #         "host_ip": "192.168.1.1",
        #         "interface_ip": "0.0.0.0",
        #         "host_udp_port": 6060,
        #         "channel": 0,
        #         "channel_enabled": True,
        #         "skip": 0,
        #         "angle_start": 0.0,
        #         "angle_end": 0.0,
        #         "time_offset": 0.0,
        #         "general_system_state": True,
        #         "derived_settings": True,
        #         "measurement_data": True,
        #         "intrusion_data": True,
        #         "application_io_data": True,
        #         "use_persistent_config": False,
        #         "min_intensities": 0.0
        #     }]
        # ),
        # Include the localization launch command
        #localization_launch_cmd
    ])

