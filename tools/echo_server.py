#!/usr/bin/env python3
"""TCP echo server for VidorFastBench (port 5000). Usage: python3 echo_server.py [port]"""
import socketserver, sys

class Echo(socketserver.BaseRequestHandler):
    def handle(self):
        while data := self.request.recv(4096):
            self.request.sendall(data)

socketserver.ThreadingTCPServer.allow_reuse_address = True
port = int(sys.argv[1]) if len(sys.argv) > 1 else 5000
with socketserver.ThreadingTCPServer(("", port), Echo) as srv:
    print(f"echo server on port {port}")
    srv.serve_forever()
