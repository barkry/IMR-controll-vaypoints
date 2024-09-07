#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from std_msgs.msg import Float64
from nav_msgs.msg import Odometry
from geometry_msgs.msg import TransformStamped
from tf2_ros import TransformBroadcaster
import tf_transformations
from geometry_msgs.msg import Twist
import math
from std_srvs.srv import Empty

class DiffDriveOdometry(Node):
    def __init__(self):
        super().__init__('diff_drive_controller')

        # Declare parameters
        self.declare_parameter('wheel_radius', 0.14)
        self.declare_parameter('wheel_base', 0.49)
        self.declare_parameter('encoder_resolution', 3600)

        # Retrieve parameters
        self.encoder_resolution = self.get_parameter('encoder_resolution').value
        self.wheel_radius = self.get_parameter('wheel_radius').value
        self.wheel_base = self.get_parameter('wheel_base').value

        # Initialize position and orientation
        self.x = 0.0
        self.y = 0.0
        self.theta = 0.0

        # Encoder readings
        self.left_encoder = 0.0
        self.right_encoder = 0.0

        # Previous encoder readings
        self.prev_left_encoder = 0.0
        self.prev_right_encoder = 0.0

        # Subscribers for encoder readings
        self.left_encoder_sub = self.create_subscription(Float64, '/encoders/left', self.left_encoder_callback, 10)
        self.right_encoder_sub = self.create_subscription(Float64, '/encoders/right', self.right_encoder_callback, 10)
        self.reset_odom_srv = self.create_service(Empty, '/odometry/reset_odometry', self.reset_odometry_callback)
        # Publisher for odometry
        self.odom_pub = self.create_publisher(Odometry, '/odom', 25)
        self.wheels_pub = self.create_publisher(Float64, '/wheels_velocity', 25)

        # TF broadcaster
        self.tf_broadcaster = TransformBroadcaster(self)

        # Subscription to cmd_vel to simulate wheel encoder updates
        self.cmd_vel_sub = self.create_subscription(Twist, '/cmd_vel', self.cmd_vel_callback, 10)
        self.left_encoder_sub = self.create_subscription(Float64, '/encoders/left', self.left_encoder_callback, 10)
        self.right_encoder_sub = self.create_subscription(Float64, '/encoders/right', self.right_encoder_callback, 10)
        # Timer to update odometry at 10 Hz
        self.timer = self.create_timer(0.1, self.update_odometry)

        # Service to reset odometry

        # Initialize static transform values (this should be dynamic in a real application)
        self.map_to_odom_translation = (0.0, 0.0, 0.0)
        self.map_to_odom_rotation = (0.0, 0.0, 0.0, 1.0)

    def left_encoder_callback(self, msg):
        self.left_encoder = msg.data / self.encoder_resolution

    def right_encoder_callback(self, msg):
        self.right_encoder = msg.data / self.encoder_resolution

    def calculate_odometry(self):
        # Calculate changes in encoder values
        delta_left = self.left_encoder - self.prev_left_encoder
        delta_right = self.right_encoder - self.prev_right_encoder

        # Update previous encoder values
        self.prev_left_encoder = self.left_encoder
        self.prev_right_encoder = self.right_encoder

        # Calculate the change in orientation
        delta_theta = (delta_right - delta_left) / self.wheel_base

        # Calculate the average distance traveled by the robot
        delta_s = (delta_right + delta_left) / 2.0

        # Update the robot's position
        self.x += delta_s * math.cos(self.theta + delta_theta / 2.0)
        self.y += delta_s * math.sin(self.theta + delta_theta / 2.0)
        self.theta += delta_theta

        # Normalize theta to the range [-π, π]
        self.theta = math.atan2(math.sin(self.theta), math.cos(self.theta))

    def publish_odometry(self):
    # Create an Odometry message
        odom = Odometry()
        odom.header.stamp = self.get_clock().now().to_msg()
        odom.header.frame_id = 'odom'
        odom.child_frame_id = 'map'

    # Set the position
        odom.pose.pose.position.x = self.x
        odom.pose.pose.position.y = self.y
        odom.pose.pose.position.z = 0.0

    # Set the orientation
        quaternion = tf_transformations.quaternion_from_euler(0, 0, self.theta)
        odom.pose.pose.orientation.x = quaternion[0]
        odom.pose.pose.orientation.y = quaternion[1]
        odom.pose.pose.orientation.z = quaternion[2]
        odom.pose.pose.orientation.w = quaternion[3]



    # Publish the odometry message
        self.odom_pub.publish(odom)

    # Create and send the base_link transform
        base_link = TransformStamped()
        base_link.header.stamp = self.get_clock().now().to_msg()
        base_link.header.frame_id = 'odom'
        base_link.child_frame_id = 'base_link'

        self.tf_broadcaster.sendTransform(base_link)

        # Create and send the scaner transform if applicable
        scaner = TransformStamped()
        scaner.header.stamp = self.get_clock().now().to_msg()
        scaner.header.frame_id = 'base_link'
        scaner.child_frame_id = 'scaner'
        scaner.transform.translation.x = 0.0
        scaner.transform.translation.y = 0.0
        scaner.transform.translation.z = 0.0
        scaner.transform.rotation.x = 0.0
        scaner.transform.rotation.y = 0.0
        scaner.transform.rotation.z = 0.0
        scaner.transform.rotation.w = 1.0
        self.tf_broadcaster.sendTransform(scaner)

        # Create and send the map->odom transform (static in this example)
        map_to_odom = TransformStamped()
        map_to_odom.header.stamp = self.get_clock().now().to_msg()
        map_to_odom.header.frame_id = 'map'
        
        
        map_to_odom.transform.translation.x = self.x
        map_to_odom.transform.translation.y = self.y
        map_to_odom.transform.translation.z = 0.0

    # Set the orientation
        map_to_odom.transform.rotation.x = quaternion[0]
        map_to_odom.transform.rotation.y = quaternion[1]
        map_to_odom.transform.rotation.z =  quaternion[2]   
        map_to_odom.transform.rotation.w = quaternion[3]

        map_to_odom.child_frame_id = 'odom'

        self.tf_broadcaster.sendTransform(map_to_odom)
        # print(self.x, self.y, self.theta)  # Print the odometry values
    def cmd_vel_callback(self, msg):
        left_wheel_velocity, right_wheel_velocity = self.twist_to_wheels_velocity(msg)
        self.wheel_pos_l += left_wheel_velocity * self.timer.timer_period_sec
        self.wheel_pos_r += right_wheel_velocity * self.timer.timer_period_sec

        # Simulate encoder messages
        self.left_encoder_callback(Float64(data=self.wheel_pos_l))
        self.right_encoder_callback(Float64(data=self.wheel_pos_r))

    def twist_to_wheels_velocity(self, twist):
        v = twist.linear.x
        omega = twist.angular.z

        v_l = (2 * v - omega * self.wheel_base) / (2 * math.pi*self.wheel_radius)
        v_r = (2 * v + omega * self.wheel_base) / (2 * math.pi*self.wheel_radius)

        return v_l, v_r

    def update_odometry(self):
        self.calculate_odometry()
        self.publish_odometry()

    def reset_odometry_callback(self, request, response):
        self.x = 0.0
        self.y = 0.0
        self.theta = 0.0
        self.prev_left_encoder = self.left_encoder
        self.prev_right_encoder = self.right_encoder
        self.get_logger().info('Odometry reset')
        return response
    
def main(args=None):
    rclpy.init(args=args)

    try:
        odometry_node = DiffDriveOdometry()
        rclpy.spin(odometry_node)
    except KeyboardInterrupt:
        pass
    finally:
        odometry_node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
