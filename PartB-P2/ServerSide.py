
import socket
import os

HOST = '127.0.0.1'
PORT = 65432

server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

server_socket.bind((HOST, PORT))

server_socket.listen(1)

print("Server is listening...")

conn, addr = server_socket.accept()

print("Connected by:", addr)

filename = conn.recv(1024).decode()

if os.path.isfile(filename):
    with open(filename, 'r') as file:
        data = file.read()

    conn.send(data.encode())
    print("File sent successfully.")

else:
    conn.send(b"File not found.")

conn.close()
server_socket.close()
