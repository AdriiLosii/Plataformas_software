#include<ros/ros.h>
#include<iostream>
#include<actionlib/server/simple_action_server.h>
#include<bol4ej4_cpp/ej4Action.h>
#include<stdlib.h>
#include<std_msgs/Int32.h>

using namespace std;

actionlib::SimpleActionServer<bol4ej4_cpp::ej4Action> *server;

void goal_cb(const bol4ej4_cpp::ej4GoalConstPtr &goal){
    bol4ej4_cpp::ej4Result result;
    bol4ej4_cpp::ej4Feedback feedback;
    int num_random;
    bool exito = true;
    ros::Rate loop_rate(1);
    srand(goal->seed);

    for (int i = 0; i < goal->iterations; i++){
        num_random = rand()%10;
        feedback.partial_number = num_random;
        if (server->isPreemptRequested()){
            exito = false;
            break;
        }
        server->publishFeedback(feedback);
        loop_rate.sleep();
    }

    result.last_number = num_random;

    if (exito) server->setSucceeded(result);
    else server->setPreempted(result);
}

void random_cb(const std_msgs::Int32ConstPtr &msg){
    ROS_INFO_STREAM("He recibido el numero: "<<msg->data);
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_server_ej4");
    ros::NodeHandle nh;
    server = new actionlib::SimpleActionServer<bol4ej4_cpp::ej4Action>(nh, "serv_acc_ej4", goal_cb, false);
    server->start();
    ros::Subscriber sub = nh.subscribe<std_msgs::Int32>("topic_random_server",5,random_cb);
    ros::spin();
    return 0;
}