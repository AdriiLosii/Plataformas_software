#include<ros/ros.h>
#include<iostream>
#include<actionlib/client/simple_action_client.h>
#include<actionlib_tutorials/FibonacciAction.h>

using namespace std;

actionlib::SimpleActionClient<actionlib_tutorials::FibonacciAction> *client;
actionlib_tutorials::FibonacciGoal goal;


void done_cb(const actionlib::SimpleClientGoalState &state, const actionlib_tutorials::FibonacciResultConstPtr &result){
    if (state == actionlib::SimpleClientGoalState::SUCCEEDED){
        ROS_INFO_STREAM("Goal:");
        ROS_INFO_STREAM("El estado es: "<<state.toString());
        vector<int>::const_iterator iter;
        ROS_INFO_STREAM("La secuencia es: ");
        for (int iter = 0; iter < result->sequence.size(); iter++)
        {
            ROS_INFO_STREAM(result->sequence[iter]);
        }
    }
}

void active_cb(){
    ROS_INFO_STREAM("La accion empezo.");
}

void feedback_cb(const actionlib_tutorials::FibonacciFeedbackConstPtr &feedback){
    ROS_INFO_STREAM("Feedback: ");
    vector<int>::const_iterator iter;
    ROS_INFO_STREAM("La secuencia es: ");
    for (int iter = 0; iter < feedback->sequence.size(); iter++)
    {
        ROS_INFO_STREAM(feedback->sequence[iter]);
        if (feedback->sequence[iter] > goal.order){
            //Cancelacion anticipada.
            ROS_INFO_STREAM("Cancelando...");
            client->cancelAllGoals();
        }
    }
}


int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_fibonacci_client");
    ros::NodeHandle nh;
    client = new actionlib::SimpleActionClient<actionlib_tutorials::FibonacciAction>("fibonacci", true);
    ROS_INFO_STREAM("Esperando al servidor de accion...");
    client->waitForServer();

    cout<<"Introduzca el numero de elementos: ";
    cin>>goal.order;

    client->sendGoal(goal, done_cb, active_cb, feedback_cb);

    bool resultado = client->waitForResult(ros::Duration(30));

    if (resultado){
        ROS_INFO_STREAM("El servidor de accion finalizo correctamente.");
        ROS_INFO_STREAM("Estado: "<<client->getState().toString().c_str());
    }
    else{
        ROS_INFO_STREAM("El servidor de accion finalizo con problemas.");
    }

    return 0;
}