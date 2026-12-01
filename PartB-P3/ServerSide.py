
import socket
import os

HOST = '127.0.0.1'
PORT = 5005

server_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

server_socket.bind((HOST, PORT))

print("UDP Server is listening...")

while True:
    filename, addr = server_socket.recvfrom(1024)

    filename = filename.decode()

    print("Client requested:", filename)

    if os.path.isfile(filename):
        with open(filename, 'r') as file:
            data = file.read()

        server_socket.sendto(data.encode(), addr)

        print("File sent successfully.")

    else:
        server_socket.sendto(b"File not found.", addr)

        print("File not found.")
