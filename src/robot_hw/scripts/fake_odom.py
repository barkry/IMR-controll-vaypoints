#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from std_msgs.msg import Float64
from geometry_msgs.msg import Twist

class MockupPublisher(Node):
    def __init__(self):
        super().__init__('Robot_Controlller_Mockup')
        self.left_wheel_pub = self.create_publisher(Float64, '/encoders/left', 10)
        self.right_wheel_pub = self.create_publisher(Float64, '/encoders/right', 10)
        self.timer = self.create_timer(1.0, self.publish_mockup_values)  # Publish every second
        self.cmd_vel_sub = self.create_subscription(Float64, '/wheels_velocity', self.cmd_vel_callback, 10)

        self.last_l=0
        self.last_r=0

    def publish_mockup_values(self):
        left_wheel_value = Float64()
        right_wheel_value = Float64()
        self.last_l=self.last_l+100.0
        self.last_r=self.last_r+100.0
        # Generate mockup values
        left_wheel_value.data = self.last_l
        right_wheel_value.data = self.last_r
        
        self.left_wheel_pub.publish(left_wheel_value)
        self.right_wheel_pub.publish(right_wheel_value)
        
        # self.get_logger().info(f'Publishing: Left Wheel: {left_wheel_value.data}, Right Wheel: {right_wheel_value.data}')


    def cmd_vel_callback(self, msg):
    # Process the received Twist message
    # Implement your logic here
        pass
def main(args=None):
    rclpy.init(args=args)
    node = MockupPublisher()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()