#!/usr/bin/env python
import rospy
from bol2ej3.msg import msg_perso

def mi_callback(mensaje):
    print('He recibido el mensaje:'); print(mensaje); print('')

rospy.init_node('subscriptor_bol2ej3')
rospy.Subscriber('bol2ej3', msg_perso, mi_callback)
rospy.spin()