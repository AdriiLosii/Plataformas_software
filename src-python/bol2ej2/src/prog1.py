#!/usr/bin/env python
import rospy
from std_msgs.msg import Bool
from bol2ej2.msg import msg_perso
from random import randint

objetivo = msg_perso() #Definimos el mensaje personalizado (global para todo el programa).

def pub_coordenadas():
    rate.sleep() #Retardo de 2 seg.
    objetivo.x = randint(0,100)
    objetivo.y = randint(0,100)
    print('Mensaje publicado: x=%i, y=%i.'%(objetivo.x, objetivo.y))
    pub.publish(objetivo)

def mi_callback(respuesta):
    if respuesta.data == True:
        print('He recibido: %s, el programa finaliza.'%(respuesta.data))
        quit()
    else:
        print('He recibido: %s, el programa continua.'%(respuesta.data))
        pub_coordenadas()

rospy.init_node('prog1')
pub = rospy.Publisher('objetivo_presa', msg_perso, queue_size=10)
rospy.Subscriber('resultado', Bool, mi_callback)
rate = rospy.Rate(0.5)
pub_coordenadas()
rospy.spin()