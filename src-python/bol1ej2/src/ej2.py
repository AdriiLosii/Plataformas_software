#!/usr/bin/env python
import rospy
from std_msgs.msg import Int32

rospy.init_node('prueba')
pub = rospy.Publisher('contador', Int32, queue_size=10)

a = Int32()
contador = 0
rate = rospy.Rate(0.5)
while not rospy.is_shutdown():
	contador = contador + 1
	a.data = contador
	pub.publish(a)
	rate.sleep()
