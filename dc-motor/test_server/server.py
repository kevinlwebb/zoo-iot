"""Python 3 multi-client TCP test server for Zoo IoT DC motor testing."""

import signal
import socket
import sys
import threading

HOST = ""
PORT = 12345


def on_new_client(clientsocket: socket.socket, addr: tuple[str, int]) -> None:
    try:
        while True:
            data = clientsocket.recv(1024)
            if not data:
                break
            msg = data.decode("utf-8", errors="replace")
            print(f"{addr} >> {msg}")
            reply = input("SERVER >> ")
            clientsocket.sendall(reply.encode("utf-8"))
    finally:
        clientsocket.close()


def main() -> None:
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)

    def signal_handler(_sig, _frame):
        print("\nShutting down server...")
        server.close()
        sys.exit(0)

    signal.signal(signal.SIGINT, signal_handler)
    server.bind((HOST, PORT))
    server.listen(5)
    print(f"Server started on port {PORT}. Press Ctrl+C to stop.")
    print("Waiting for clients...")

    while True:
        client_sock, addr = server.accept()
        print("Got connection from", addr)
        t = threading.Thread(target=on_new_client, args=(client_sock, addr), daemon=True)
        t.start()


if __name__ == "__main__":
    main()
