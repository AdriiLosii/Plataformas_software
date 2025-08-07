#!/usr/bin/env python
import rospy
from bol2ej3.msg import msg_perso #edad, nombre, coeficiente

rospy.init_node('publicador_bol2ej3')
pub = rospy.Publisher('bol2ej3', msg_perso, queue_size=10)
rate = rospy.Rate(2) #0.5 seg

mensaje = msg_perso()

while not rospy.is_shutdown():
    mensaje.edad = 20
    mensaje.nombre = 'Adrian'
    mensaje.coeficiente = 23
    pub.publish(mensaje)
    rate.sleep()