#!/usr/bin/env python
import rospy
from bol41ej1.msg import msg_ex

def callback_suscriptor(mensaje):
    print('He recibido el mensaje:')
    print(mensaje)

rospy.init_node('suscriptor_bol4p1')
rospy.Subscriber('/consigna', msg_ex, callback_suscriptor)
rospy.spin()