#include<ros/ros.h>
#include<iostream>
#include<bol1ej4_cpp/calificacion.h>

using namespace std;

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_publicador_ej5");
    ros::NodeHandle nh;
    ros::Publisher pub = nh.advertise<bol1ej4_cpp::calificacion>("/calificaciones", 5);

    int continuar;
    bol1ej4_cpp::calificacion calific;
    while (ros::ok()){
        //Solicitamos los datos al usuario:
        ROS_INFO_STREAM("Introduce el nombre de la asignatura: ");
        cin>>calific.nombre;
        ROS_INFO_STREAM("Introduce la convocatoria: ");
        cin>>calific.convocatoria;
        ROS_INFO_STREAM("Introduce la nota: ");
        cin>>calific.nota;

        //Publicamos el mensaje personalizado:
        pub.publish(calific);

        //Preguntamos al usuario si quiere publicar otro mensaje:
        ROS_INFO_STREAM("Quiere publicar otra cualificacion? (1=Si, 0=No)");
        cin>>continuar;

        if (continuar){
            ROS_INFO_STREAM("Continuando...");
            continue;
        }
        else{
            ROS_INFO_STREAM("Saliendo...");
            break;
        }
    }

    return 0;
}