#include<ros/ros.h>
#include<iostream>
#include<std_msgs/Int32.h>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_publicador_contador");
    ros::NodeHandle nh;
    ros::Publisher pub = nh.advertise<std_msgs::Int32>("/contador", 5);
    ros::Rate loop_rate(0.5);

    int contador = 0;
    std_msgs::Int32 msg;
    while (ros::ok()){
        msg.data = contador;
        pub.publish(msg);

        if (contador == 100){
            ROS_INFO_STREAM("El contador ha llegado a 100.");
            loop_rate.sleep();
            break;
        }

        contador++;
        loop_rate.sleep();
    }

    return 0;
}