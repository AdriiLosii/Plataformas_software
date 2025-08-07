#include<ros/ros.h>
#include<iostream>
#include<bol1ej4_cpp/calificacion.h>

using namespace std;

void callback_calificaciones(const bol1ej4_cpp::calificacionConstPtr & calific){
    ROS_INFO_STREAM("Asignatura: "<<calific->nombre);
    ROS_INFO_STREAM("Convocatoria: "<<calific->convocatoria);
    ROS_INFO_STREAM("Nota: "<<calific->nota<<endl);
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_suscriptor_ej6");
    ros::NodeHandle nh;
    ros::Subscriber sub = nh.subscribe<bol1ej4_cpp::calificacion>("/calificaciones", 5, callback_calificaciones);
    ros::spin();

    return 0;
}