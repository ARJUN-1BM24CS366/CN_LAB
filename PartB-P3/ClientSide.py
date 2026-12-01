
import socket

HOST = '127.0.0.1'
PORT = 5005

client_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

filename = input("Enter filename: ")

client_socket.sendto(filename.encode(), (HOST, PORT))

data, addr = client_socket.recvfrom(4096)

print("\nFile Contents:")
print(data.decode())

client_socket.close()
