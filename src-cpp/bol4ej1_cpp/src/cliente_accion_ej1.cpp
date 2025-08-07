#include<ros/ros.h>
#include<iostream>
#include<bol4ej1_cpp/ej1Action.h>
#include<actionlib/client/simple_action_client.h>

using namespace std;

actionlib::SimpleActionClient<bol4ej1_cpp::ej1Action> *cliente;
int seg_cancel;

void done_cb(const actionlib::SimpleClientGoalState &state, const bol4ej1_cpp::ej1ResultConstPtr &result){
    ROS_INFO_STREAM("El estado de la accion es: "<<state.toString());
    ROS_INFO("La cuenta total es %i", result->total);
    ROS_INFO_STREAM("Mensaje "<<result->mensaje);
}

void active_cb(){
    ROS_INFO_STREAM("La accion empezo");
}

void feedback_cb(const bol4ej1_cpp::ej1FeedbackConstPtr &feedback){
    ROS_INFO("Feedback: %i",feedback->parcial);

    if (feedback->parcial>=seg_cancel){
        ROS_INFO_STREAM("Cancelando...");
        cliente->cancelAllGoals();
    }
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_cliente_accion");
    cliente = new actionlib::SimpleActionClient<bol4ej1_cpp::ej1Action> ("accion_simple", true);
    ROS_INFO_STREAM("Esperando al servidor de accion...");
    cliente->waitForServer();
    bol4ej1_cpp::ej1Goal goal;
    ros::Rate loop_rate(1);

    cout<<"Dame un numero de segundos a trabajar: ";
    cin>>goal.segundos;
    cout<<"Dame un numero de segundos para cancelar: ";
    cin>>seg_cancel;

    cliente->sendGoal(goal, done_cb, active_cb, feedback_cb);

    actionlib::SimpleClientGoalState status = cliente->getState();

    while(status == actionlib::SimpleClientGoalState::PENDING or status == actionlib::SimpleClientGoalState::ACTIVE){
        ROS_INFO_STREAM("Haciendo cosas...");
        loop_rate.sleep();
        status = cliente->getState();
    }


    //Otra opcion:
    /*
    bool resultado = cliente->waitForResult(ros::Duration(30));

    if (resultado){
        ROS_INFO_STREAM("Todo bien");
        ROS_INFO_STREAM("Estado: "<<cliente.getState().toString().c_str());
    }
    else{
        ROS_INFO_STREAM("Algo fallo");
    }
    */

    return 0;
}