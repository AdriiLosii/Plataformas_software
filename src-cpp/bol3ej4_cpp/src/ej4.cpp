#include<ros/ros.h>
#include<iostream>
#include<bol3ej4_cpp/cuadrado.h>
#include<sensor_msgs/LaserScan.h>
#include<geometry_msgs/Twist.h>

using namespace std;

float dist_front;
ros::Publisher pub;

void callback_scan(const sensor_msgs::LaserScanConstPtr & msg){
    dist_front = msg->ranges[msg->ranges.size()/2];
}

bool callback_server_cuadrado(bol3ej4_cpp::cuadradoRequest & req, bol3ej4_cpp::cuadradoResponse & res){
    int area = req.area;
    int num_cuadrados = req.num_cuadrados;
    geometry_msgs::Twist velocidad;
    ros::Rate loop_rate(1);

    for (int i = 0; i < num_cuadrados; i++) //Cuadrados
    {
        for (int j = 0; j < 4; j++) //Lados
        {
            velocidad.linear.x = 0.3;
            for (int k = 0; k < area; k++) //Lado
            {
                if (dist_front>=1){
                    pub.publish(velocidad);
                    loop_rate.sleep(); //loop_rate de 1 Hz
                }
                else{
                    res.status = false;
                    return false;
                }
            }

            velocidad.linear.x = 0;
            velocidad.angular.z = 1.6;
            for (int u = 0; u < 2; u++) //Giro
            {
                pub.publish(velocidad);
                loop_rate.sleep(); //loop_rate de 1 Hz
            }
            velocidad.angular.z = 0;
        }
    }

    res.status = true;

    return true;
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_ej4");
    ros::NodeHandle nh;
    ros::ServiceServer server = nh.advertiseService<bol3ej4_cpp::cuadradoRequest, bol3ej4_cpp::cuadradoResponse>("/server_cuadrado", callback_server_cuadrado);
    pub = nh.advertise<geometry_msgs::Twist>("/mobile_base/commands/velocity", 5);
    ros::Subscriber sub = nh.subscribe<sensor_msgs::LaserScan>("/scan", 5, callback_scan);
    ros::MultiThreadedSpinner spinner(2);
    spinner.spin();

    return 0;
}