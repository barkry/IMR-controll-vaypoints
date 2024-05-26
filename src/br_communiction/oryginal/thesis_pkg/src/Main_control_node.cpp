/*
 * Main_control_node.cpp
 *
 *  Created on: Aug 4, 2023
 *      Author: Paweł Nowak
 */

#include "thesis_pkg/Main_control.hpp"



int main(int argc, char** argv) {


	ros::init(argc, argv, "Main_control_node");
	ros::NodeHandle nh("~");
	ros::Rate rate(10);
	Tq a;
	a.x=-5;
	a.y=0;
	a.theta=0;

	Tq b;
	b.x=5;
	b.y=0;
	b.theta=0;


	//pobranie trajektorii wzorcowej ustaw get_main_path = 1, przejazdy testowe get_main_path = 0
	Main_control test(nh,"/ref_robot","/main_robot","/ref_controller","/main_controller",
			"/ref_planner","/main_planner",a,b,rate.expectedCycleTime().toSec(),0,"Wzorcowa4.txt");


	ROS_INFO("Start testu numer: 1");

	std::cout<<" "<<std::endl;
	//Uruchomienie noda odpowiedzialnego za publikacje punktów przejazdowych.
	std::string command = "rosrun thesis_pkg via_points_publisher_node";
	test.command(command);

	std::cout<<" "<<std::endl;

	ros::Time start_time = ros::Time::now();
	ros::Duration t = ros::Time::now() - start_time;
	double t_sec = t.toSec();
	test.start_controllers();
	test.start_obstacles();



	while (ros::ok()) {
		t = ros::Time::now() - start_time;
		t_sec = t.toSec();
		ros::spinOnce();
			test.is_goal_reached();
			test.calc_indicators(0, t_sec);



		rate.sleep();
	}

	return 0;
}
