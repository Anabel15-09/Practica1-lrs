import socket   
import sys 
import time  
import os 
def main():   
    print("UDP Client")
    if len(sys.argv) != 4:
        print("Forma: python cliendeudp.py <IP> <PORT> <cuantos pings>")
        sys.exit(1)
    ip = sys.argv[1]
    port = int(sys.argv[2])
    pings = int(sys.argv[3])
    paq_perdidos = 0
    paq_enviados = 0  
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.settimeout(5)
    
    for i in range(pings):
        print(f"Enviando ping {i+1} a {ip}:{port}")
        mensaje = os.urandom(32)   #genera un mensaje aleatorio de 32 bytes (basura binaria) como los reales
        start_time = time.time()
        sock.sendto(mensaje, (ip, port))   #envia el mensaje al servidor
        try:
            data, addr = sock.recvfrom(1024)   #tam max 1024 bytes
            end_time = time.time()
            rtt = (end_time - start_time) * 1000   #para pasar a milisegundos
            print(f"Recibido: {data} de {addr}, RTT: {rtt:.2f} ms")
            paq_enviados += 1
        except socket.timeout:
            print(f"Ping {i+1} timed out")
            paq_perdidos += 1
        time.sleep(1)
#que pasaria si no lo cierro ? se quedaria abierto y consumiendo recursos, ademas de que podria causar problemas de seguridad si alguien mas lo usa
    sock.close()
    print(f"Paquetes enviados: {paq_enviados}, Paquetes perdidos: {paq_perdidos}")
if __name__ == "__main__":
    main()