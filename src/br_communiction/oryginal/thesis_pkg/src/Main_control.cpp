/*
 * main_control.cpp
 *
 *  Created on: Aug 3, 2023
 *      Author: Paweł Nowak
 */


#include "../include/thesis_pkg/Main_control.hpp"


Main_control::Main_control(ros::NodeHandle& nh, std::string ref_robot_name, std::string main_robot_name, std::string ref_controller_name,
		std::string main_controller_name, std::string ref_planner_name, std::string main_planner_name,
		Tq q_start, Tq q_end, double dt, bool get_main_path, std::string nazwaPliku){

	this->nh=nh;
	this->ref_robot_name=ref_robot_name;
	this->main_robot_name=main_robot_name;
	this->ref_controller_name=ref_controller_name;
	this->main_controller_name=main_controller_name;
	this->ref_planner_name=ref_planner_name;
	this->main_planner_name=main_planner_name;
	this->q_start=q_start;
	this->q_end=q_end;
	this->dt=dt;
	this->get_main_path=get_main_path;
	this->goal_reached=false;
	this->nazwaPliku=nazwaPliku;
	if(!get_main_path){

		this->get_path_from_file(nazwaPliku);}

	this->set_clients();

	this->get_config();

	this->reset_indicators_vals();

	this->stop_controllers();

	this->stop_obstacles();

	this->reset_obstacles_poses();

	this->reset_robots_poses(this->q_start);

	this->set_sub();

}

void Main_control::set_clients(){
	if(get_main_path)
		this->ref_controller_client=this->nh.serviceClient<dynamic_reconfigure::Reconfigure>(this->ref_controller_name+"/set_parameters");
	this->main_controller_client=this->nh.serviceClient<dynamic_reconfigure::Reconfigure>(this->main_controller_name+"/set_parameters");
	if(get_main_path)
		this->ref_robot_client=this->nh.serviceClient<dynamic_reconfigure::Reconfigure>(this->ref_robot_name+"/set_parameters");
	this->main_robot_client=this->nh.serviceClient<dynamic_reconfigure::Reconfigure>(this->main_robot_name+"/set_parameters");
	this->obstacle_client=this->nh.serviceClient<dynamic_reconfigure::Reconfigure>("/obstacle_publisher_and_visualizer/set_parameters");
}

void Main_control::get_config(){
	if(get_main_path)
		this->ref_controller_client.call(this->srv_req, this->srv_res);
	else this->main_controller_client.call(this->srv_req, this->srv_res);
	this->controllers_config=this->srv_res.config;

	if(get_main_path)
		this->ref_robot_client.call(this->srv_req, this->srv_res);
	else main_robot_client.call(this->srv_req, this->srv_res);
	this->robots_config=this->srv_res.config;

	this->obstacle_client.call(this->srv_req, this->srv_res);
	this->obstacle_config=srv_res.config;


}

void Main_control::start_controllers(){


	this->controllers_config.bools[0].value = true;

	this->controllers_srv.request.config=controllers_config;

	if(get_main_path)
		this->ref_controller_client.call(this->controllers_srv);
	this->main_controller_client.call(this->controllers_srv);

}

void Main_control::stop_controllers(){

	this->controllers_config.bools[0].value = false;

	this->controllers_srv.request.config=controllers_config;

	if(get_main_path)
		this->ref_controller_client.call(this->controllers_srv);
	this->main_controller_client.call(this->controllers_srv);
}

void Main_control::start_obstacles(){
	this->obstacle_config.bools[0].value=true;
	this->obstacle_srv.request.config=obstacle_config;
	this->obstacle_client.call(this->obstacle_srv);
}

void Main_control::stop_obstacles(){
	this->obstacle_config.bools[0].value=false;
	this->obstacle_srv.request.config=obstacle_config;
	this->obstacle_client.call(this->obstacle_srv);
}

void Main_control::reset_obstacles_poses(){
	this->obstacle_config.bools[0].value=false;
	this->obstacle_config.bools[1].value=true;
	this->obstacle_srv.request.config=obstacle_config;
	this->obstacle_client.call(this->obstacle_srv);
}

void Main_control::reset_robots_poses(Tq q_0){

	this->robots_config.bools[0].value=true;
	this->robots_config.doubles[0].value=q_0.x;
	this->robots_config.doubles[1].value=q_0.y;
	this->robots_config.doubles[2].value=q_0.theta;

	this->robots_srv.request.config=robots_config;
	if(get_main_path)
		this->ref_robot_client.call(this->robots_srv);
	this->main_robot_client.call(this->robots_srv);
}

void Main_control::is_goal_reached(){
	//this->goal_reached=(Tq::isInRange(this->q_ref,this->q_end) && Tq::isInRange(this->q_main,this->q_end)) ? true : false;
	if(get_main_path)
		this->goal_reached=(Tq::isInRange(this->q_ref,this->q_end)) ? true : false;
	else this->goal_reached=(Tq::isInRange(this->q_main,this->q_end)) ? true : false;

	if(time_from_start>50) goal_reached=true;

}

void Main_control::set_goal_reached(){

	this->goal_reached = true;
}

void Main_control::reset_indicators_vals(){

	this->ISE_val=0.0;
	this->IAE_val=0.0;
	this->LMS_val=0.0;
	this->ADM_val=0.0;
	this->ITSE_val=0.0;
	this->ITAE_val=0.0;
	this->ME_val=0.0;
	this->STD_val=0.0;
	this->ME_data.clear();
	this->LMS_data.clear();
}

void Main_control::ISE(){

	this->ISE_val+=((pow((this->q_ref.x-this->q_main.x),2)+pow((this->q_ref.y-this->q_main.y),2))*this->dt);

}

void Main_control::IAE(){

	this->IAE_val+=((std::abs(this->q_ref.x-this->q_main.x)+std::abs(this->q_ref.y-this->q_main.y))*this->dt);

}

void Main_control::LMS(){

	if(goal_reached){
		std::sort(this->LMS_data.begin(), this->LMS_data.end());
		if(this->LMS_data.size()%2==1){
			this->LMS_val=this->LMS_data[this->LMS_data.size()/2];
		}else{
			this->LMS_val=(this->LMS_data[(this->LMS_data.size() - 1) / 2] + this->LMS_data[this->LMS_data.size() / 2]) / 2.0;
		}
	}else{
		this->LMS_data.push_back((pow((this->q_ref.x-this->q_main.x),2)+pow((this->q_ref.y-this->q_main.y),2)));
	}

}

void Main_control::ADM(){

	if(goal_reached){
		for (const auto& value : this->LMS_data) {
			this->ADM_val += std::abs(value - this->LMS_val);
		}
		this->ADM_val/=this->LMS_data.size();
	}

}

void Main_control::ITSE(double t_0, double t){

	this->ITSE_val+=((t-t_0)*(pow((this->q_ref.x-this->q_main.x),2)+pow((this->q_ref.y-this->q_main.y),2))*this->dt);

}

void Main_control::ITAE(double t_0, double t){

	this->ITAE_val+=((t-t_0)*(std::abs(this->q_ref.x-this->q_main.x)+std::abs(this->q_ref.y-this->q_main.y))*this->dt);

}
void Main_control::ME(){
	if(goal_reached){
		for (const auto& value : this->ME_data) {
			this->ME_val += value;
		}
		this->ME_val/=this->ME_data.size();

	}else this->ME_data.push_back(sqrt(pow((this->q_ref.x-this->q_main.x),2)+pow((this->q_ref.y-this->q_main.y),2)));
}

void Main_control::STD(){
	if(goal_reached){
		for ( auto& value : this->ME_data) {
			value= pow((value-this->ME_val),2);
			STD_val+=value;
		}
		this->STD_val/=this->ME_data.size()-1;
		this->STD_val=sqrt(this->STD_val);
	}
}



#define ESTIMATOR_PREAMBULE			"ISE,IAE,LMS,ADM,ITSE,ITAE,ME,STD\n"

#define ESTIMATOR_PATTERN 		    ISE_val<<"," <<IAE_val<< "," << LMS_val << "," << ADM_val << "," 		\
		<< ITSE_val << "," << ITAE_val << "," << ME_val << "," << STD_val<< "," <<time_from_start<< "\n"

bool Main_control::saveEstimatorsToFile(const std::string & nazwaPliku)
{
	bool err = true;

	std::ifstream plik(nazwaPliku);

	if(plik)
	{
		std::ofstream myplik(nazwaPliku, std::ios::app);
		if (myplik.is_open()) {

			myplik << ESTIMATOR_PATTERN;

			myplik.close();
			err = false;
		}
	}
	else if(!plik)
	{
		std::ofstream myplik(nazwaPliku);
		if (myplik.is_open()) {

			myplik << ESTIMATOR_PREAMBULE;
			myplik << ESTIMATOR_PATTERN;

			myplik.close();
			err = false;
		}
	}
	return err;
}



void Main_control::calc_indicators(double t_0, double t){
	static bool state;
	static int NumberOfTests=5;
	static int TestNumber=1;
	static int i=0;
	static double start_time= ros::Time::now().toSec();

	double t_own = ros::Time::now().toSec() - start_time;

	this->time_from_start=t_own;
	if(this->get_main_path){
		NumberOfTests=1;
		std::string nazwaPliku="Wzorcowa4.csv";
		save_main_path(nazwaPliku);

	}else{
		this->q_ref=ref_path[i];
		std::string nazwaPliku="Test"+std::to_string(TestNumber)+".csv";
		save_main_path(nazwaPliku);
		if(i==static_cast<int>(ref_path.size()))
		{}else i++;
	}
	if(goal_reached){
		if(!state){
			this->ISE();
			this->IAE();
			this->LMS();
			this->ADM();
			this->ITSE(t_0, t_own);
			this->ITAE(t_0, t_own);
			this->ME();
			this->STD();
			state=true;
			ROS_INFO("ISE = %f",this->ISE_val);
			ROS_INFO("IAE = %f",this->IAE_val);
			ROS_INFO("LMS = %f",this->LMS_val);
			ROS_INFO("ADM = %f",this->ADM_val);
			ROS_INFO("ITSE = %f",this->ITSE_val);
			ROS_INFO("ITAE = %f",this->ITAE_val);
			ROS_INFO("ME = %f",this->ME_val);
			ROS_INFO("STD = %f",this->STD_val);
			ROS_INFO("Czas testu: %f",this->time_from_start);
			std::cout<<" "<<std::endl;
			i=0;
			this->saveEstimatorsToFile("wskazniki_jakosci.csv");
			if(TestNumber<NumberOfTests){
				ROS_INFO("Koniec testu numer: %d", TestNumber);
				TestNumber++;
				this->stop_controllers();
				this->reset_robots_poses(this->q_start);
				this->reset_obstacles_poses();
				this->reset_indicators_vals();
				std::cout<<" "<<std::endl;
				std::cout<<" "<<std::endl;
				ROS_INFO("Start testu numer: %d",TestNumber);
				std::cout<<" "<<std::endl;
				std::string command = "rosrun thesis_pkg via_points_pub_node";
				this->command(command);
				start_time= ros::Time::now().toSec();
				this->start_controllers();
				this->start_obstacles();
				std::cout<<" "<<std::endl;



			}else{
				ROS_INFO("Liczba zadanych testow zostala osiagnieta.");
				exit(0);
			}

		}

	}
	else{
		this->ISE();
		this->IAE();
		this->LMS();
		this->ADM();
		this->ITSE(t_0, t_own);
		this->ITAE(t_0, t_own);
		this->ME();
		this->STD();
		state = false;
	}

}
void Main_control::set_sub(){
	if(this->main_robot_name == "real_robot"){
		this->pose_ref_sub=this->nh.subscribe("/ros_pose", 1, &Main_control::pose_ref_callback, this);
		this->pose_main_sub=this->nh.subscribe("/ros_pose", 1, &Main_control::pose_main_callback, this);}
	else{
		this->pose_ref_sub=this->nh.subscribe(this->main_robot_name+"/model_pose", 1, &Main_control::pose_ref_callback, this);
		this->pose_main_sub=this->nh.subscribe(this->main_robot_name+"/model_pose", 1, &Main_control::pose_main_callback, this);
	}
}

void Main_control::pose_ref_callback(const geometry_msgs::Pose2D::ConstPtr &pose_ref_data){

	this->q_ref.x=pose_ref_data->x;
	this->q_ref.y=pose_ref_data->y;
	this->q_ref.theta=pose_ref_data->theta;

}
void Main_control::pose_main_callback(const geometry_msgs::Pose2D::ConstPtr &pose_main_data){

	this->q_main.x=pose_main_data->x;
	this->q_main.y=pose_main_data->y;
	this->q_main.theta=pose_main_data->theta;


}

void Main_control::command(std::string command){

	std::system(command.c_str());


}

#define MAIN_PATH_PREAMBULE			"x,y,theta,time_from_start\n"

#define MAIN_PATH_PATTERN 		    this->q_ref.x<<"," <<this->q_ref.y<< "," << this->q_ref.theta << "," << this->time_from_start <<  "\n"
#define REF_PATH_PATTERN			this->q_main.x<<"," <<this->q_main.y<< "," << this->q_main.theta << "," << this->time_from_start <<  "\n"
void Main_control::save_main_path(const std::string & nazwaPliku){

	std::ifstream plik(nazwaPliku);

	if(plik)
	{
		std::ofstream myplik(nazwaPliku, std::ios::app);
		if (myplik.is_open()) {
			if(this->get_main_path)
				myplik << MAIN_PATH_PATTERN;
			else myplik << REF_PATH_PATTERN;

			myplik.close();
		}
	}
	else if(!plik)
	{
		std::ofstream myplik(nazwaPliku);
		if (myplik.is_open()) {

			myplik << MAIN_PATH_PREAMBULE;
			if(this->get_main_path)
				myplik << MAIN_PATH_PATTERN;
			else myplik << REF_PATH_PATTERN;
			myplik.close();
		}
	}



}

void Main_control::get_path_from_file(const std::string & nazwaPliku){
	ROS_INFO("Pobieranie wzorcowej sciezki z pliku.");
	std::ifstream file(nazwaPliku);
	std::string line;
	ref_path.clear();
	// Pomijamy nagłówek
	std::getline(file, line);

	while (std::getline(file, line)) {
		std::istringstream iss(line);
		Tq point;
		char delimiter;

		if (!(iss >> point.x >> delimiter >> point.y >> delimiter >> point.theta >> delimiter )) {
			std::cerr << "Błąd wczytywania linii: " << line << std::endl;
			continue;
		}

		this->ref_path.push_back(point);
	}
	ROS_INFO("Zakonczenie pobierania wzorcowej sciezki z pliku. Liczba probek %d",  static_cast<int>(ref_path.size()));
	std::cout <<""<<std::endl;
}
