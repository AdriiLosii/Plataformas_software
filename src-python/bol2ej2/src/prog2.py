#!/usr/bin/env python
import rospy
from std_msgs.msg import Bool
from bol2ej2.msg import msg_perso
from random import randint

def true_false():
    bool_random = [True, False]
    pub.publish(bool_random[randint(0,1)])

def mi_callback(objetivo):
    print('He recibido el objetivo: x=%i, y=%i.'%(objetivo.x, objetivo.y))
    true_false()

rospy.init_node('prog2')
pub = rospy.Publisher('resultado', Bool, queue_size=10)
rospy.Subscriber('objetivo_presa', msg_perso, mi_callback)
rate = rospy.Rate(0.5)
rospy.spin()