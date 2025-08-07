#include<ros/ros.h>
#include<iostream>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nombre_nodo_prueba");
    ros::NodeHandle nh;
    ros::Rate loop_rate(2);

    int cont=0;
    while(ros::ok()){
        ROS_INFO_STREAM("Hola mundo"<<cont);
        cont++;
        loop_rate.sleep();
    }

    ROS_INFO("SALIENDO");
    cout<<"Saliendo"<<endl;

    return 0;
}