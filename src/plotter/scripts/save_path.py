#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from nav_msgs.msg import Path
from geometry_msgs.msg import PoseStamped
import os
import signal
import atexit

class GlobalPlanRecorder(Node):
    def __init__(self):
        super().__init__('global_plan_recorder')
        self.plan_sub = self.create_subscription(Path, '/plan_smoothed', self.plan_callback, 10)
        
        self.path = Path()
        self.path.header.frame_id = 'map'
        
        self.recorded_path_file = os.path.join(os.getenv('HOME'), 'recorded_global_plan.txt')

        # Create a timer to save data at 20 Hz (every 0.05 seconds)
        self.timer = self.create_timer(0.05, self.save_current_pose)

        # Register the exit handlers
        signal.signal(signal.SIGINT, self.signal_handler)
        atexit.register(self.save_path_to_file_at_exit)

    def plan_callback(self, msg):
        self.path = msg

    def save_current_path(self):
        self.save_path_to_file()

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
        plan_recorder = GlobalPlanRecorder()
        rclpy.spin(plan_recorder)
    except KeyboardInterrupt:
        pass
    finally:
        plan_recorder.save_path_to_file()
        plan_recorder.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
