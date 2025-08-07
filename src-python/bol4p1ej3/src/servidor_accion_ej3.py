#!/usr/bin/env python
import rospy
import actionlib
from geometry_msgs.msg import Twist
from turtlesim.msg import Pose
from bol4p1ej3.msg import coordenadasAction, coordenadasResult, coordenadasFeedback
from servicio_control_presa.srv import ServicioPresaExamen, ServicioPresaExamenRequest


class servidor_accion(object):
    __feedback = coordenadasFeedback()
    __result = coordenadasResult()

    def __init__(self):
        self.__act_serv = actionlib.SimpleActionServer("/accion_ej3", coordenadasAction, self.goal_callback, False)
        self.__act_serv.start()
        rospy.wait_for_service("/servicio_control_presa")
        self.srv_presa = rospy.ServiceProxy("/servicio_control_presa", ServicioPresaExamen)
        self.sub_pos_presa = rospy.Subscriber("/presa/pose", Pose, self.cb_pose_presa)
        self.pub_presa = rospy.Publisher("/presa/cmd_vel", Twist, queue_size=10)
        self.rate = rospy.Rate(6)
        self.request_presa = ServicioPresaExamenRequest()

    def cb_pose_presa(self, presa):
        self.request_presa.presa_x = presa.x
        self.request_presa.presa_y = presa.y
        self.request_presa.presa_theta = presa.theta

    def goal_callback(self, goal):
        self.request_presa.presa_x = 9
        self.request_presa.presa_y = 10
        self.request_presa.presa_theta = 3.14
        self.request_presa.objetivo_x = goal.dest_x
        self.request_presa.objetivo_y = goal.dest_y
        response_presa = self.srv_presa(self.request_presa)

        #Codigo para mover presa
        velpresa = Twist()

        cazado = False
        distancia_obj = response_presa.distancia
        while distancia_obj>3.0 and not rospy.is_shutdown():
            if self.__act_serv.is_preempt_requested():
                cazado = True
                break

            response_presa = self.srv_presa(self.request_presa)

            distancia_obj = response_presa.distancia
            velpresa.linear.x = response_presa.lineal_presa
            velpresa.angular.z = response_presa.angular_presa

            self.pub_presa.publish(velpresa)

            self.__feedback.distancia_objetivo = distancia_obj
            self.__act_serv.publish_feedback(self.__feedback)
            self.rate.sleep()

        if cazado:
            print('El depredador ha cazado a la presa.')
            self.__result.distancia_objetivo = self.__feedback.distancia_objetivo
            self.__result.resultado = True
            self.__act_serv.set_preempted(self.__result)

        else:
            print('La presa ha llegado al objetivo.')
            self.__result.distancia_objetivo = self.__feedback.distancia_objetivo
            self.__result.resultado = False
            self.__act_serv.set_succeeded(self.__result)


rospy.init_node("nodo_servidor_accion")
servidor_accion()
rospy.spin()