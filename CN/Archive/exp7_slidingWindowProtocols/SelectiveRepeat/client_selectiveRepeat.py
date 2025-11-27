import socket
import time
# Client settings
server_address = ('localhost', 8081)
window_size = 4
sent_packets = {}
timeout = 2
# Create a UDP socket
client_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
client_socket.settimeout(timeout)
def send_packet(seq_num):
   message = str(seq_num)
   client_socket.sendto(message.encode(), server_address)
   sent_packets[seq_num] = time.time()
   print(f"Sent packet {seq_num}")
next_seq = 0
while next_seq < 10:  # Sending 10 packets for demonstration
   while next_seq < next_seq + window_size and next_seq < 10:
       send_packet(next_seq)
       next_seq += 1
   try:
       while sent_packets:
           ack, _ = client_socket.recvfrom(1024)
           ack_num = int(ack.decode().split()[1])
           print(f"Received {ack.decode()}")
           if ack_num in sent_packets:
               del sent_packets[ack_num]
   except socket.timeout:
       print("Timeout! Resending unacknowledged packets...")
       for seq_num in list(sent_packets):
           if time.time() - sent_packets[seq_num] >= timeout:
               send_packet(seq_num)
client_socket.close()