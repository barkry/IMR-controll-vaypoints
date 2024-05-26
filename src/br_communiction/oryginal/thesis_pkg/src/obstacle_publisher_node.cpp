#include <ros/ros.h>
#include <costmap_converter/ObstacleArrayMsg.h>
#include <visualization_msgs/Marker.h>
#include <geometry_msgs/Point.h>
#include <tf/tf.h>
#include <cmath>
#include <fstream>
#include <dynamic_reconfigure/server.h>
#include <teb_local_planner/obstacleReconfigureConfig.h>

std::string obstacles_filename = "/home/user/catkin_ws/src/thesis_pkg/przeszkody/obstacles3.txt";  // Nazwa pliku z przeszkodami
bool start=false;

struct Obstacle {
    double x;
    double y;
    double radius;
    double speed_x;
    double speed_y;
    double max_range_x;
    double min_range_x;
    double max_range_y;
    double min_range_y;

    Obstacle(std::vector<Obstacle> & o, double x, double y, double radius, double speed_x, double speed_y,
    		double max_range_x, double min_range_x, double max_range_y, double min_range_y)
    : x(x),
	  y(y),
	  radius(radius),
	  speed_x(speed_x),
	  speed_y(speed_y),
	  max_range_x(max_range_x),
	  min_range_x(min_range_x),
	  max_range_y(max_range_y),
	  min_range_y(min_range_y)
    {
    	o.push_back(*this);
    }
};

std::vector<Obstacle> obstacles;



void readObstaclesFromFile(std::vector<Obstacle>& obstacles, const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        ROS_ERROR_STREAM("Unable to open file: " << filename);
        return;
    }

    double x, y, radius, speed_x, speed_y, max_range_x, min_range_x, max_range_y, min_range_y;

    while (file >> x >> y >> radius >> speed_x >> speed_y >> max_range_x >> min_range_x >> max_range_y >> min_range_y) {
        Obstacle obstacle(obstacles, x, y, radius, speed_x, speed_y, max_range_x, min_range_x, max_range_y, min_range_y);
    }

    file.close();
}


void updateObstaclePosition(Obstacle& obstacle, double dt) {
	if(start){
    // Aktualizacja pozycji przeszkody na podstawie prędkości (kierunek i zakres prędkości)
    obstacle.x += obstacle.speed_x * dt;
    obstacle.y += obstacle.speed_y * dt;

    // Sprawdzenie czy przeszkoda osiągnęła maksymalny zakres poruszania się w kierunku x
    if (obstacle.x >= obstacle.max_range_x) {
        obstacle.x = obstacle.max_range_x;
        obstacle.speed_x *= -1.0; // Zmiana kierunku prędkości w kierunku x
    } else if (obstacle.x <= obstacle.min_range_x) {
        obstacle.x = obstacle.min_range_x;
        obstacle.speed_x *= -1.0; // Zmiana kierunku prędkości w kierunku x
    }

    // Sprawdzenie czy przeszkoda osiągnęła maksymalny zakres poruszania się w kierunku y
    if (obstacle.y >= obstacle.max_range_y) {
        obstacle.y = obstacle.max_range_y;
        obstacle.speed_y *= -1.0; // Zmiana kierunku prędkości w kierunku y
    } else if (obstacle.y <= obstacle.min_range_y) {
        obstacle.y = obstacle.min_range_y;
        obstacle.speed_y *= -1.0; // Zmiana kierunku prędkości w kierunku y
    }}
}

void addObstacle(costmap_converter::ObstacleArrayMsg& obstacle_array_msg, double x, double y, double radius, double speed_x, double speed_y, double max_range_x, double min_range_x, double max_range_y, double min_range_y) {
    // Utworzenie pojedynczej przeszkody w postaci koła (dla uproszczenia zakładamy dwuwymiarową przestrzeń)
    costmap_converter::ObstacleMsg obstacle_msg;

    // Ustawienie pozycji przeszkody (dla uproszczenia zakładamy dwuwymiarową przestrzeń)
    obstacle_msg.polygon.points.resize(1);
    obstacle_msg.polygon.points[0].x = x;  // Współrzędna x
    obstacle_msg.polygon.points[0].y = y;  // Współrzędna y

    //Ustawianie predkosci
    double yaw = atan2(speed_y, speed_x);
    tf::Quaternion q = tf::createQuaternionFromRPY(0, 0, yaw);
    obstacle_msg.orientation.x = q.x();
    obstacle_msg.orientation.y = q.y();
    obstacle_msg.orientation.z = q.z();
    obstacle_msg.orientation.w = q.w();

    obstacle_msg.velocities.twist.linear.x = speed_x;
    obstacle_msg.velocities.twist.linear.y = speed_y;
    obstacle_msg.velocities.twist.linear.z = 0;
    obstacle_msg.velocities.twist.angular.x = 0;
    obstacle_msg.velocities.twist.angular.y = 0;
    obstacle_msg.velocities.twist.angular.z = 0;
    // Ustawienie promienia przeszkody
    obstacle_msg.radius = radius;

    // Ustawienie czasu, dla którego przeszkoda jest ważna (opcjonalne)
    obstacle_msg.header.stamp = ros::Time::now();

    // Dodanie przeszkody do tablicy przeszkód
    obstacle_array_msg.obstacles.push_back(obstacle_msg);
}

void visualizeObstacles(const costmap_converter::ObstacleArrayMsg& obstacle_array_msg, ros::Publisher& marker_publisher) {
    // Wizualizacja przeszkód jako punkty w Rviz
    for (size_t i = 0; i < obstacle_array_msg.obstacles.size(); ++i) {
        visualization_msgs::Marker marker;
        marker.header.frame_id = "odom"; // Ustawienie odpowiedniej ramki referencyjnej
        marker.header.stamp = ros::Time::now();
        marker.ns = "obstacle_marker";
        marker.id = i;
        marker.type = visualization_msgs::Marker::SPHERE;
        marker.action = visualization_msgs::Marker::ADD;
        marker.pose.position.x = obstacle_array_msg.obstacles[i].polygon.points[0].x;
        marker.pose.position.y = obstacle_array_msg.obstacles[i].polygon.points[0].y;
        marker.pose.position.z = 0.0; // Zakładamy płaszczyznę 2D, więc ustawiamy z na 0

        // Set the orientation to identity quaternion (no rotation)
        marker.pose.orientation.x = 0.0;
        marker.pose.orientation.y = 0.0;
        marker.pose.orientation.z = 0.0;
        marker.pose.orientation.w = 1.0;

        marker.scale.x = obstacle_array_msg.obstacles[i].radius * 2; // Skala x to 2 * promień
        marker.scale.y = obstacle_array_msg.obstacles[i].radius * 2; // Skala y to 2 * promień
        marker.scale.z = 0.1; // Wysokość punktu (0.1 dla wizualizacji w 2D)
        marker.color.a = 1.0; // Nieprzezroczystość
        marker.color.r = 1.0; // Kolor czerwony
        marker.color.g = 0.0; // Kolor zielony
        marker.color.b = 0.0; // Kolor niebieski

        marker_publisher.publish(marker);
    }
}

void dynamicReconfigureCallback(teb_local_planner::obstacleReconfigureConfig &config, uint32_t level) {
	  if (config.Reset_pozycji) {
		  obstacles.clear();
	      readObstaclesFromFile(obstacles, obstacles_filename);
	      config.Reset_pozycji=false;
	  }
	  if(config.Start==true)start=true;
	  else start=false;
}

int main(int argc, char** argv) {
    // Inicjalizacja węzła ROS
    ros::init(argc, argv, "obstacle_publisher_node");

    // Utworzenie uchwytu do węzła
    ros::NodeHandle nh;

    // Utworzenie obiektu klasy ros::Publisher do publikacji przeszkód
    ros::Publisher obstacle_publisher = nh.advertise<costmap_converter::ObstacleArrayMsg>("obstacles", 10);

    // Utworzenie obiektu klasy ros::Publisher do wizualizacji przeszkód w Rviz
    ros::Publisher marker_publisher = nh.advertise<visualization_msgs::Marker>("obstacle_marker", 10);

    // Częstotliwość publikacji (10 Hz w tym przykładzie)
    ros::Rate rate(10);

    dynamic_reconfigure::Server<teb_local_planner::obstacleReconfigureConfig> dr_srv;
    dynamic_reconfigure::Server<teb_local_planner::obstacleReconfigureConfig>::CallbackType dr_callback;
    dr_callback = boost::bind(&dynamicReconfigureCallback, _1, _2);
    dr_srv.setCallback(dr_callback);


    // Odczytaj przeszkody z pliku

    readObstaclesFromFile(obstacles, obstacles_filename);
    // Dodawanie przeszkód po kolei
/*    Obstacle obstacle1(obstacles,-2.5, 0.5, 0.3, 0.4, 0.2, -1, -3.5, 1, 0);
    Obstacle obstacle2(obstacles,0.5, -1.5, 0.4, 0, 0, 11.0, -21.0, 11.0, -11.0);*/
   /* Obstacle obstacle2 = {2.5, 1.0, 0.3, 0, 2, 4.0, 1.0, 4.0, -1.0};
    Obstacle obstacle3 = {-3.0, -1.0, 0.4, 0, 30, -2.0, -4.0, 4.0, -1.0};
    Obstacle obstacle4 = {-5.0, 0, 0.5, 2, 0, -4.0, -5.3, 4.0, -1.0};*/

    while (ros::ok()) {
        // Utworzenie wiadomości typu costmap_converter::ObstacleArrayMsg
        costmap_converter::ObstacleArrayMsg obstacle_array_msg;

        for (size_t i = 0; i < obstacles.size(); ++i) {
            // Aktualizacja pozycji przeszkody na podstawie prędkości i czasu od ostatniego wywołania
            updateObstaclePosition(obstacles[i], rate.expectedCycleTime().toSec());
            // Dodawanie przeszkód na podstawie aktualnej pozycji
            addObstacle(obstacle_array_msg, obstacles[i].x, obstacles[i].y, obstacles[i].radius, obstacles[i].speed_x, obstacles[i].speed_y, obstacles[i].max_range_x, obstacles[i].min_range_x, obstacles[i].max_range_y, obstacles[i].min_range_y);
        }

        // Publikowanie przeszkód na temacie "obstacles"
        obstacle_publisher.publish(obstacle_array_msg);

        // Wizualizacja przeszkód
        visualizeObstacles(obstacle_array_msg, marker_publisher);

        // Wykonanie opóźnienia, aby osiągnąć określoną częstotliwość publikacji
        rate.sleep();

        ros::spinOnce();
    }

    return 0;
}
