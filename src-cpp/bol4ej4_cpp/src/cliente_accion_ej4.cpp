#include<ros/ros.h>
#include<iostream>
#include<actionlib/client/simple_action_client.h>
#include<bol4ej4_cpp/ej4Action.h>
#include<std_msgs/Int32.h>

using namespace std;

actionlib::SimpleActionClient<bol4ej4_cpp::ej4Action> *client;
int suma = 0;
int suma_maxima = 0;
ros::Publisher pub;

void done_cb(const actionlib::SimpleClientGoalState &state, const bol4ej4_cpp::ej4ResultConstPtr &result){
    std_msgs::Int32 num_random;
    num_random.data = result->last_number;
    pub.publish(num_random);
    ROS_INFO_STREAM("El valor de la suma es: "<<suma);
}

void active_cb(){
    ROS_INFO_STREAM("El servidor de accion ha empezado.");
}

void feedback_cb(const bol4ej4_cpp::ej4FeedbackConstPtr &feedback){
    ros::Rate loop_rate(1);
    suma = suma + feedback->partial_number;

    if (suma > suma_maxima){
        client->cancelAllGoals();
        loop_rate.sleep();
    }
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_cliente_ej4");
    ros::NodeHandle nh;
    client = new actionlib::SimpleActionClient<bol4ej4_cpp::ej4Action>("serv_acc_ej4", true);
    client->waitForServer();
    pub = nh.advertise<std_msgs::Int32>("topic_random_server",5,false);

    bol4ej4_cpp::ej4Goal goal;
    cout<<"Introduzca la semilla: ";
    cin>>goal.seed;

    cout<<"Introduzca el numero de iteraciones: ";
    cin>>goal.iterations;

    cout<<"Introduzca el valor de suma maxima: ";
    cin>>suma_maxima;

    client->sendGoal(goal, done_cb, active_cb, feedback_cb);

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