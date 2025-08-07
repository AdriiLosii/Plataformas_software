#!/usr/bin/env python
import rospy
from bol2ej1.msg import msg_ex

def mi_callback(msg):
	print('He recibido:')
	print(msg)

rospy.init_node('gestor_segunda_oportunidad')
rospy.Subscriber('/consigna', msg_ex, mi_callback)
rospy.spin()
