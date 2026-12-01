
import socket

HOST = '127.0.0.1'
PORT = 65432

client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

client_socket.connect((HOST, PORT))

filename = input("Enter filename: ")

client_socket.send(filename.encode())

data = client_socket.recv(4096).decode()

print("\nFile Contents:")
print(data)

client_socket.close()
