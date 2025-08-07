#!/usr/bin/env python
import rospy
from turtlesim.srv import Spawn, SpawnRequest, Kill, KillRequest
from turtlesim.msg import Pose
from geometry_msgs.msg import Twist
import time
import math

presa = Pose()
depredador = Pose()

def spawn(x,y,theta,name):
    spawn_request.x = x
    spawn_request.y = y
    spawn_request.theta = theta
    spawn_request.name = name
    srv_spawn(spawn_request)

def kill(name):
    kill_request.name = name
    srv_kill(kill_request)

def callback_presa(msg):
    presa.x = msg.x
    presa.y = msg.y
    presa.theta = msg.theta

def callback_depredador(msg):
    depredador.x = msg.x
    depredador.y = msg.y
    depredador.theta = msg.theta

#Main:
#Inicializamos el nodo.
rospy.init_node('bol3ej1')

#Esperamos a que los servicios esten iniciados
rospy.wait_for_service('/spawn')
rospy.wait_for_service('/kill')

#Definimos las variables conexion a los servicios
srv_spawn = rospy.ServiceProxy('/spawn', Spawn)
srv_kill = rospy.ServiceProxy('/kill', Kill)

#Rellenamos las peticiones:
spawn_request = SpawnRequest()
spawn(5.0, 10.0, 3.1416, 'presa') #Presa
spawn(5.0, 5.0, 6.0, 'depredador') #Depredador

#Eliminamos a la tortuga inicial:
kill_request = KillRequest()
kill('turtle1')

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

xb = presa.x-depredador.x
yb = presa.y-depredador.y
distancia = math.sqrt(math.pow(xb,2)+math.pow(yb,2))

umbral = 2
while distancia>umbral and not rospy.is_shutdown():
    vel_linear_x = 1.5 * math.sqrt(math.pow((presa.x - depredador.x), 2) + math.pow((presa.y - depredador.y), 2))
    vel_angular_z = 4 * (math.atan2(presa.y - depredador.y, presa.x - depredador.x) - depredador.theta)

    xb = presa.x-depredador.x
    yb = presa.y-depredador.y
    distancia = math.sqrt(math.pow(xb,2)+math.pow(yb,2))

    velpresa.linear.x = 0.3
    velpresa.angular.z = 0.08

    veldepredador.linear.x = vel_linear_x*0.119
    veldepredador.angular.z = vel_angular_z

    pub_presa.publish(velpresa)
    pub_depredador.publish(veldepredador)
    rate.sleep()