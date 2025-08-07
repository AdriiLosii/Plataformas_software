#!/usr/bin/env python
import rospy
import random
import time
from servicio_control_presa.srv import ServicioPresaExamen, ServicioPresaExamenRequest
from servicio_control_depredador.srv import ServicioDepredadorExamen, ServicioDepredadorExamenRequest
from servidor_servicio_examen_final.srv import ServicioExamen, ServicioExamenRequest
from geometry_msgs.msg import Pose, Twist
from turtlesim.msg import Pose
from bol3ej2.srv import Servicio_Ej2, Servicio_Ej2Response

def callback_presa(presa):
    presa_request.presa_x = presa.x
    presa_request.presa_y = presa.y
    presa_request.presa_theta = presa.theta
    presa_request.objetivo_x = random.randint(0, 9)
    presa_request.objetivo_y = random.randint(0, 9)
    depredador_request.presa_x = presa.x
    depredador_request.presa_y = presa.y
    depredador_request.presa_theta = presa.theta

def callback_depredador(depredador):
    depredador_request.depredador_x = depredador.x
    depredador_request.depredador_y = depredador.y
    depredador_request.depredador_theta = depredador.theta

def callback_servicio(request):
    respuesta = Servicio_Ej2Response()
    respuesta.valida = False

    if 0 < request.umbral < 10:
        respuesta.valida = True

    if respuesta.valida == True:

        #Rellenamos los campos de los servicios:
        #Servicio:
        servicio_request.presa_x = 5.0
        servicio_request.presa_y = 10.0
        servicio_request.presa_theta = 3.1416
        servicio_request.depredador_x = 5.0
        servicio_request.depredador_y = 5.0
        servicio_request.depredador_theta = 6.0
        result_servicio = srv_servicio(servicio_request)
        print(result_servicio)

        if (result_servicio.success == True):

            #Presa:
            presa_request.presa_x = 5.0
            presa_request.presa_y = 10.0
            presa_request.presa_theta = 3.1416
            presa_request.objetivo_x = random.randint(0, 9)
            presa_request.objetivo_y = random.randint(0, 9)
            result_presa = srv_presa(presa_request)

            #Depredador:
            depredador_request.presa_x = 5.0
            depredador_request.presa_y = 10.0
            depredador_request.presa_theta = 3.1416
            depredador_request.depredador_x = 5.0
            depredador_request.depredador_y = 5.0
            depredador_request.depredador_theta = 6.0
            response_depredador = srv_depredador(depredador_request)

            #Definimos los publicadores y subscriptores
            pub_presa = rospy.Publisher('/presa/cmd_vel', Twist, queue_size=10)
            pub_depredador = rospy.Publisher('/depredador/cmd_vel', Twist, queue_size=10)
            rospy.Subscriber('/presa/pose', Pose, callback_presa)
            rospy.Subscriber('/depredador/pose', Pose, callback_depredador)
            time.sleep(2)
            rate = rospy.Rate(4)

            #Codigo para mover depredador/presa
            velpresa = Twist()
            veldepredador = Twist()

            distancia = response_depredador.distancia

            while distancia>request.umbral and not rospy.is_shutdown():
                response_presa = srv_presa(presa_request)
                response_depredador = srv_depredador(depredador_request)

                distancia = response_depredador.distancia

                velpresa.linear.x = response_presa.lineal_presa
                velpresa.angular.z = response_presa.angular_presa

                veldepredador.linear.x = response_depredador.lineal_depredador
                veldepredador.angular.z = response_depredador.angular_depredador

                pub_presa.publish(velpresa)
                pub_depredador.publish(veldepredador)
                rate.sleep()
        else:
            print('Error en el spawn de tortugas.')
    else:
        print('Error, valor de umbral no valido.')
    
    return respuesta.valida

#Main:
#Inicializamos el nodo:
rospy.init_node('bol3ej2')

#Esperamos a que los servicios esten disponibles:
rospy.wait_for_service('/servicio_control_presa')
rospy.wait_for_service('/servicio_control_depredador')
rospy.wait_for_service('/servicio_configuracion_inicial')

#Definimos las conexiones con los servicios:
srv_presa = rospy.ServiceProxy('/servicio_control_presa', ServicioPresaExamen)
srv_depredador = rospy.ServiceProxy('/servicio_control_depredador', ServicioDepredadorExamen)
srv_servicio = rospy.ServiceProxy('/servicio_configuracion_inicial', ServicioExamen)

#Definimos los request de los servicios:
servicio_request = ServicioExamenRequest()
presa_request = ServicioPresaExamenRequest()
depredador_request = ServicioDepredadorExamenRequest()

#Definimos el servicio:
umbral = rospy.Service('/servicio_ej2', Servicio_Ej2, callback_servicio)

rospy.spin()