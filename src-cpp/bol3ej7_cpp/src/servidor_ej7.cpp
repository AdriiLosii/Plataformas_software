#include<ros/ros.h>
#include<iostream>
#include<bol3ej7_cpp/coordenadas.h>
#include<nav_msgs/Odometry.h>
#include<geometry_msgs/Twist.h>

using namespace std;

class Servidor{
    private:
    ros::NodeHandle nh;
    ros::ServiceServer server;
    ros::Subscriber sub_odom;
    ros::Publisher pub;
    float pos_x, pos_y;

    void callback_odom(const nav_msgs::OdometryConstPtr & msg){
        pos_x = msg->pose.pose.position.x + 2;
        pos_y = msg->pose.pose.position.y + 2;
    }

    bool cb_servicio(bol3ej7_cpp::coordenadasRequest & req, bol3ej7_cpp::coordenadasResponse & res){
        geometry_msgs::Twist velocidad;
        ros::Rate loop_rate(1);
        if (req.x>=0.5 and req.x<=3.0 and req.y>=0.5 and req.y<=5.0){ //Validamos las coordenadas
            int veces_mueve_x = abs((pos_x-req.x)/0.05);
            int veces_mueve_y = abs((pos_y-req.y)/0.05);

            //Mostramos las coordenadas iniciales:
            ROS_INFO_STREAM("Coordenadas iniciales: ("<<pos_x<<","<<pos_y<<")");

            //Direccion eje x:
            if (req.x>pos_x){velocidad.linear.x = 0.1;}else{velocidad.linear.x = -0.1;}
            
            //Movemos el robot en el eje x:
            for (int i = 0; i < veces_mueve_x; i++)
            {
                pub.publish(velocidad);
                loop_rate.sleep();
            }

            //Rotamos 90 grados en sentido antihorario el robot
            velocidad.linear.x = 0;
            velocidad.angular.z = 1.6;
            for (int j = 0; j < 2; j++)
            {
                pub.publish(velocidad);
                loop_rate.sleep();
            }
            velocidad.angular.z = 0;

            //Direccion eje y:
            if (req.y>pos_y){velocidad.linear.x = 0.1;}else{velocidad.linear.x = -0.1;}

            for (int k = 0; k < veces_mueve_y; k++)
            {
                pub.publish(velocidad);
                loop_rate.sleep();
            }

            //Recolocamos el robot
            velocidad.linear.x = 0;
            velocidad.angular.z = -1.6;
            for (int j = 0; j < 2; j++)
            {
                pub.publish(velocidad);
                loop_rate.sleep();
            }
            velocidad.angular.z = 0;

            //Mostramos las coordenadas finales:
            ROS_INFO_STREAM("Coordenadas finales: ("<<pos_x<<","<<pos_y<<")");

            res.success = true;
            return true;
        }
        else{
            ROS_INFO_STREAM("Coordenadas no validas.");
            res.success = false;
            return false;
        }
    }

    public:
    Servidor(){
        server = nh.advertiseService<Servidor, bol3ej7_cpp::coordenadasRequest, bol3ej7_cpp::coordenadasResponse>("/coordenadas", &Servidor::cb_servicio, this);
        sub_odom = nh.subscribe<nav_msgs::Odometry>("/odom", 5, &Servidor::callback_odom, this);
        pub = nh.advertise<geometry_msgs::Twist>("/mobile_base/commands/velocity", 5);
    }
};

int main(int argc, char** argv){
    ros::init(argc, argv, "nodo_ej7");
    Servidor coord;
    ros::MultiThreadedSpinner spinner(2);
    spinner.spin();

    return 0;
}