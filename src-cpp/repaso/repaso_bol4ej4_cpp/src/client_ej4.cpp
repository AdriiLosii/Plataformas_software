#include<ros/ros.h>
#include<iostream>
#include<actionlib/client/simple_action_client.h>
#include<repaso_bol4ej4_cpp/msg_persoAction.h>
#include<std_msgs/Int32.h>

using namespace std;

actionlib::SimpleActionClient<repaso_bol4ej4_cpp::msg_persoAction> *client;
int suma_maxima;
int valor_suma = 0;
ros::Publisher pub;

void cb_done(const actionlib::SimpleClientGoalState &state, const repaso_bol4ej4_cpp::msg_persoResultConstPtr &result){
    ROS_INFO_STREAM("Estado de la accion: "<<state.toString());
    ROS_INFO_STREAM("Ultimo numero: "<<result->last_number);
}

void cb_active(){
    ROS_INFO_STREAM("La accion ha comenzado.");
}

void cb_feedback(const repaso_bol4ej4_cpp::msg_persoFeedbackConstPtr &feedback){
    std_msgs::Int32 num_random;
    num_random.data = feedback->partial_number;

    if(valor_suma<suma_maxima){
        valor_suma = valor_suma + feedback->partial_number;
    }
    else{
        client->cancelAllGoals();
    }

    pub.publish(num_random);
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_cliente_ej4");
    ros::NodeHandle nh;
    pub = nh.advertise<std_msgs::Int32>("topic_random_server", 5);
    client = new actionlib::SimpleActionClient<repaso_bol4ej4_cpp::msg_persoAction>("server_aleatorio", true);
    ROS_INFO_STREAM("Esperando al servidor...");
    client->waitForServer();
    repaso_bol4ej4_cpp::msg_persoGoal goal;

    cout<<"Introduzca una semilla para los numeros aleatorios: ";
    cin>>goal.seed;
    cout<<"Introduzca el numero de iteraciones: ";
    cin>>goal.iterations;
    cout<<"Introduzca la suma maxima: ";
    cin>>suma_maxima;

    client->sendGoal(goal, cb_done, cb_active, cb_feedback);

    bool resultado = client->waitForResult(ros::Duration(30));

    if (resultado){
        ROS_INFO_STREAM("Todo correcto.");
        ROS_INFO_STREAM("Estado: "<<client->getState().toString().c_str());
    }
    else{
        ROS_INFO_STREAM("Algo ha fallado.");
    }

    return 0;
}