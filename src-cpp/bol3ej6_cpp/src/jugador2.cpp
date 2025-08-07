#include<ros/ros.h>
#include<iostream>
#include<bol3ej6_cpp/ParesNones.h>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_jugador2");
    ros::NodeHandle nh;
    ros::ServiceClient client = nh.serviceClient<bol3ej6_cpp::ParesNones>("/num_j2");
    client.waitForExistence();

    bol3ej6_cpp::ParesNones num_apuesta;
    ROS_INFO_STREAM("Jugador 2: Introduzca su numero: ");
    cin>>num_apuesta.request.numero_apostado;
    ROS_INFO_STREAM("Jugador 2: Introduzca su apuesta (1=Impar, 0=Par): ");
    cin>>num_apuesta.request.apuesta;

    if (client.call(num_apuesta)){
        ROS_INFO_STREAM("El servicio finalizo sin problemas");
        int num_j1 = num_apuesta.response.numero_contrincante;
        int num_j2 = num_apuesta.response.numero_apostado;
        int resultado = num_apuesta.response.resultado;

        string apuesta_string = (num_apuesta.request.apuesta == 0) ? "Par" : "Impar";
        string suma_string = ((num_j1+num_j2)%2 == 0) ? "Par" : "Impar";
        string resultado_string = (resultado == 1) ? "Jugador 2 ha ganado." : "Jugador 2 ha perdido.";
        ROS_INFO_STREAM("Apuesta: "<<apuesta_string);
        ROS_INFO_STREAM("Numero jugador 1: "<<num_j1);
        ROS_INFO_STREAM("Numero jugador 2: "<<num_j2);
        ROS_INFO_STREAM("Suma: "<<num_j1+num_j2<<" -> "<<suma_string);
        ROS_INFO_STREAM("Resultado: "<<resultado_string);

        return 0;
    }
    else{
        ROS_INFO_STREAM("El servicio finalizo con problemas.");
        return 1;
    }
}