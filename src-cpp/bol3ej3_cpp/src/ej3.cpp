#include<ros/ros.h>
#include<iostream>
#include<bol3ej1_cpp/fibo.h>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_ej3");
    ros::NodeHandle nh;
    ros::ServiceClient client = nh.serviceClient<bol3ej1_cpp::fibo>("fibonacci");

    ROS_INFO_STREAM("Esperando al servicio...");
    client.waitForExistence();

    ROS_INFO_STREAM("Creando request...");
    bol3ej1_cpp::fibo fibo_req;
    ROS_INFO_STREAM("Introduzca el tope: ");
    cin>>fibo_req.request.tope;

    if (client.call(fibo_req)){
        string respuesta = fibo_req.response.lista;
        ROS_INFO_STREAM("El servicio finalizo correctamente");
        ROS_INFO_STREAM("Secuencia de fibonacci: "<<respuesta);
        return 0;
    }
    else{
        ROS_INFO_STREAM("El servicio finalizo con problemas.");
        return 1;
    }
}