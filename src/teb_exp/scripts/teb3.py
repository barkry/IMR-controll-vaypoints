#!/usr/bin/env python3

import json
import matplotlib.pyplot as plt

# Load data from JSON
with open('path_data.json', 'r') as f:
    data = json.load(f)

def plot_combined_path():
    plt.figure(figsize=(10, 6))

    # Plot initial pose
    initial_pose = data['initial_pose']['position']
    plt.plot(initial_pose['x'], initial_pose['y'], 'go', label='Initial Pose')

    # Plot goal pose
    goal_pose = data['goal_pose']['position']
    plt.plot(goal_pose['x'], goal_pose['y'], 'ro', label='Goal Pose')

    # Plot via points
    via_points = data['via_points']
    via_x = [p['position']['x'] for p in via_points]
    via_y = [p['position']['y'] for p in via_points]
    plt.plot(via_x, via_y, 'bo', label='Via Points')

    # Connect initial pose, via points, and goal pose
    all_x = [initial_pose['x']] + via_x + [goal_pose['x']]
    all_y = [initial_pose['y']] + via_y + [goal_pose['y']]
    plt.plot(all_x, 'k--', label='Planned Path')

    # Plot local path
    local_path = data['local_path']
    local_x = [p['position']['x'] for p in local_path]
    local_y = [p['position']['y'] for p in local_path]
    plt.plot(local_x, local_y, 'm-', label='Local Path')

    plt.legend()
    plt.xlabel('X Position')
    plt.ylabel('Y Position')
    plt.title('Combined Path Visualization')
    plt.grid(True)
    plt.axis('equal')  # Ensures equal scaling on both axes
    plt.show()

if __name__ == '__main__':
    plot_combined_path()
