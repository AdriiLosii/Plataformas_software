#include<ros/ros.h>
#include<iostream>
#include<nav_msgs/Odometry.h>

using namespace std;

void callback_odom(const nav_msgs::OdometryConstPtr & msg){
    ROS_INFO_STREAM("He recibido: ");
    ROS_INFO_STREAM("x = "<<msg->pose.pose.position.x);
    ROS_INFO_STREAM("y = "<<msg->pose.pose.position.y);
}

int main(int argc, char** argv){
    ros::init(argc, argv, "sus_ej1");
    ros::NodeHandle nh;
    ros::Subscriber sub = nh.subscribe<nav_msgs::Odometry>("/odom", 5, callback_odom);
    ros::spin();

    return 0;
}