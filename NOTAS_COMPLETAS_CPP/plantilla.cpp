#include<ros/ros.h>
#include<g1_my_own_actions_msgs/SimpleAction.h>
#include<actionlib/server/simple_action_server.h>

using namespace std;

class AccionSimple{
    private:
    ros::NodeHandle nh;
    actionlib::SimpleActionServer<g1_my_own_actions_msgs::SimpleAction> server;
    g1_my_own_actions_msgs::SimpleResult resultado;
    g1_my_own_actions_msgs::SimpleFeedback feedback;
    string name;

    void cbAccionSimple(const g1_my_own_actions_msgs::SimpleGoalConstPtr & goal_msg){
        int cont = 0;
        ros::Rate loop_rate(1);
        bool status=true;

        for (; cont<goal_msg->segundos;cont++)
        {
            if (server.isPreemptRequested()){
                ROS_INFO("Cancelando...");
                status=false;
                break;
            }
            feedback.parcial=cont;
            server.publishFeedback(feedback);
            loop_rate.sleep();
        }
        
        resultado.total=cont;
        resultado.mensaje=status?"Todo ok":"Cancelando";

        if (status) server.setSucceeded(resultado);
        else server.setPreempted(resultado);    
    }

    public:
    AccionSimple(string nombre): server(nh, nombre, boost::bind(&AccionSimple::cbAccionSimple, this, _1), false), name(nombre){
        server.start();
    }
};

int main(int argc, char** argv){
    ros::init(argc, argv, "acciones_clase_nodo");
    ROS_INFO("Levantando el servidor");
    AccionSimple obj;
    ros::spin();

    return 0;
}