#include<ros/ros.h>
#include<iostream>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_hello_world");
    ros::NodeHandle nh;
    ros::Rate loop_rate(0.5);

    while(ros::ok()){
        ROS_INFO_STREAM("Hello World");
        loop_rate.sleep();
    }

    ROS_INFO("SALIENDO");

    return 0;
}