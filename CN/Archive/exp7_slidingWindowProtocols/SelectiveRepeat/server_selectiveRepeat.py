import socket
import random
# Server settings
server_address = ('localhost', 8081)
window_size = 4
received = {}
# Create a UDP socket
server_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
server_socket.bind(server_address)
print(f"Selective Repeat Server running on {server_address}")
while True:
   try:
       data, client_address = server_socket.recvfrom(1024)
       seq_num = int(data.decode())
       # Simulate packet loss (10% chance)
       if random.random() < 0.5:
           print(f"Packet with sequence number {seq_num} lost")
           continue
       print(f"Received packet {seq_num}")
       received[seq_num] = True
       ack = f"ACK {seq_num}"
       server_socket.sendto(ack.encode(), client_address)
   except KeyboardInterrupt:
       print("Server shutting down.")
       break
server_socket.close()