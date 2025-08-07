#include<ros/ros.h>
#include<iostream>
#include<std_msgs/Int32.h>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_cliente_ej4");
    ros::NodeHandle nh;
    ros::Publisher pub = nh.advertise<std_msgs::Int32>("/ordenes", 5);

    std_msgs::Int32 orden;
    ROS_INFO_STREAM("6: se mueve hacia adelante");
    ROS_INFO_STREAM("4: se mueve hacia atras");
    ROS_INFO_STREAM("8: gira 90 grados de derecha a izquierda");
    ROS_INFO_STREAM("2: gira 90 grados de izquierda a derecha");

    while(ros::ok()){
        ROS_INFO_STREAM("Introduzca su orden:");
        cin>>orden.data;
        pub.publish(orden);
    }

    return 0;
}