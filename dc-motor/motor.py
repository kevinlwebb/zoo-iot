import socket
import thread

import signal
import sys

import RPi.GPIO as GPIO
import time
from datetime import datetime

def signal_handler(sig, frame):
	print('You pressed Ctrl+C!')
	GPIO.cleanup()
	sys.exit(0)

signal.signal(signal.SIGINT, signal_handler)


class Motor(object):
		def __init__(self):
				self.x = 1
				self.y = 2

		def __enter__(self):
				GPIO.setmode(GPIO.BOARD)

				GPIO.setup(11, GPIO.OUT)
				GPIO.setup(13, GPIO.OUT)
				GPIO.setup(15, GPIO.OUT)
				
				self.p = GPIO.PWM(13,50)

				self.p.start(0)

				return self

		def __exit__(self, type, value, tracebackself):
				self.p.stop()
				GPIO.cleanup()
		
		def run(self, t = 10):
				# ChangeDutyCycle range: 0 to 100
				print("duty cycle left")
				GPIO.output(11, GPIO.HIGH)
				GPIO.output(15, GPIO.LOW)
				self.p.ChangeDutyCycle(25)
				
				time.sleep(t/2)
				
				print("duty cycle right")
				GPIO.output(11, GPIO.LOW)
				GPIO.output(15, GPIO.HIGH)
				self.p.ChangeDutyCycle(25)
				
				time.sleep(t/2)
				
				print("duty cycle off")
				self.p.ChangeDutyCycle(0)


class ScheduleManager(object):
		def __init__(self,ip_address = '', port = 12345):
				self.ip_address = ip_address
				self.port = port
				self.dates = []
				
		def __enter__(self):
				print("Enter")

				# Create a socket object
				self.s = socket.socket()
				# Bind to the port
				self.s.bind(('', 12345))
				# Now wait for client connection.
				self.s.listen(5)

				return self

		def __exit__(self, type, value, tracebackself):
				print("Exit")
				
				self.s.close()

		def on_new_client(self,clientsocket,addr):
			msg = clientsocket.recv(1024)
			if not(msg == ''):
				print(addr, ' >> ', msg)
				test_date = datetime.strptime(msg, '%m/%d/%Y, %H:%M:%S')
				self.dates.append(test_date)
			# clientsocket.send(msg)
			clientsocket.close()

		def server_thread(self):
			while True:
				print("Run")
				# Establish connection with client.
				c, addr = self.s.accept()
				print('Got connection from', addr)
				thread.start_new_thread(self.on_new_client,(c,addr))

			
		def run(self):
			#self.dates.append(datetime.now())
			thread.start_new_thread(self.server_thread,())
			with Motor() as motor:
				while True:
					now = datetime.now()
					print(self.dates)
					for i,d in enumerate(self.dates):
						if now > d:
							del self.dates[i]
							print("motor run")
							motor.run()
					time.sleep(5)

				
with ScheduleManager() as sm:
		sm.run()
	
