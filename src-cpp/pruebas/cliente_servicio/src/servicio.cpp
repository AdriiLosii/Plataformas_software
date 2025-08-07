#include<ros/ros.h>
#include<iostream>
#include<cliente_servicio/Timer.h>
#include<sensor_msgs/LaserScan.h>

using namespace std;

bool callback_servicio_simple(cliente_servicio::TimerRequest & req, cliente_servicio::TimerResponse & res){
    ros::Rate loop_rate(1);

    for (int i = 0; i < req.segundos; i++){
        ROS_INFO_STREAM("ESperando %i"<<i);
        loop_rate.sleep();
    }

    res.status = true;
    res.texto = "Todo correcto";

    return true;
}

void callback_scan(const sensor_msgs::LaserScanConstPtr & msg){
    //Codigo...
}

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_servicio");
    ros::NodeHandle nh;

    ros::ServiceServer server_srv=nh.advertiseService<cliente_servicio::TimerRequest, cliente_servicio::TimerResponse>("servicio_simple", callback_servicio_simple);
    ros::Subscriber sub_scan = nh.subscribe<sensor_msgs::LaserScan>("/scan", 5, callback_scan);

    //IMPORTANTE: para generar mas de un hilo de escucha:
    ros::MultiThreadedSpinner spinner(2);
    spinner.spin();

    //ros::spin(); <- Solo genera un hilo de escucha

    return 0;
}