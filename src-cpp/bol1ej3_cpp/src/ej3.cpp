#include<ros/ros.h>
#include<iostream>
#include<std_msgs/Int32.h>

using namespace std;

void callback_subs(const std_msgs::Int32ConstPtr & msg){
    ROS_INFO_STREAM("He recibido: "<<msg->data);
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_suscriptor_ej3");
    ros::NodeHandle nh;
    ros::Subscriber sub = nh.subscribe<std_msgs::Int32>("/contador", 5, callback_subs);
    ros::spin();

    return 0;
}