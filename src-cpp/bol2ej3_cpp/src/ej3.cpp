#include<ros/ros.h>
#include<iostream>
#include<geometry_msgs/Twist.h>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_ej3");
    ros::NodeHandle nh;
    ros::Publisher pub = nh.advertise<geometry_msgs::Twist>("/mobile_base/commands/velocity", 5);

    geometry_msgs::Twist velocidad;
    while (ros::ok()){
        ROS_INFO_STREAM("Introduce la velocidad: ");
        cin>>velocidad.linear.x;

        pub.publish(velocidad);
    }

    return 0;
}