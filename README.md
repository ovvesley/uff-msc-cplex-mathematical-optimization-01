# How to Run the Project

This project uses **CPLEX** and runs in a Docker environment. Follow the steps below to set up and run the project.

![alt text](image-1.png)
![alt text](image.png)

## Prerequisites

1. **CPLEX**: Make sure you have the installation file `cplex_studio2211.linux_x86_64.bin`.
2. **Docker**: Install Docker and Docker Compose on your machine.

## Steps to Execute

1. Place the file `cplex_studio2211.linux_x86_64.bin` in the root of the project.
2. Start the Docker environment with the command:
    ```bash
    docker-compose up
    ```
3. Access the container and execute:
    ```bash
    make all
    ```
4. Finally, run the program with:
    ```bash
    ./trabalho3
    ```