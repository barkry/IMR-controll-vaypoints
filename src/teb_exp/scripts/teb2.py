#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import PoseStamped, Pose
from nav_msgs.msg import Path
import json

class PathRecorder(Node):
    def __init__(self):
        super().__init__('path_recorder')
        self.initial_pose = None
        self.goal_pose = None
        self.via_points = []
        self.local_path = []

        self.initial_pose_saved = False
        self.goal_pose_saved = False
        self.via_points_saved = False
        self.local_path_saved = False

        self.initial_pose_sub = self.create_subscription(
            PoseStamped,
            '/initialpose',  # Replace with your actual topic
            self.initial_pose_callback,
            10
        )

        self.goal_pose_sub = self.create_subscription(
            PoseStamped,
            '/goal_pose',  # Replace with your actual topic
            self.goal_pose_callback,
            10
        )

        self.via_points_sub = self.create_subscription(
            Path,
            '/via_points',  # Replace with your actual topic
            self.via_point_callback,
            10
        )

        self.local_path_sub = self.create_subscription(
            Path,
            '/plan',  # Replace with your actual topic
            self.local_path_callback,
            10
        )

    def initial_pose_callback(self, msg):
        if not self.initial_pose_saved:
            self.initial_pose = self.pose_to_dict(msg.pose)
            self.initial_pose_saved = True
            self.save_data()

    def goal_pose_callback(self, msg):
        if not self.goal_pose_saved:
            self.goal_pose = self.pose_to_dict(msg.pose)
            self.goal_pose_saved = True
            self.save_data()

    def via_point_callback(self, msg):
        if not self.via_points_saved:
            # Save only the first set of via points received
            self.via_points = [self.pose_to_dict(pose_stamped.pose) for pose_stamped in msg.poses]
            self.via_points_saved = True
            self.save_data()

    def local_path_callback(self, msg):
        if not self.local_path_saved:
            self.local_path = [self.pose_to_dict(pose.pose) for pose in msg.poses]
            self.local_path_saved = True
            self.save_data()

    def pose_to_dict(self, pose: Pose):
        return {
            'position': {
                'x': pose.position.x,
                'y': pose.position.y,
                'z': pose.position.z
            },
            'orientation': {
                'x': pose.orientation.x,
                'y': pose.orientation.y,
                'z': pose.orientation.z,
                'w': pose.orientation.w
            }
        }

    def save_data(self):
        data = {
            'initial_pose': self.initial_pose,
            'goal_pose': self.goal_pose,
            'via_points': self.via_points,
            'local_path': self.local_path
        }
        with open('path_data.json', 'w') as f:
            json.dump(data, f, indent=4)
        self.get_logger().info('Data saved to path_data.json')

def main(args=None):
    rclpy.init(args=args)
    path_recorder = PathRecorder()
    rclpy.spin(path_recorder)
    path_recorder.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
