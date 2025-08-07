#!/usr/bin/env python
import rospy
import actionlib
from bol4p1ej1.msg import msg_ex
from bol4p1ej2.msg import Accion_ej2Action, Accion_ej2Goal ,Accion_ej2Feedback

#Valores de los estados del servicio de acciones:
PENDING = 0
ACTIVE = 1
DONE = 2
WARN = 3
ERROR = 4

def callback_done(state, result):
    print('He recibido el resultado:',result.contador_result)
    print('Ejecutado con exito:',result.exito)

def callback_feedback(feedback):
    print('He recibido el feedback:',feedback.contador)
    pub.publish(feedback)

def callback_consigna(msg):
    comando = msg.comando

    if comando == 'iniciar':
        estado = client.get_state()
        if estado == 1:
            client.cancel_all_goals()
        else:
            objetivo.ciclos_umbral = msg.tiempo
            client.send_goal(objetivo, done_cb=callback_done, feedback_cb=callback_feedback)
    elif comando == 'interrumpir':
        client.cancel_goal()
    elif comando == 'continuar':
        estado = client.get_state()
        if estado == 0 or estado == 2:
            objetivo.ciclos_umbral = msg.tiempo
            client.send_goal(objetivo, done_cb=callback_done, feedback_cb=callback_feedback)
    else:
        print("Comando no valido.")

#Main:
rospy.init_node('nodo_cliente_accion_ej2')
client = actionlib.SimpleActionClient('/servidor_accion_segunda_oportunidad', Accion_ej2Action)
client.wait_for_server()
objetivo = Accion_ej2Goal()
rospy.Subscriber('/consigna', msg_ex, callback_consigna)
pub = rospy.Publisher('/realimentacion_accion', Accion_ej2Feedback, queue_size=10)
rospy.spin()