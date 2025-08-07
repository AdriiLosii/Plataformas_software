#include<ros/ros.h>
#include<iostream>
#include<actionlib/server/simple_action_server.h>
#include<bol4ej3_cpp/ej3Action.h>
#include<geometry_msgs/Twist.h>
#include<sensor_msgs/LaserScan.h>

using namespace std;

actionlib::SimpleActionServer<bol4ej3_cpp::ej3Action> *server=NULL;
ros::Publisher pub;
float medio;

void cb_scan(const sensor_msgs::LaserScanConstPtr &msg){
    medio = msg->ranges[msg->ranges.size()/2];
}

void cb_goal(const bol4ej3_cpp::ej3GoalConstPtr &goal){
    bol4ej3_cpp::ej3Feedback feedback;
    bol4ej3_cpp::ej3Result result;
    geometry_msgs::Twist vel;
    ros::Rate loop_rate(1);

    bool exito = true;
    vel.linear.x = goal->velocidad;
    for (int t = 0; t <= goal->tiempo; t++)
    {
        if (server->isPreemptRequested()){
            exito = false;
            break;
        }

        pub.publish(vel);
        feedback.dist_prox = medio;
        server->publishFeedback(feedback);
        result.tiempo_efectivo = t;
        loop_rate.sleep();
    }

    if (exito) server->setSucceeded(result);
    else server->setPreempted(result);
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_servidor_ej3");
    ros::NodeHandle nh;
    server = new actionlib::SimpleActionServer<bol4ej3_cpp::ej3Action>(nh, "server_accion_ej3", cb_goal, false);
    server->start();
    pub = nh.advertise<geometry_msgs::Twist>("/mobile_base/commands/velocity", 5);
    ros::Subscriber sub = nh.subscribe<sensor_msgs::LaserScan>("/scan", 5, cb_scan);
    ros::MultiThreadedSpinner spinner(2);
    spinner.spin();

    return 0;
}