#include<ros/ros.h>
#include<iostream>
#include<std_msgs/Int32.h>
#include<bol3ej6_cpp/ParesNones.h>

using namespace std;

int num1 = 0;

void callback_j1(const std_msgs::Int32ConstPtr & msg){
    num1 = msg->data;
}

bool callback_j2(bol3ej6_cpp::ParesNonesRequest & req, bol3ej6_cpp::ParesNonesResponse & res){
    int num2 = req.numero_apostado;
    int apuesta = req.apuesta;

    if (apuesta == 1 or apuesta == 0){
        if ((num1+num2)%2 == 0 and apuesta == 0){
            res.resultado = 1;
        }
        else if ((num1+num2)%2 == 1 and apuesta == 1){
            res.resultado = 1;
        }
        else{
            res.resultado = 0;
        }

        res.numero_contrincante = num1;
        res.numero_apostado = num2;

        return true;
    }
    else{
        ROS_INFO_STREAM("Apuesta no valida.");
        return false;
    }
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_juez");
    ros::NodeHandle nh;
    ros::Subscriber sub = nh.subscribe<std_msgs::Int32>("/num_j1", 5, callback_j1);
    ros::ServiceServer server = nh.advertiseService<bol3ej6_cpp::ParesNonesRequest, bol3ej6_cpp::ParesNonesResponse>("/num_j2", callback_j2);
    ros::MultiThreadedSpinner spinner(2);
    spinner.spin();

    return 0;
}