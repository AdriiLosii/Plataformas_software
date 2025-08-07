#include<ros/ros.h>
#include<iostream>
#include<std_msgs/Int32.h>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "publicador_simple");
    ros::NodeHandle nh;
    ros::Publisher pub=nh.advertise<std_msgs::Int32>("contador", 5);
    ros::Rate loop_rate(2);


    std_msgs::Int32 sms;
    int cont=0;
    while(ros::ok()){
        sms.data = cont;
        pub.publish(sms); //Ros solo publica mensajes de ros (no puede publicar un int32 normal)
        cont++;
        loop_rate.sleep();
    }

    return 0;
}