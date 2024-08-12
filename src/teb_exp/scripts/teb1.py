#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import PoseStamped
from nav_msgs.msg import Path

class TebPublisher(Node):
    def __init__(self):
        super().__init__('teb_publisher')

        # Create publishers for start, goal, and via positions
        self.start_pub = self.create_publisher(PoseStamped, '/initialpose', 10)
        self.goal_pub = self.create_publisher(PoseStamped, '/goal_pose', 10)
        self.via_pub = self.create_publisher(PoseStamped, '/via_points', 10)

        # Create subscriber for the computed path
        self.path_sub = self.create_subscription(Path, '/plan', self.path_callback, 10)

        # Define start, via, and goal points
        self.via_poses = [
            # self.create_pose(-4.0, -5.2, 0.0),  # Via point 1
            # self.create_pose(-10.5, 0.8, 0.0)   # Via point 2
        ]
        self.goal_pose = self.create_pose(-2.5, -1.2, 0.2)   # x, y, theta

        # Set a timer to publish start, via, and goal points in a loop
        self.timer = self.create_timer(1.0, self.publish_start_via_goal)  # Publish every 1 second

    def create_pose(self, x, y, theta):
        pose = PoseStamped()
        pose.header.frame_id = 'map'
        pose.pose.position.x = x
        pose.pose.position.y = y
        pose.pose.orientation.z = theta
        return pose

    def publish_start_via_goal(self):
        # Publish start pose (you can modify this to publish an actual start pose)
        start_pose = self.create_pose(0.0, 0.0, 0.0)  # Define start pose here
        self.start_pub.publish(start_pose)
        self.get_logger().info("Published start position.")

        # Publish via points
        for idx, pose in enumerate(self.via_poses):
            self.via_pub.publish(pose)
            self.get_logger().info(f"Published via position {idx + 1}.")

        # Publish goal pose
        self.goal_pub.publish(self.goal_pose)
        self.get_logger().info("Published goal position.")

    def path_callback(self, msg):
        self.get_logger().info("Received planned path.")
        # Handle the received path (e.g., send it to the robot controller)

def main(args=None):
    rclpy.init(args=args)
    teb_trajectory_planner = TebPublisher()
    rclpy.spin(teb_trajectory_planner)
    teb_trajectory_planner.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
