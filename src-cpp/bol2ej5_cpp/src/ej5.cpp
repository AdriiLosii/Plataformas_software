#include<ros/ros.h>
#include<iostream>
#include<geometry_msgs/Twist.h>
#include<sensor_msgs/LaserScan.h>
#include<std_msgs/Int32.h>

using namespace std;

ros::Publisher pub;

void callback_scan(const sensor_msgs::LaserScanConstPtr & msg){
    int dist_front = msg->ranges[msg->ranges.size()/2];
    geometry_msgs::Twist velocidad;

    if (dist_front>=1){
        velocidad.linear.x = 0.3;
        pub.publish(velocidad);
    }
}

void callback_angulo(const std_msgs::Int32ConstPtr & msg){
    int angulo = msg->data;
    int angulo_procesado;

    if (angulo<360){
        angulo_procesado = angulo;
    }
    else{
        while(angulo>=360){
            angulo = angulo-360;
        }
        angulo_procesado = angulo;
    }

    ros::Rate loop_rate(1);
    int i;
    geometry_msgs::Twist velocidad;
    switch (angulo_procesado)
    {
    case 90:
        velocidad.angular.z = 1.6;
        for (i = 0;i < (90/90)*2; i++){
            pub.publish(velocidad);
            loop_rate.sleep();
        }
        break;

    case 180:
        velocidad.angular.z = 1.6;
        for (i = 0;i < (180/90)*2; i++){
            pub.publish(velocidad);
            loop_rate.sleep();
        }
        break;

    case 270:
        velocidad.angular.z = 1.6;
        for (i = 0;i < (270/90)*2; i++){
            pub.publish(velocidad);
            loop_rate.sleep();
        }
        break;

    default:
        break;
    }
    
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_ej5");
    ros::NodeHandle nh;
    ros::Subscriber sub_scan = nh.subscribe<sensor_msgs::LaserScan>("/scan", 5, callback_scan);
    ros::Subscriber sub_angulo = nh.subscribe<std_msgs::Int32>("/angulos", 5, callback_angulo);
    pub = nh.advertise<geometry_msgs::Twist>("/mobile_base/commands/velocity", 5);
    ros::spin();

    return 0;
}