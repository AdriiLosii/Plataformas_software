#!/usr/bin/env python
import rospy
from geometry_msgs.msg import Twist

def callback(msg):
	print('He recibido las coordenadas:')
	print(msg)

rospy.init_node('suscriptor_ej3')
rospy.Subscriber('cmd_vel', Twist, callback)
rospy.spin()
