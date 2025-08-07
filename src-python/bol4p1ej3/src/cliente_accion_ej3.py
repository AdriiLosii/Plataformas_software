#!/usr/bin/env python
import rospy
import actionlib
from servidor_servicio_examen_final.srv import ServicioExamen, ServicioExamenRequest
from turtlesim.msg import Pose
from geometry_msgs.msg import Twist
from bol4p1ej3.msg import coordenadasAction, coordenadasGoal
from servicio_control_depredador.srv import ServicioDepredadorExamen, ServicioDepredadorExamenRequest

request_dep = ServicioDepredadorExamenRequest()
distancia_obj = 10

def cb_pos_presa(presa):
    request_dep.presa_x = presa.x
    request_dep.presa_y = presa.y
    request_dep.presa_theta = presa.theta

def cb_pos_dep(dep):
    request_dep.depredador_x = dep.x
    request_dep.depredador_y = dep.y
    request_dep.depredador_theta = dep.theta

def cb_done(state, result):
    print("El depredador ha cazado a la presa?",result.resultado)
    print("Distancia de la presa al objetivo:",result.distancia_objetivo)
    print("Distancia del depredador a la presa:",distancia_presa)

def cb_feedback(feedback):
    global distancia_obj
    distancia_obj = feedback.distancia_objetivo

rospy.init_node("nodo_cliente_accion")
rospy.wait_for_service("/servicio_configuracion_inicial")
server_config = rospy.ServiceProxy("/servicio_configuracion_inicial", ServicioExamen)

request_config = ServicioExamenRequest()
request_config.presa_x = 9
request_config.presa_y = 10
request_config.presa_theta = 3.14
request_config.depredador_x = 1
request_config.depredador_y = 1
request_config.depredador_theta = 6.0
response_config = server_config(request_config)

if (response_config):
    sub_pos_presa = rospy.Subscriber("/presa/pose", Pose, cb_pos_presa)
    sub_pos_depredador = rospy.Subscriber("/depredador/pose", Pose, cb_pos_dep)
    srv_dep = rospy.ServiceProxy("/servicio_control_depredador", ServicioDepredadorExamen)
    pub_depredador = rospy.Publisher("/depredador/cmd_vel", Twist, queue_size=10)
    rate = rospy.Rate(6)

    client_act = actionlib.SimpleActionClient("/accion_ej3", coordenadasAction)
    client_act.wait_for_server()
    goal = coordenadasGoal()
    goal.dest_x = 1
    goal.dest_y = 2
    client_act.send_goal(goal, done_cb=cb_done, feedback_cb=cb_feedback)

    request_dep.presa_x = 9
    request_dep.presa_y = 10
    request_dep.presa_theta = 3.14
    request_dep.depredador_x = 1
    request_dep.depredador_y = 1
    request_dep.depredador_theta = 6.0
    response_depredador = srv_dep(request_dep)

    #Codigo para mover depredador
    veldepredador = Twist()
    distancia_presa = response_depredador.distancia
    while distancia_presa>2.0 and distancia_obj>3.0 and not rospy.is_shutdown():
        response_depredador = srv_dep(request_dep)

        distancia_presa = response_depredador.distancia
        veldepredador.linear.x = response_depredador.lineal_depredador
        veldepredador.angular.z = response_depredador.angular_depredador

        pub_depredador.publish(veldepredador)
        rate.sleep()

    client_act.cancel_goal()

    rospy.spin()

else:
    print("Error, algo no ha salido bien.")