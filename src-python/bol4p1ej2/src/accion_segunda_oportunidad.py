#!/usr/bin/env python
import rospy
import actionlib
from bol4p1ej2.msg import Accion_ej2Action, Accion_ej2Result, Accion_ej2Feedback

class servidor_accion(object):
    __realimentacion = Accion_ej2Feedback()
    __resultado = Accion_ej2Result()

    def __init__(self):
        self.__act_serv = actionlib.SimpleActionServer('/servidor_accion_segunda_oportunidad', Accion_ej2Action, self.goal_callback, False)
        self.__act_serv.start()

    def goal_callback(self, goal):
        objetivo = goal.ciclos_umbral
        print('El objetivo es: %i'%objetivo)

        rate = rospy.Rate(6)
        exito = True
        contador = 0

        while contador < objetivo:
            if self.__act_serv.is_preempt_requested():
                print('Se ha producido una cancelacion anticipada.')
                exito = False
                break

            contador += 1
            print('Contador = %i'%contador)
            self.__realimentacion.contador=(int)(contador)
            self.__act_serv.publish_feedback(self.__realimentacion)
            rate.sleep()

        #Analizamos el estado del servicio de accion:
        if exito:
            self.__resultado.contador_result = self.__realimentacion.contador
            self.__resultado.exito = exito
            self.__act_serv.set_succeeded(self.__resultado)

        else:
            self.__resultado.contador_result = self.__realimentacion.contador
            self.__resultado.exito = False
            self.__act_serv.set_aborted()


rospy.init_node('Nodo_servidor_accion_ej2')
servidor_accion()
rospy.spin()