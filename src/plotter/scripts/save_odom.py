#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from nav_msgs.msg import Odometry
from geometry_msgs.msg import PoseStamped
from nav_msgs.msg import Path
import os
import signal
import atexit

class PathRecorder(Node):
    def __init__(self):
        super().__init__('path_recorder')
        self.path_pub = self.create_publisher(Path, '/recorded_path', 10)
        self.odom_sub = self.create_subscription(Odometry, '/odom', self.odom_callback, 10)
        
        self.path = Path()
        self.path.header.frame_id = 'odom'
        
        self.recorded_path_file = os.path.join(os.getenv('HOME'), 'recorded_path.txt')

        self.current_pose = None

        # Create a timer to save data at 20 Hz (every 0.05 seconds)
        self.timer = self.create_timer(0.05, self.save_current_pose)

        # Register the exit handlers
        signal.signal(signal.SIGINT, self.signal_handler)
        atexit.register(self.save_path_to_file_at_exit)

    def odom_callback(self, msg):
        pose = PoseStamped()
        pose.header = msg.header
        pose.pose = msg.pose.pose
        self.current_pose = pose

    def save_current_pose(self):
        if self.current_pose:
            self.path.poses.append(self.current_pose)
            self.path_pub.publish(self.path)

    def save_path_to_file(self):
        with open(self.recorded_path_file, 'w') as file:
            for pose in self.path.poses:
                file.write(f"{pose.pose.position.x}, {pose.pose.position.y}, {pose.pose.position.z}, "
                           f"{pose.pose.orientation.x}, {pose.pose.orientation.y}, {pose.pose.orientation.z}, {pose.pose.orientation.w}\n")

    def save_path_to_file_at_exit(self):
        self.get_logger().info("Saving path to file...")
        self.save_path_to_file()

    def signal_handler(self, sig, frame):
        self.get_logger().info("Interrupt received, shutting down...")
        rclpy.shutdown()

def main(args=None):
    rclpy.init(args=args)
    
    try:
        odometry_node = PathRecorder()
        rclpy.spin(odometry_node)
    except KeyboardInterrupt:
        pass
    finally:
        odometry_node.save_path_to_file()
        odometry_node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from nav_msgs.msg import Odometry
from geometry_msgs.msg import PoseStamped
from nav_msgs.msg import Path
import os
import signal
import atexit

class PathRecorder(Node):
    def __init__(self):
        super().__init__('path_recorder')
        self.path_pub = self.create_publisher(Path, '/recorded_path', 10)
        self.odom_sub = self.create_subscription(Odometry, '/odom', self.odom_callback, 10)
        
        self.path = Path()
        self.path.header.frame_id = 'odom'
        
        self.recorded_path_file = os.path.join(os.getenv('HOME'), 'recorded_path.txt')

        self.current_pose = None

        # Create a timer to save data at 20 Hz (every 0.05 seconds)
        self.timer = self.create_timer(0.05, self.save_current_pose)

        # Register the exit handlers
        signal.signal(signal.SIGINT, self.signal_handler)
        atexit.register(self.save_path_to_file_at_exit)

    def odom_callback(self, msg):
        pose = PoseStamped()
        pose.header = msg.header
        pose.pose = msg.pose.pose
        self.current_pose = pose

    def save_current_pose(self):
        if self.current_pose:
            self.path.poses.append(self.current_pose)
            self.path_pub.publish(self.path)

    def save_path_to_file(self):
        with open(self.recorded_path_file, 'w') as file:
            for pose in self.path.poses:
                file.write(f"{pose.pose.position.x}, {pose.pose.position.y}, {pose.pose.position.z}, "
                           f"{pose.pose.orientation.x}, {pose.pose.orientation.y}, {pose.pose.orientation.z}, {pose.pose.orientation.w}\n")

    def save_path_to_file_at_exit(self):
        self.get_logger().info("Saving path to file...")
        self.save_path_to_file()

    def signal_handler(self, sig, frame):
        self.get_logger().info("Interrupt received, shutting down...")
        rclpy.shutdown()

def main(args=None):
    rclpy.init(args=args)
    
    try:
        odometry_node = PathRecorder()
        rclpy.spin(odometry_node)
    except KeyboardInterrupt:
        pass
    finally:
        odometry_node.save_path_to_file()
        odometry_node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
