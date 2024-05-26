/**
 *  @author Paweł Nowak
 *  @date Lipiec 2023
 */

#ifndef INCLUDE_THESIS_PKG_MAIN_CONTROL_HPP_
#define INCLUDE_THESIS_PKG_MAIN_CONTROL_HPP_
#include "ros/ros.h"
#include <tf/transform_broadcaster.h>
#include <geometry_msgs/Pose2D.h>
#include <geometry_msgs/Twist.h>
#include <dynamic_reconfigure/server.h>
#include <controller/ControllerReconfigureConfig.h>
#include <controller/Robot_modelReconfigureConfig.h>
#include <traj_gen/OdomReconfigureConfig.h>
#include <teb_local_planner/obstacleReconfigureConfig.h>
#include <sstream>
#include <string>
#include <iostream>
#include <fstream>

/**
 * @struct Tq
 * @brief Struktura pomocnicza zawierająca składowe pozycji.
 *
 */
struct Tq{
	double x;
	double y;
	double theta;

	void operator+=(float i )
	{
	    x += i;
	    y += i;
	    theta += i;
	}

	bool operator==(Tq q){

	const float treshold=0.0001f;

	return isInRange(x, q.x, treshold) && isInRange(y, q.y, treshold) && isInRange(theta, q.theta, treshold) ? true : false;

	}


	static bool isInRange(float a, float b, const float range)
	{
		return (a>=b-range && a<=b+range) ?  true :  false;
	}

	static bool isInRange(Tq a,Tq b, const float range=0.08f)
	{

		return Tq::isInRange(a.x, b.x, range) && Tq::isInRange(a.y, b.y, range) && Tq::isInRange(fmod(a.theta, 2*M_PI), b.theta, range) ? true : false;
	}
};

/**
 * @class Main_control
 * @brief Klasa tworząca głównego zarządce nodów, który dodatkowo oblicza wzkaźniki jakościowe.
 *
 */
class Main_control{

public:

	Main_control(ros::NodeHandle& nh,std::string ref_robot_name, std::string main_robot_name, std::string ref_controller_name,
			std::string main_controller_name, std::string ref_planner_name, std::string main_planner_name,
			Tq q_start, Tq q_end, double dt,bool get_main_path,std::string nazwaPliku);
	/**
	 * @brief Metoda tworząca clientów dynamicznych rekonfiguracji.
	 */
	void set_clients();
	/**
	 * @brief Metoda pobierająca konfigi od clientów.
	 */
	void get_config();
	/**
	 * @brief Metoda, która startuje sterowniki obu robotów.
	 */
	void start_controllers();
	/**
	 * @brief Metoda, która zatrzymuje sterowniki obu robotów.
	 */
	void stop_controllers();
	/**
	 * @brief Metoda, która uruchamia ruch przeszkód.
	 */
	void start_obstacles();
	/**
	 * @brief Metoda, która zatrzymuje ruch przeszkód.
	 */
	void stop_obstacles();
	/**
	 * @brief Metoda, która resetuje pozycje przeszkód.
	 */
	void reset_obstacles_poses();
	/**
	 * @brief Metoda, która resetuje pozycje obu robotów.
	 */
	void reset_robots_poses(Tq q_0);
	/**
	 * @brief Metoda sprawdzająca czy punkt końcowy został osiągnięty.
	 */
	void is_goal_reached();
	/**
	 * @brief Metoda pozwalająca ustawić, że punkt końcowy został ościągnięty.
	 */
	void set_goal_reached();
	/**
	 * @brief Metoda resetująca wartości wskaźników.
	 */
	void reset_indicators_vals();
	/**
	 * @brief Metoda obliczająca wskaźnik ISE. Całka z kwadratu różnicy pozycji obu robotów.
	 */
	void ISE();
	/**
	 * @brief Metoda obliczająca wskaźnik IAE. Całka z modułu różnicy pozycji obu robotów.
	 */
	void IAE();
	/**
	 * @brief Metoda obliczająca wskaźnik LMS. Mediana różnicy pozycji obu robotów.
	 */
	void LMS();
	/**
	 * @brief Metoda obliczająca wskaźnik ADM. – Średnia odległość różnicy pozycji obu robotów od mediany.
	 */
	void ADM();
	/**
	 * @brief Metoda obliczająca wskaźnik ITSE. Całka iloczynu czasu i kwadratu różnicy pozycji obu robotów.
	 */
	void ITSE(double t_0, double t);
	/**
	 * @brief Metoda oblsicszająca wskaźnik ITAE. Całka iloczynu czasu i modułu różnicy pozycji obu robotów.
	 */
	void ITAE(double t_0, double t);
	/**
	 * @brief Metoda obliczająca średni uchyb.
	 */
	void ME();
	/**
	 * @brief Metoda obliczająca odchylenie standardowe uchybu.
	 */
	void STD();
	/**
	 * @brief Metoda obliczająca wskaźniki.
	 */
	void calc_indicators (double t_0, double t);
	/**
	 * @brief Metoda zapisująca wskazniki do pliku po symulacji.
	 */
	bool saveEstimatorsToFile(const std::string & nazwaPliku);
	/**
	 * @brief Metoda tworząca subscriberów.
	 */
	void set_sub();
	/**
	 * @brief Metoda pobierająca aktualną pozycje robota referencyjnego.
	 */
	void pose_ref_callback(const geometry_msgs::Pose2D::ConstPtr &pose_ref_data);
	/**
	 * @brief Metoda pobierająca aktualną pozycje robota głównego.
	 */
	void pose_main_callback(const geometry_msgs::Pose2D::ConstPtr &pose_main_data);
	/**
	 * @brief Metoda do uruchamiania komend z terminala.
	 */
	void command(std::string command);
	/**
	 * @brief Metoda zapisująca scieżkę wzorcową do pliku.
	 */
	void save_main_path(const std::string & nazwaPliku);
	/**
	 * @brief Metoda pobierająca scieżkę wzorcową z pliku.
	 */
	void get_path_from_file(const std::string & nazwaPliku);

protected:
	/// Nazwa noda robota referencyjnego.
	std::string ref_robot_name;
	/// Nazwa noda robota głownego.
	std::string main_robot_name;
	/// Nazwa noda sterownika robota referencyjnego.
	std::string ref_controller_name;
	/// Nazwa noda sterownika robota głownego.
	std::string main_controller_name;
	/// Nazwa noda plannera robota referencyjnego.
	std::string ref_planner_name;
	/// Nazwa noda plannera robota głownego.
	std::string main_planner_name;
	/// Pozycja startowa.
	Tq q_start,
	/// Pozycja końcowa.
	q_end,
	/// Pozycja robota referencyjnego.
	q_ref,
	/// Pozycja robota głównego.
	q_main;
	/// Czas próbkowania
	double dt;
	/// Zmienna przechowująca informację, czy ma zostać zapisany pierwszy przejazd do pliku.
	bool get_main_path;
	/// Zmienna przevhowująca czas od startu testu.
	double time_from_start;
	std::vector<Tq> ref_path;
    /// Zmienna potwierdzająca dojechanie robotów do celu
    bool goal_reached;
	/// Wartość wskaźnika ISE
    double ISE_val;
	/// Wartość wskaźnika IAE
    double IAE_val;
	/// Wartość wskaźnika LMS
    double LMS_val;
    /// Wektor z kwadratami uchybów pozycji
    std::vector<double> LMS_data;
	/// Wartość wskaźnika ADM
    double ADM_val;
	/// Wartość wskaźnika ITSE
    double ITSE_val;
	/// Wartość wskaźnika ITAE
    double ITAE_val;
    /// Wartość średnia uchybu.
    double ME_val;
    /// Wektor uchybów
    std::vector<double> ME_data;
    /// Odchylenie standardowe normy uchybu.
    double STD_val;
    /// Node Handle
    ros::NodeHandle nh;
	/// Client dynamicznej reconfiguracji parametrów dla sterownika robota referencyjnego.
	ros::ServiceClient ref_controller_client;
	/// Client dynamicznej rekonfiguracji parametrów dla sterownika robota głownego.
	ros::ServiceClient main_controller_client;
	/// Client dynamicznej rekonfiguracji parametrów dla robota referencyjnego.
	ros::ServiceClient ref_robot_client;
	/// Client dynamicznej rekonfiguracji parametrów dla robota głownego.
	ros::ServiceClient main_robot_client;
	/// Client dynamicznej rekonfiguracji parametrów dla noda publikującego przeszkody.
	ros::ServiceClient obstacle_client;
	/// Konfiguraca dynamicznej rekonfiguracji parametrów dla sterowników.
	dynamic_reconfigure::Config controllers_config;
	/// Konfiguraca dynamicznej rekonfiguracji parametrów dla robotów.
	dynamic_reconfigure::Config robots_config;
	/// Konfiguraca dynamicznej rekonfiguracji parametrów dla noda publikującego przeszkody.
	dynamic_reconfigure::Config obstacle_config;
	/// Serwis to przesłania konfiguracji dla sterowników.
	dynamic_reconfigure::Reconfigure controllers_srv;
	/// Serwis to przesłania konfiguracji dla robotów.
	dynamic_reconfigure::Reconfigure robots_srv;
	/// Serwis to przesłania konfiguracji dla noda publikującego przeszkody.
	dynamic_reconfigure::Reconfigure obstacle_srv;
	/// Serwis do zapytania o aktualną konfiguracje w serwerze.
    dynamic_reconfigure::ReconfigureRequest srv_req;
    /// Serwis przecchowujący konfiguracje od serwera.
    dynamic_reconfigure::ReconfigureResponse srv_res;
    /// Subscriber aktualnej pozycji robota referencyjnego.
    ros::Subscriber pose_ref_sub;
    /// Subscriber aktualnej pozycji robota referencyjnego.
    ros::Subscriber pose_main_sub;
    /// Nazwa pliku trajektorii wzorcowej
    std::string nazwaPliku;

}/* end class*/;


#endif /* INCLUDE_THESIS_PKG_MAIN_CONTROL_HPP_ */
