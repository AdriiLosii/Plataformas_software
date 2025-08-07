#include<ros/ros.h>
#include<iostream>
#include<geometry_msgs/Twist.h>
#include<sensor_msgs/LaserScan.h>
#include<std_msgs/Int32.h>

using namespace std;

float dist_front;
ros::Publisher pub;

void callback_scan(const sensor_msgs::LaserScanConstPtr & msg){
    dist_front = msg->ranges[msg->ranges.size()/2];
}

void callback_ordenes(const std_msgs::Int32ConstPtr & msg){
    int orden = msg->data;
    ros::Rate loop_rate = 1;
    geometry_msgs::Twist velocidad;
    int i = 0;

    switch (orden){
        case 6:
            if (dist_front<1){
                loop_rate.sleep();
                break;
            }
            else{
                velocidad.linear.x = 1;
                pub.publish(velocidad);
                loop_rate.sleep();
                break;
            }

        case 4:
            velocidad.linear.x = -1;
            pub.publish(velocidad);
            loop_rate.sleep();
            break;

        case 8:
            velocidad.angular.z = 1.6;
            for (i = 0;i < 2; i++){
                pub.publish(velocidad);
                loop_rate.sleep();
            }
            break;

        case 2:
            velocidad.angular.z = -1.6;
            for (i = 0;i < 2; i++){
                pub.publish(velocidad);
                loop_rate.sleep();
            }
            break;

        default:
            break;
        }
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_ej4");
    ros::NodeHandle nh;
    ros::Subscriber sub = nh.subscribe<sensor_msgs::LaserScan>("/scan", 5, callback_scan);
    pub = nh.advertise<geometry_msgs::Twist>("/mobile_base/commands/velocity", 5);
    ros::Subscriber sub_ordenes = nh.subscribe<std_msgs::Int32>("/ordenes", 5, callback_ordenes);
    ros::spin();

    return 0;
}