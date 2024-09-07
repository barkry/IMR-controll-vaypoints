import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, ExecuteProcess

from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration, Command

from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
import launch_ros

def generate_launch_description():
    # Define package directories
    package_description = "imr_description"
    robot_hw = "robot_hw"

    default_xacro_file = os.path.join(
        get_package_share_directory(    package_description), "models/urdf", "imr_robot.xacro"
    )
    
    # You may need to change the path as follows if the above doesn't work:
    # default_xacro_file = os.path.join("/root/magisterka/src", robot_description, "urdf", "imr_robot.xacro")
    rviz_config_file = os.path.join(
        get_package_share_directory(robot_hw), "config", "rviz.rviz"
    )
    robot_hw_dir = get_package_share_directory('robot_hw')

    # Define the launch description
    return LaunchDescription([
        # Declare the use_sim_time launch argument
        DeclareLaunchArgument(
            "xacro_file",
            default_value=default_xacro_file,  # Set the default value here
            description="Absolute path to the Xacro file"
        ),

        # Convert Xacro to URDF
        ExecuteProcess(
            cmd=["xacro", LaunchConfiguration("xacro_file")],
            shell=True,
        ),

        # Launch robot_state_publisher
        # Node(
        #     package="robot_state_publisher",
        #     executable="robot_state_publisher",
        #     name="robot_state_publisher",
        #     output="screen",
        #     parameters=[
        #         {
        #             "use_sim_time": True,
        #             "robot_description": Command(
        #                 [
        #                     "xacro ",
        #                     LaunchConfiguration("xacro_file"),
        #                 ]
        #             ),
        #         }
        #     ],  # Set to True if using simulation time
        # ),

        # Launch RViz
        # Node(
        #     package="rviz2",
        #     executable="rviz2",
        #     name="rviz2",
        #     output="screen",
        #     arguments=['-d', rviz_config_file],
        #     parameters=[
        #         {"use_sim_time": False}
        #     ]
        # ),

        # Node(
        #     package='robot_hw',
        #     executable='fake_odom.py',
        #     name='Robot_Hardware_Mockup',
        #     output='screen'
        # ),
        Node(
            package='robot_hw',
            executable='robot_controller.py',
            name='Robot_Controller',
            output='screen',
        ),
        Node(
            package='robot_hw',
            executable='fake_odom.py',
            name='BR_Node',
            output='screen',
        ),
        Node(
            package='robot_hw',
            executable='fake_scan.py',
            name='Sick_Node',
            output='screen',
        ),
    ])
