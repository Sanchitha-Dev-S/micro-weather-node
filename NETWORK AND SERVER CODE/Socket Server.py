import socket
import json

server = socket.socket(socket.AF_INET,socket.SOCK_STREAM)
server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
server.bind(("0.0.0.0",6000))
server.listen(5)

while True:
  addr,path = server.accept()
  with addr:
    while True:
     data = addr.recv(1024)
     if not data:
        break
    data_1 = data.decode("utf-8", errors="replace")
    while"\n" in data_1:
        line, data_1 = data_1.split("\n", 1)
        line = line.strip()
        if not line:
            continue
        
        data_2 = json.loads(line)  
        print(data_2)
