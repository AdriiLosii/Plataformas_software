#include<ros/ros.h>
#include<iostream>
#include<bol4ej1_cpp/ej1Action.h>
#include<actionlib/server/simple_action_server.h>

using namespace std;

actionlib::SimpleActionServer<bol4ej1_cpp::ej1Action> *servidor=NULL;

void cb_goal_accion(const bol4ej1_cpp::ej1GoalConstPtr & goal){
    bol4ej1_cpp::ej1Feedback feedback;
    bol4ej1_cpp::ej1Result result;
    ros::Rate loop_rate(1);
    int i = 0;
    bool exito = true;

    for (; i < goal->segundos; i++){
        if (servidor->isPreemptRequested()){
            exito = false;
            i = i-1;
            break;
        }

        feedback.parcial = i;
        servidor->publishFeedback(feedback);
        loop_rate.sleep();
    }

    result.total = i;
    result.mensaje = exito?"Todo bien":"Se cancelo";

    if (exito) servidor->setSucceeded(result);
    else servidor->setPreempted(result);
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_servidor_accion");
    ros::NodeHandle nh;
    servidor = new actionlib::SimpleActionServer<bol4ej1_cpp::ej1Action>(nh, "accion_simple", cb_goal_accion, false);
    servidor->start();

    ros::spin();
    return 0;
}