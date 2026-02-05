import sys
import socket
def main():
    print("UDP Server")
    if len(sys.argv) != 2:
        print("Forma: python serverudp.py <PORT>")
        sys.exit(1)
    puerto = int(sys.argv[1])
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.settimeout(5)
    sock.bind(("0.0.0.0", puerto))
    
    while True:
        data, addr = sock.recvfrom(1024)
        print(f"Recibido de {addr} {len(data)} bytes")
        sock.sendto(data, addr)

if __name__ == "__main__":
    main()