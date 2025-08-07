#!/usr/bin/env python
import rospy
from bol2ej1.msg import msg_ampliado
from random import randint

def comando_random():
	lista_comandos = ['iniciar', 'continuar', 'interrumpir']
	return lista_comandos[randint(0,2)]

def true_false():
	lista_bool = [True, False]
	return lista_bool[randint(0,1)]

rospy.init_node('publicador_segunda_oportunidad')
pub = rospy.Publisher('/consigna', msg_ampliado, queue_size=10)

mensaje = msg_ampliado()
rate = rospy.Rate(1) #1Hz
while not rospy.is_shutdown():
	mensaje.comando = comando_random() #comando
	mensaje.tiempo = randint(30,100) #tiempo
	#posi
	mensaje.posi.position.x = randint(0,50)
	mensaje.posi.position.y = randint(0,50)
	mensaje.posi.position.z = randint(0,50)
	mensaje.posi.orientation.x = randint(0,50)
	mensaje.posi.orientation.y = randint(0,50)
	mensaje.posi.orientation.z = randint(0,50)
	mensaje.posi.orientation.w = randint(0,50)
	mensaje.cadena = 'Segunda cadena'
	mensaje.resultado = true_false()
	pub.publish(mensaje)
	rate.sleep()
