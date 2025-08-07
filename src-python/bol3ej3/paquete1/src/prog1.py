#!/usr/bin/env python
from pickle import TRUE
import rospy
from paquete1.msg import objetivo
from std_msgs.msg import Bool
from servidor_servicio_examen_final.srv import ServicioExamen, ServicioExamenRequest
from geometry_msgs.msg import Twist
from servicio_control_depredador.srv import ServicioDepredadorExamen, ServicioDepredadorExamenRequest
import time
from turtlesim.msg import Pose
import random

stop = Bool()

def callback_presa(pos_presa):
    depredador_request.presa_x = pos_presa.x
    depredador_request.presa_y = pos_presa.y
    depredador_request.presa_theta = pos_presa.theta

def callback_depredador(pos_depredador):
    depredador_request.depredador_x = pos_depredador.x
    depredador_request.depredador_y = pos_depredador.y
    depredador_request.depredador_theta = pos_depredador.theta

def callback_resultado(msg):
    stop.data = msg

rospy.init_node('nodo_prog1')
pub_objetivo = rospy.Publisher('/objetivo_presa', objetivo, queue_size=10)
pub_depredador = rospy.Publisher('/depredador/cmd_vel', Twist, queue_size=10)
pub_cazado = rospy.Publisher('/cazado', Bool, queue_size=10)
rospy.Subscriber('/presa/pose', Pose, callback_presa)
rospy.Subscriber('/depredador/pose', Pose, callback_depredador)
rate = rospy.Rate(4)
time.sleep(2)
rospy.Subscriber('/resultado', Bool, callback_resultado)

rospy.wait_for_service('/servicio_configuracion_inicial')

srv_servidor = rospy.ServiceProxy('/servicio_configuracion_inicial', ServicioExamen)

servidor_request = ServicioExamenRequest()
servidor_request.presa_x = 4
servidor_request.presa_y = 4
servidor_request.presa_theta = 3.14
servidor_request.depredador_x = 9
servidor_request.depredador_y = 9
servidor_request.depredador_theta = 6

respuesta_servidor = srv_servidor(servidor_request)
if respuesta_servidor.success:

    #Publicacion del objetivo:
    obj = objetivo()
    obj.x = random.randint(0,9)
    obj.y = random.randint(0,9)
    pub_objetivo.publish(obj)

    #Creamos la conexion con el servicio de control del depredador:
    rospy.wait_for_service('/servicio_control_depredador')
    srv_depredador = rospy.ServiceProxy('/servicio_control_depredador', ServicioDepredadorExamen)

    depredador_request = ServicioDepredadorExamenRequest()
    depredador_request.depredador_x = 9
    depredador_request.depredador_y = 9
    depredador_request.depredador_theta = 6
    depredador_request.presa_x = 4
    depredador_request.presa_y = 4
    depredador_request.presa_theta = 3.14
    response_depredador = srv_depredador(depredador_request)

    veldepredador = Twist()

    #Bucle de movimiento de depredador:
    while response_depredador.distancia>1 and not stop.data and not rospy.is_shutdown():
        response_depredador = srv_depredador(depredador_request)

        veldepredador.linear.x = response_depredador.lineal_depredador
        veldepredador.angular.z = response_depredador.angular_depredador

        pub_depredador.publish(veldepredador)
        rate.sleep()

    #Mostramos el resultado:
    if stop.data == False:
        print('El depredador ha cazado a la presa.')
        pub_cazado.publish(True)
    else:
        print('La presa ha escapado.')

else:
    print('Error al spawnear las tortugas.')