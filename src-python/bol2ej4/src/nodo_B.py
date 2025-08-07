#!/usr/bin/env python
import rospy
from std_msgs.msg import Int32

#Definimos las variables globales para todo el programa.
contador = Int32()
suma = Int32()

def reset():
    contador = Int32()
    suma = Int32()

def sumatorio(numero):
    contador.data += 1
    suma.data += numero

def mi_callback(msg):
    print('He recibido el numero: %i'%(msg.data))
    sumatorio(msg.data)
    if (contador.data == 10):
        pub.publish(suma.data)
        reset()

rospy.init_node('nodo_B')
rospy.Subscriber('nodo_A', Int32, mi_callback)
pub = rospy.Publisher('resultado', Int32, queue_size=10)
rospy.spin()