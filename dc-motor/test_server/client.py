"""Python 3 TCP test client for Zoo IoT DC motor server."""

import socket
import sys

HOST = "127.0.0.1"
PORT = 12345


def main() -> None:
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as sock:
        try:
            sock.connect((HOST, PORT))
        except OSError as exc:
            print("Cannot connect to the server:", exc)
            sys.exit(1)
        print(f"Connected to {HOST}:{PORT}")


if __name__ == "__main__":
    main()
