#!/usr/bin/env python
import rospy
from bol41ej1.msg import msg_ex
import random

rospy.init_node('publicador_bol4p1')
pub = rospy.Publisher('/consigna', msg_ex, queue_size=10)
rate = rospy.Rate(1)

mensaje = msg_ex()
lista_comandos = ['iniciar', 'continuar', 'interrumpir']

while not rospy.is_shutdown():
    mensaje.comando = lista_comandos[random.randint(0,2)]
    mensaje.tiempo = random.randint(30,100)
    mensaje.posi.position.x = random.randint(0,10)
    mensaje.posi.position.y = random.randint(0,10)
    mensaje.posi.position.z = random.randint(0,10)
    mensaje.posi.orientation.x = random.randint(0,10)
    mensaje.posi.orientation.y = random.randint(0,10)
    mensaje.posi.orientation.z = random.randint(0,10)
    mensaje.posi.orientation.w = random.randint(0,10)

    pub.publish(mensaje)

rospy.spin()