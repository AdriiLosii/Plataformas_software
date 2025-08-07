#include<ros/ros.h>
#include<iostream>
#include<nav_msgs/Odometry.h>
#include<bol3ej5_cpp/coordenadas.h>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_cliente");
    ros::NodeHandle nh;
    ros::ServiceClient client = nh.serviceClient<bol3ej5_cpp::coordenadas>("/coordenadas");
    client.waitForExistence();

    bol3ej5_cpp::coordenadas coord;
    ROS_INFO_STREAM("Introduzca las coordenadas: ");
    ROS_INFO_STREAM("X: ");
    cin>>coord.request.x;
    ROS_INFO_STREAM("Y: ");
    cin>>coord.request.y;

    if (client.call(coord)){
        ROS_INFO_STREAM("El servicio finalizo correctamente.");
        return 0;
    }
    else{
        ROS_INFO_STREAM("El servicio finalizo con problemas.");
        return 1;
    }
}