#include<ros/ros.h>
#include<iostream>
#include<actionlib/client/simple_action_client.h>
#include<bol4ej3_cpp/ej3Action.h>

using namespace std;

actionlib::SimpleActionClient<bol4ej3_cpp::ej3Action> *client;

void cb_done(const actionlib::SimpleClientGoalState &state, const bol4ej3_cpp::ej3ResultConstPtr &result){
    ROS_INFO_STREAM("Segundos efectivos que se movio el robot:"<<result->tiempo_efectivo);
}

void cb_active(){
    ROS_INFO_STREAM("La accion empezo.");
}

void cb_feedback(const bol4ej3_cpp::ej3FeedbackConstPtr &feedback){
    ROS_INFO_STREAM("Feedback: "<<feedback->dist_prox);
    if (feedback->dist_prox < 1){
        ROS_INFO_STREAM("Cancelando...");
        client->cancelAllGoals();
    }
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_cliente_ej3");
    ros::NodeHandle nh;
    client = new actionlib::SimpleActionClient<bol4ej3_cpp::ej3Action>("server_accion_ej3", true);
    client->waitForServer();

    //Solicitud de datos:
    bol4ej3_cpp::ej3Goal goal;
    cout<<"Introduzca el numero de segundos: ";
    cin>>goal.tiempo;

    cout<<"Introduzca la velocidad: ";
    cin>>goal.velocidad;

    client->sendGoal(goal, cb_done, cb_active, cb_feedback);

    bool resultado = client->waitForResult(ros::Duration(30));

    if (resultado){
        ROS_INFO_STREAM("El servidor de accion termino correctamente.");
        ROS_INFO_STREAM("Estado: "<<client->getState().toString().c_str());
    }
    else{
        ROS_INFO_STREAM("El servidor de accion termino con errores.");
    }

    return 0;
}