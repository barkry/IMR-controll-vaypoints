/*
 * via_points_pub_node.cpp
 *
 *  Created on: Aug 5, 2023
 *      Author: user
 */




#include <ros/ros.h>
#include <geometry_msgs/Point32.h>
#include <nav_msgs/Path.h>
#include <fstream>

// Globalna zmienna do przechowywania ścieżki
nav_msgs::Path path_msg;
// Globalna zmienna przechowujaca nazwe pliku.
std::string nazwaPliku="/home/user/catkin_ws/src/thesis_pkg/scenariusze/scenariusz1.txt";

// Funkcja do dodawania punktu do ścieżki
void addPoint(double x, double y, double z = 0.0)
{
    geometry_msgs::PoseStamped pose;
    pose.pose.position.x = x;
    pose.pose.position.y = y;
    pose.pose.position.z = z;
    path_msg.poses.push_back(pose);
}

//Funkcja do odczutu punktów przejazdowych z pliku i dodanie ich do scieżki.
void readPointsFromFile(const std::string& filename)
{
    // Czyścimy ścieżkę przed dodaniem nowych punktów
    path_msg.poses.clear();

    std::ifstream file(filename);
    if (!file.is_open())
    {
        ROS_ERROR("Could not open file: %s", filename.c_str());
        return;
    }

    double x, y;
    while (file >> x >> y)
    {
        addPoint(x, y);
    }

    file.close();
}

void shutdownCallback(const ros::TimerEvent& event) {
    ROS_INFO("Koniec publikowania punktow przejazdowych.");
    ros::shutdown();
}

int main(int argc, char** argv)
{

    ros::init(argc, argv, "via_points_publisher_node");
    ros::NodeHandle nh;
    ros::Publisher path_publisher = nh.advertise<nav_msgs::Path>("via_points", 10);
    ros::Rate rate(1); // 1 Hz
    ros::Timer timer = nh.createTimer(ros::Duration(5.0), shutdownCallback, true);
    readPointsFromFile(nazwaPliku);
    ROS_INFO("Rozpoczecie publikowania punktow przejazdowych.");
    while (ros::ok())
    {
        path_msg.header.frame_id = "odom";



        path_publisher.publish(path_msg);

        ros::spinOnce();


        rate.sleep();
    }

    return 0;
}
