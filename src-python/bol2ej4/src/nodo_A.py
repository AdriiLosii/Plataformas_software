#!/usr/bin/env python
import rospy
from std_msgs.msg import Int32

def mi_callback(msg):
    print('He recibido el resultado: %i'%(msg.data))

rospy.init_node('nodo_A')
pub = rospy.Publisher('nodo_A', Int32, queue_size=10)
rospy.Subscriber('resultado', Int32, mi_callback)

numero = Int32()
while not rospy.is_shutdown():
    numero.data = int(input('Introduzca un numero: '))
    pub.publish(numero)