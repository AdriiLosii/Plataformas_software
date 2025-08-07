#!/usr/bin/env python
import rospy
import actionlib
from bol4p2ej1.msg import ej1Action, ej1Goal
import random
from geometry_msgs.msg import Twist

def cb_done(state, result):
    print("RESULT: ", result.mensaje)
    if (result.mensaje == "Acierto"):
        #Volvemos a invocar la accion "mueve_recto"
        goal.tiempo = random.randint(0,19)
        client.send_goal(goal, done_cb=cb_done, feedback_cb=cb_feedback)
    else:
        #Giramos el robot:
        vel.angular.z = 1
        for i in range(random.randint(0,9)):
            pub.publish(vel)
            loop_rate.sleep()
        vel.angular.z = 0

        #Volvemos a invocar la accion "mueve_recto"
        goal.tiempo = random.randint(0,19)
        client.send_goal(goal, done_cb=cb_done, feedback_cb=cb_feedback)

def cb_feedback(feedback):
    if (feedback.dist_front<0.8 and feedback.dist_der<0.8 and feedback.dist_izq<0.8):
        client.cancel_all_goals()

#Main():
rospy.init_node("nodo_cliente_accion_ej1")
client = actionlib.SimpleActionClient("mueve_recto", ej1Action)
client.wait_for_server()
pub = rospy.Publisher("/cmd_vel", Twist, queue_size=10)
loop_rate = rospy.Rate(1)

vel = Twist()
goal = ej1Goal()
goal.tiempo = random.randint(0,19)
client.send_goal(goal, done_cb=cb_done, feedback_cb=cb_feedback)
rospy.spin()