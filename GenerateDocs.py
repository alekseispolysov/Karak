#!/usr/bin/env python3

import subprocess
import webbrowser
import http.server
import socketserver
import os
import sys
from pathlib import Path

PORT = 8000

def run_doxygen():
    """Run Doxygen to generate documentation."""
    try:
        print("Running Doxygen...")
        result = subprocess.run(['doxygen', 'Doxyfile'],
                              check=True,
                              capture_output=True,
                              text=True)
        print("Doxygen completed successfully!")
        if result.stdout:
            print(result.stdout)
        return True
    except subprocess.CalledProcessError as e:
        print(f"Error running Doxygen: {e}")
        if e.stderr:
            print(e.stderr)
        return False
    except FileNotFoundError:
        print("Error: Doxygen not found. Please install Doxygen first.")
        return False

def start_server(port, directory):
    """Start HTTP server in the specified directory."""
    os.chdir(directory)
    handler = http.server.SimpleHTTPRequestHandler

    with socketserver.TCPServer(("", port), handler) as httpd:
        print(f"Serving documentation at http://localhost:{port}")
        print("Press Ctrl+C to stop the server")

        # Open browser
        webbrowser.open(f'http://localhost:{port}')

        try:
            httpd.serve_forever()
        except KeyboardInterrupt:
            print("\nServer stopped.")
            sys.exit(0)

if __name__ == "__main__":
    # Check if Doxyfile exists
    if not Path('Doxyfile').exists():
        print("Error: Doxyfile not found in current directory")
        sys.exit(1)

    # Run Doxygen
    if not run_doxygen():
        sys.exit(1)

    # Check if html directory was created
    html_dir = Path('html')
    if not html_dir.exists():
        print("Error: html directory not found after running Doxygen")
        sys.exit(1)

    # Start server
    start_server(PORT, html_dir)
