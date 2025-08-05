#include <ros/ros.h>
#include<my_own_srv_msgs/Timer.h>

using namespace std;

class ServicioClase{
    private:
        ros::NodeHandle nh;
        ros::ServiceServer server;
    bool cbServicio(my_own_srv_msgs::TimerRequest & req, my_own_srv_msgs::TimerResponse & res){
        ros::Rate loop_rate(1);
        for (int i = 0; i < req.sec; i++){
            ROS_INFO_STREAM("Esperando..."<<i);
            loop_rate.sleep();
        }
        res.status = true;

        return true;
    }

    public:
    ServicioClase(){
        ROS_INFO_STREAM("Constructor");
        server=nh.advertiseService<ServicioClase, my_own_srv_msgs::TimerRequest, my_own_srv_msgs::TimerResponse>("servicio_simple_clase", ServicioClase::cbServicio, this);
    }
}


int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_srv_clase");
    ServicioClase obj;
    ros::spin();

    return 0;
}