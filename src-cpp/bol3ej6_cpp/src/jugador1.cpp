#include<ros/ros.h>
#include<iostream>
#include<std_msgs/Int32.h>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_jugador1");
    ros::NodeHandle nh;
    ros::Publisher pub = nh.advertise<std_msgs::Int32>("/num_j1", 5);

    std_msgs::Int32 num;
    while (ros::ok()){
        ROS_INFO_STREAM("Jugador 1: Introduzca su numero: ");
        cin>>num.data;
        pub.publish(num);
    }

    return 0;
}