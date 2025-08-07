#include<ros/ros.h>
#include<iostream>
#include<bol3ej1_cpp/fibo.h>
#include<sstream>

using namespace std;

bool callback_server(bol3ej1_cpp::fiboRequest & req, bol3ej1_cpp::fiboResponse & res){
    int tope = req.tope;
    double num_fibo;
    int term1 = 0;
    int term2 = 1;
    int siguienteTerm = 0;
    stringstream ss;

    //Fibonacci
    for (int i = 0; i < tope; i++)
    {
        if (i == 0){
            ss<<term1<<" ";
            continue;
        }
        if (i == 1){
            ss<<term2<<" ";
            continue;
        }
        siguienteTerm = term1+term2;
        term1 = term2;
        term2 = siguienteTerm;

        ss<<siguienteTerm<<" ";
    }
    res.lista = ss.str();

    return true;
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_ej2");
    ros::NodeHandle nh;
    ros::ServiceServer server = nh.advertiseService<bol3ej1_cpp::fiboRequest, bol3ej1_cpp::fiboResponse>("/fibonacci", callback_server);
    ros::spin();

    return 0;
}