#include<ros/ros.h>
#include<iostream>
#include<bol3ej7_cpp/coordenadas.h>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_ej7");
    ros::NodeHandle nh;
    ros::ServiceClient client = nh.serviceClient<bol3ej7_cpp::coordenadas>("/coordenadas");
    client.waitForExistence();

    bol3ej7_cpp::coordenadas coord;
        ROS_INFO_STREAM("Introduzca la coordenada X: ");
        cin>>coord.request.x;
        ROS_INFO_STREAM("Introduzca la coordenada Y: ");
        cin>>coord.request.y;

        if (client.call(coord)){
            ROS_INFO_STREAM("El servicio termino sin problemas.");
            return 0;
        }
        else{
            ROS_INFO_STREAM("El servicio termino con problemas.");
            return 1;
        }
}