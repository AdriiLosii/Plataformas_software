#include<ros/ros.h>
#include<iostream>
#include<cliente_servicio/Timer.h>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_servicio");
    ros::NodeHandle nh;
    ros::ServiceClient cliente_srv=nh.serviceClient<cliente_servicio::Timer>("servicio_simple");

    ROS_INFO_STREAM("Esperando al cliente...");
    cliente_srv.waitForExistence();
    //ros::service::waitForService("servicio_simple"); <- Otra opcion
    cliente_servicio::Timer msg;

    cout<<"INtroduce un numero de segundos: ";
    cin>>msg.request.segundos;

    if (cliente_srv.call(msg)){
        ROS_INFO_STREAM("El servicio finalizo");
        ROS_INFO_STREAM("EStado srv %s con texto %s"<<(msg.response.status?"True":"False")<<msg.response.texto.c_str());
    }
    else{
        ROS_INFO_STREAM("El servicio no ha terminado");
    }

    return 0;
}