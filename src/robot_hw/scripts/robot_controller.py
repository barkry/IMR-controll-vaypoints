#!/usr/bin/env python3

pi=3.14
import rclpy
from rclpy.node import Node
from std_msgs.msg import Float64
from nav_msgs.msg import Odometry
from geometry_msgs.msg import TransformStamped
from tf2_ros import TransformBroadcaster
import tf_transformations
from geometry_msgs.msg import Twist
from math import sin, cos
from std_srvs.srv import Empty
class DiffDriveOdometry(Node):
    def __init__(self):
        super().__init__('diff_drive_controller')
        
        self.declare_parameter('wheel_radius', 0.14)
        self.declare_parameter('wheel_base', 0.49)
        self.declare_parameter('encoder_resolution', 3600)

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
        # self.wheel_vel_pub = self.create_publisher(Float64, '/wheels_velocity', 10)
        # self.wheell_vel_pub = self.create_publisher(Float64, '/encoders/left', 5)
        # self.wheelr_vel_pub = self.create_publisher(Float64, '/encoders/right', 5)
        self.wheel_pos_l=0
        self.wheel_pos_r=0


        # Publisher for odometry
        self.odom_pub = self.create_publisher(Odometry, '/odom', 10)
        
        # TF broadcaster
        self.tf_broadcaster = TransformBroadcaster(self)
        self.cmd_vel_sub = self.create_subscription(Twist, '/cmd_vel1', self.cmd_vel_callback, 10)

        self.timer = self.create_timer(0.1, self.update_odometry)  # 10 Hz
        self.reset_odom_srv = self.create_service(Empty, '/odometry/reset_odometry', self.reset_odometry_callback)

    def left_encoder_callback(self, msg):
        self.left_encoder = msg.data / self.encoder_resolution
        
    def right_encoder_callback(self, msg):
        self.right_encoder = msg.data / self.encoder_resolution
        
    def calculate_odometry(self):
         # Calculate the difference in encoder readings
        # delta_left = self.left_encoder - self.prev_left_encoder
        # delta_right = self.right_encoder - self.prev_right_encoder
        delta_left = self.left_encoder-self.prev_left_encoder
        delta_right = self.right_encoder-self.prev_right_encoder
        # Update previous encoder readings
        # self.prev_left_encoder = self.left_encoder
        # self.prev_right_encoder = self.right_encoder

        # Calculate the distance each wheel has traveled
        distance_left = delta_left * self.wheel_radius*2*pi
        distance_right = delta_right * self.wheel_radius*2*pi

        # Calculate the average distance traveled
        distance = (distance_left + distance_right) / 2.0

        # Calculate the change in orientation
        delta_theta = (distance_right - distance_left) / self.wheel_base
        # Update the robot's position and orientation
        self.x = distance * cos(delta_theta)
        self.y = distance * sin(delta_theta)
        self.theta = delta_theta

    def publish_odometry(self):
        # Create an Odometry message
        
        odom = Odometry()
        odom.header.stamp = self.get_clock().now().to_msg()
        odom.header.frame_id = 'odom'  # Modified frame_idscan
        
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
        
        # Set the velocity (assuming no velocity information for now)
        odom.child_frame_id = 'base_link'  # Modified child_frame_id
        odom.twist.twist.linear.x = 0.0
        odom.twist.twist.linear.y = 0.0
        odom.twist.twist.angular.z = 0.0
        
        # Create and send the transform
        map = TransformStamped()
        map.header.stamp = self.get_clock().now().to_msg()
        map.header.frame_id = 'map'  # Modified frame_id
        map.child_frame_id = 'odom'  # Moving frame
        map.transform.translation.x = self.x
        map.transform.translation.y = self.y
        map.transform.translation.z = 0.0
        map.transform.rotation.x = quaternion[0]
        map.transform.rotation.y = quaternion[1]
        map.transform.rotation.z = quaternion[2]
        map.transform.rotation.w = quaternion[3]
        base_link = TransformStamped()
        base_link.header.stamp = self.get_clock().now().to_msg()
        base_link.header.frame_id = 'odom'  # Modified frame_id
        base_link.child_frame_id = 'base_link'  # Moving frame

        self.tf_broadcaster.sendTransform(map)
        self.tf_broadcaster.sendTransform(base_link)

        # Publish the odometry message
        self.odom_pub.publish(odom)
       
    def cmd_vel_callback(self, msg):
        left_wheel_velocity, right_wheel_velocity = self.twist_to_wheels_velocity(msg)
        left_wheel_velocity_msg = Float64()
        right_wheel_velocity_msg = Float64()


        self.wheel_pos_l+=left_wheel_velocity*5
        self.wheel_pos_r+=right_wheel_velocity*5

        left_wheel_velocity_msg.data = self.wheel_pos_l
        right_wheel_velocity_msg.data = self.wheel_pos_r
        self.wheell_vel_pub.publish(left_wheel_velocity_msg)
        # self.wheel_vel_pub.publish(wheel_vel_msg)
        self.wheelr_vel_pub.publish(right_wheel_velocity_msg)    
    def twist_to_wheels_velocity(self, twist):
        v = twist.linear.x  # Linear velocity
        omega = twist.angular.z  # Angular velocity

        # Calculate wheel velocities
        v_l = (2 * v - omega * self.wheel_base) / (2 * self.wheel_radius)
        v_r = (2 * v + omega * self.wheel_base) / (2 * self.wheel_radius)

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
