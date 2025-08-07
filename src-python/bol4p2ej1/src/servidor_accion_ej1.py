#!/usr/bin/env python
import rospy
import actionlib
from bol4p2ej1.msg import ej1Action, ej1Result, ej1Feedback
from geometry_msgs.msg import Twist
from sensor_msgs.msg import LaserScan

class accion_ej1(object):
    __feedback = ej1Feedback()
    __result = ej1Result()

    def __init__(self):
        self.__act_server = actionlib.SimpleActionServer("mueve_recto", ej1Action, self.cb_server_action, False)
        self.__act_server.start()
        self.pub = rospy.Publisher("/cmd_vel", Twist, queue_size=10)
        self.sub = rospy.Subscriber("/base_scan_1", LaserScan, self.cb_scan)
        self.loop_rate = rospy.Rate(1)

    def cb_scan(self, msg):
        self.__feedback.dist_front = msg.ranges[len(msg.ranges)/2]
        self.__feedback.dist_izq = msg.ranges[len(msg.ranges)*3/4]
        self.__feedback.dist_der = msg.ranges[len(msg.ranges)/4]

    def cb_server_action(self, goal):
        tiempo = goal.tiempo
        contador = 0
        vel = Twist()

        while(not rospy.is_shutdown() and self.__feedback.dist_front>0.5 and contador<tiempo):
            if (self.__act_server.is_preempt_requested()):
                print("Cancelacion anticipada.")
                exit()

            vel.linear.x = 0.5
            self.pub.publish(vel)
            contador += 1
            print("Tiempo: ",contador)
            self.__act_server.publish_feedback(self.__feedback)
            self.loop_rate.sleep()

        if (contador == tiempo):
            self.__result.mensaje = "Acierto"
        else:
            self.__act_server.publish_feedback(self.__feedback)
            self.__result.mensaje = "Fallo"
        self.__act_server.set_succeeded(self.__result)
            

#Main():
rospy.init_node("nodo_servidor_accion_ej1")
accion_ej1()
rospy.spin()