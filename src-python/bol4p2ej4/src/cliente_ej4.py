#!/usr/bin/env python
import rospy
import actionlib
from bol4p2ej1.msg import ej1Action, ej1Goal
import random

def cb_done(status, result):
    print("Result: ", result.mensaje)

def cb_feedback(feedback):
    if (feedback.dist_front<0.6):
        client.cancel_goal() #Cancelacion anticipada
        #Invocamos de nuevo la accion:
        goal.tiempo = random.randint(0,19)
        client.send_goal(goal, done_cb=cb_done, feedback_cb=cb_feedback)

#Main():
rospy.init_node("nodo_cliente_accion_ej4")
client = actionlib.SimpleActionClient("mueve_recto", ej1Action)
client.wait_for_server()

goal = ej1Goal()
goal.tiempo = random.randint(0,19)
client.send_goal(goal, done_cb=cb_done, feedback_cb=cb_feedback)
rospy.spin()