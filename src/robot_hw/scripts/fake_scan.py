#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from sensor_msgs.msg import LaserScan
import math
import random

class FakeScanPublisher(Node):

    def __init__(self):
        super().__init__('fake_scan_publisher')
        self.publisher_ = self.create_publisher(LaserScan, '/scan1', 10)
        self.timer = self.create_timer(0.1, self.publish_scan)  # Publish every 0.1 seconds
        self.get_logger().info('FakeScanPublisher node started.')

    def publish_scan(self):
        scan = LaserScan()
    
        # Header
        scan.header.stamp = self.get_clock().now().to_msg()
        scan.header.frame_id = 'scaner'

    # Angle settings
        scan.angle_min = -math.pi / 2  # -45 degrees
        scan.angle_max = math.pi / 2   # 45 degrees
        scan.angle_increment = math.pi / 180  # 1 degree

    # Range settings
        scan.range_min = 0.1  # min range in meters
        scan.range_max = 10.0  # max range in meters

    # Simulate a wall at 5 meters distance
        wall_distance = 5.0
        scan.ranges = [wall_distance] * 121
        scan.intensities = [1.0] * 121  # Assuming maximum intensity for simplicity

        self.publisher_.publish(scan)
        # self.get_logger().info(f'Publishing fake scan data representing a wall at {wall_distance} meters.')

def main(args=None):
    rclpy.init(args=args)
    node = FakeScanPublisher()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()