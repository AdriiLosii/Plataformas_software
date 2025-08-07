#include<ros/ros.h>
#include<iostream>
#include<sensor_msgs/LaserScan.h>
#include<algorithm>

using namespace std;

float pi = 3.14159;

void callback_scan(const sensor_msgs::LaserScanConstPtr & msg){
    float medio = msg->ranges[msg->ranges.size()/2];
    ROS_INFO_STREAM("Distancia frontal del robot: "<<medio);

    std::vector<float>::const_iterator iterador_min = min_element(msg->ranges.begin(), msg->ranges.end());
    
    float minimo = *iterador_min;

    int desplazamiento = iterador_min - msg->ranges.begin();

    float angulo_dist_min = (msg->angle_min + (desplazamiento*msg->angle_increment))*180/pi;

    ROS_INFO_STREAM("En el angulo "<<angulo_dist_min<<" el objeto esta a "<<minimo<<" metros.");
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_scan");
    ros::NodeHandle nh;
    ros::Subscriber sub = nh.subscribe<sensor_msgs::LaserScan>("/scan", 5, callback_scan);
    ros::spin();

    return 0;
}