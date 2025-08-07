#!/usr/bin/env python
import rospy
from geometry_msgs.msg import Twist
import random

def random_val():
	return random.randint(0, 100)

rospy.init_node('mensaje_twist')
pub = rospy.Publisher('cmd_vel', Twist, queue_size=10)
msg = Twist()
rate = rospy.Rate(0.5)
while not rospy.is_shutdown():
	msg.linear.x = random_val()
	msg.linear.y = random_val()
	msg.linear.z = random_val()
	msg.angular.x = random_val()
	msg.angular.y = random_val()
	msg.angular.z = random_val()
	pub.publish(msg)
	rate.sleep()
