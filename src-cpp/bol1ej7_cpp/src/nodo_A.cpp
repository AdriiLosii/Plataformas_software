#include<ros/ros.h>
#include<iostream>
#include<std_msgs/Int32.h>

using namespace std;

void callback_acumulado(const std_msgs::Int32ConstPtr & suma){
    ROS_INFO_STREAM("He recibido la suma = "<<suma->data);
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_prog_A");
    ros::NodeHandle nh;
    ros::Publisher pub = nh.advertise<std_msgs::Int32>("/numeros", 5);
    ros::Subscriber sub = nh.subscribe<std_msgs::Int32>("/acumulado", 5, callback_acumulado);

    int contador = 1;
    int opcion;
    std_msgs::Int32 msg;
    while(ros::ok()){
        ROS_INFO_STREAM("Introduce un valor ("<<contador<<"/10): ");
        cin>>msg.data;
        pub.publish(msg);
        contador++;

        if (contador==11){
            ROS_INFO_STREAM("Calculando...");
            ROS_INFO_STREAM("Quiere realizar otra suma? (1=Si, 0=No)");
            cin>>opcion;

            if (opcion){
                contador = 1;
                ROS_INFO_STREAM("Continuando...");
                continue;
            }
            else{
                ROS_INFO_STREAM("Saliendo...");
                break;
            }
        }
    }

    return 0;
}