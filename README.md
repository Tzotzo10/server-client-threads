README.md
🖧 UNIX Socket Client–Server Demo — Fibonacci Sequence Checker

This project demonstrates a UNIX domain socket client-server communication system in C, with multithreaded server support.
The server receives sequences of numbers from multiple clients, checks whether each sequence follows a Fibonacci-like rule, and responds with a message.

📌 Overview

The project consists of two programs:

Client (client.c)

Connects to the server through a UNIX socket.

Prompts the user to input a sequence of numbers.

Sends the count (N) and the numbers array to the server.

Receives a message from the server: "Sequence Ok" or "Check Failed".

Terminates when the user inputs 0.

Server (server.c)

Creates a UNIX socket and listens for client connections.

Handles each client in a separate thread.

Receives sequences from clients.

Checks whether the sequence follows the Fibonacci rule:

Numbers[i] = Numbers[i-1] + Numbers[i-2], for i >= 2


Sends back a message to the client.

Ends the thread when the client sends N = 0.

🛠️ Features

Multi-client support using POSIX threads (pthread).

UNIX domain sockets (AF_UNIX) for fast local communication.

Sequence validation (Fibonacci-like).

Safe termination of connections when clients exit.

🔹 Example Run

Client input/output:

Enter how many numbers you want to send
5
Enter the numbers you want to send
2 3 5 8 13
I received the following message: Sequence Ok

Enter how many numbers you want to send
4
Enter the numbers you want to send
1 2 4 7
I received the following message: Check Failed

🧩 How to Compile
gcc -o server server.c -lpthread
gcc -o client client.c

▶️ How to Run

Start the server in one terminal:

./server


Start one or more clients in other terminals:

./client


Follow the prompts in the client.

⚠️ Notes

Both programs must be in the same directory, or adjust the socket path SOCK_PATH accordingly.

UNIX domain sockets are local to the file system; they do not work over a network.

Server can handle multiple clients concurrently using threads.

Input validation is minimal — make sure to input integers as prompted.

🎯 Purpose

This project is intended for:

Learning UNIX socket programming.

Practicing multithreading with pthreads.

Understanding interprocess communication.

Demonstrating sequence validation algorithms.

📁 Project Structure
client-server-demo/
   client.c      # Client program
   server.c      # Server program
   README.md     # Documentation