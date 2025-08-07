#include<ros/ros.h>
#include<iostream>
#include<std_msgs/Int32.h>

using namespace std;

//Variables globales
std_msgs::Int32 suma;
int contador = 0;
ros::Publisher pub;

void callback_numeros(const std_msgs::Int32ConstPtr & msg){
    suma.data = suma.data+msg->data;
    contador++;

    if (contador==10){
        ROS_INFO_STREAM("NODO B Suma = "<<suma.data);
        pub.publish(suma);
        contador = 0;
        suma.data = 0;
    }
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_prog_B");
    ros::NodeHandle nh;
    ros::Subscriber sub = nh.subscribe<std_msgs::Int32>("/numeros", 5, callback_numeros);
    pub = nh.advertise<std_msgs::Int32>("/acumulado", 5);
    ros::spin();

    return 0;
}