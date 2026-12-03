#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 5001

struct VehicleData
{
    int speed;
    int rpm;
    float steering_angle;
};

int main()
{
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    struct VehicleData vehicle;

    socklen_t addr_len = sizeof(client_addr);

    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (server_sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_sock, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        close(server_sock);
        return 1;
    }

    if (listen(server_sock, 5) < 0)
    {
        perror("Listen failed");
        close(server_sock);
        return 1;
    }

    printf("----------------------------------\n");
    printf("       Dashboard ECU - TCP\n");
    printf("----------------------------------\n");
    printf("Waiting for Vehicle ECU connection...\n");

    client_sock = accept(server_sock,
                         (struct sockaddr *)&client_addr,
                         &addr_len);

    if (client_sock < 0)
    {
        perror("Accept failed");
        close(server_sock);
        return 1;
    }

    printf("Vehicle ECU connected successfully!\n");

    while (1)
    {
        int total = 0;

        while (total < sizeof(vehicle))
        {
            int bytes = recv(client_sock,
                             (char *)&vehicle + total,
                             sizeof(vehicle) - total, 0);

            if (bytes <= 0)
            {
                printf("Vehicle ECU disconnected.\n");
                close(client_sock);
                close(server_sock);
                return 0;
            }

            total += bytes;
        }

        printf("\nVehicle Data Received:\n");
        printf("Speed          : %d km/h\n", vehicle.speed);
        printf("Engine RPM     : %d\n", vehicle.rpm);
        printf("Steering Angle : %.2f degrees\n",
               vehicle.steering_angle);
        printf("----------------------------------\n");
    }

    close(client_sock);
    close(server_sock);

    return 0;
}
