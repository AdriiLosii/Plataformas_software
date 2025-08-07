#include<ros/ros.h>
#include<iostream>
#include<actionlib/server/simple_action_server.h>
#include<repaso_bol4ej4_cpp/msg_persoAction.h>
#include<stdlib.h>
#include<std_msgs/Int32.h>

using namespace std;

actionlib::SimpleActionServer<repaso_bol4ej4_cpp::msg_persoAction> *server=NULL;

void cb_goal(const repaso_bol4ej4_cpp::msg_persoGoalConstPtr &goal){
    repaso_bol4ej4_cpp::msg_persoFeedback feedback;
    repaso_bol4ej4_cpp::msg_persoResult result;
    ros::Rate loop_rate(1);
    srand(goal->seed);
    bool exito = true;
    int num_random = 0;

    for (int i = 0; i < goal->iterations; i++){
        if(server->isPreemptRequested()){
            exito = false;
            break;
        }

        num_random = rand()%10;
        feedback.partial_number = num_random;
        result.last_number = num_random;

        server->publishFeedback(feedback);

        loop_rate.sleep();
    }

    if (exito) server->setSucceeded(result);
    else server->setPreempted(result);
}

void cb_sub(const std_msgs::Int32ConstPtr & msg){
    ROS_INFO_STREAM("Numero random: "<<msg->data);
}


int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_server_ej4");
    ros::NodeHandle nh;
    ros::Subscriber sub = nh.subscribe<std_msgs::Int32>("topic_random_server", 5, cb_sub);
    server = new actionlib::SimpleActionServer<repaso_bol4ej4_cpp::msg_persoAction>(nh, "server_aleatorio", cb_goal, false);
    server->start();

    ros::spin();
    return 0;
}