#!/usr/bin/env python
import rospy
from std_msgs.msg import Int32

def callback(msg):
	print('He recibido el mensaje:',msg)

rospy.init_node('suscriptor_ej2')
rospy.Subscriber('contador', Int32, callback)
rospy.spin()
