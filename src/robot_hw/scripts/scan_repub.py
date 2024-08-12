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
        self.get_logger().info('FakeScanPublisher node started.')
        self.subscriber=self.create_subscription(LaserScan,'/scan',self.scan_callback,10)
        self.scan=LaserScan()
    def scan_callback(self,msg):
        self.scan=msg
        self.scan.header.stamp = self.get_clock().now().to_msg()
        self.scan.header.frame_id = 'scaner'
        self.publisher_.publish(self.scan)

def main(args=None):
    rclpy.init(args=args)
    node = FakeScanPublisher()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()