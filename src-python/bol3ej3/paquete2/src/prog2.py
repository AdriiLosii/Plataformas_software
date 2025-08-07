#!/usr/bin/env python
import rospy
from paquete1.msg import objetivo
from std_msgs.msg import Bool
from servicio_control_presa.srv import ServicioPresaExamen, ServicioPresaExamenRequest
from geometry_msgs.msg import Twist
import time
from std_msgs.msg import Float32
from turtlesim.msg import Pose

distancia = Float32()
obj = objetivo()
cazado = Bool()


def callback_presa(pos_presa):
    request_presa.presa_x = pos_presa.x
    request_presa.presa_y = pos_presa.y
    request_presa.presa_theta = pos_presa.theta
    request_presa.objetivo_x = obj.x
    request_presa.objetivo_y = obj.y

def callback_objetivo_presa(msg):
    request_presa.presa_x = 4
    request_presa.presa_y = 4
    request_presa.presa_theta = 3.14
    request_presa.objetivo_x = msg.x
    request_presa.objetivo_y = msg.y
    obj.x = msg.x
    obj.y = msg.y
    print('La presa se dirige a la posicion: x=%f y=%f'%(msg.x, msg.y))
    response_presa = srv_presa(request_presa)
    distancia.data = response_presa.distancia

def callback_cazado(msg):
    cazado.data = msg.data

rospy.init_node('nodo_prog2')

#Esperamos al servicio y creamos la conexion:
rospy.wait_for_service('/servicio_control_presa')
srv_presa = rospy.ServiceProxy('/servicio_control_presa', ServicioPresaExamen)

#Creamos el request para el control de la presa:
request_presa = ServicioPresaExamenRequest()

#Suscriptores y publicadores:
rospy.Subscriber('/objetivo_presa', objetivo, callback_objetivo_presa)
rospy.Subscriber('/presa/pose', Pose, callback_presa)
rospy.Subscriber('/cazado', Bool, callback_cazado)
pub_result = rospy.Publisher('/resultado', Bool, queue_size=10)
pub_presa = rospy.Publisher('/presa/cmd_vel', Twist, queue_size=10)
rate = rospy.Rate(4)
time.sleep(2)

velpresa = Twist()

#Bucle de movimiento de la presa:
while distancia.data > 0.25 and not rospy.is_shutdown():
    response_presa = srv_presa(request_presa)
    distancia.data = response_presa.distancia

    if distancia.data < 0.25:
        pub_result.publish(True)
        break

    if cazado.data:
        break

    velpresa.linear.x = response_presa.lineal_presa
    velpresa.angular.z = response_presa.angular_presa
    pub_presa.publish(velpresa)
    rate.sleep()