#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 5001
#define SERVER_IP "127.0.0.1"

struct VehicleData
{
    int speed;
    int rpm;
    float steering_angle;
};

int main()
{
    int sock;
    struct sockaddr_in dashboard_addr;
    struct VehicleData vehicle;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    memset(&dashboard_addr, 0, sizeof(dashboard_addr));

    dashboard_addr.sin_family = AF_INET;
    dashboard_addr.sin_port = htons(PORT);
    dashboard_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(sock, (struct sockaddr *)&dashboard_addr,
                sizeof(dashboard_addr)) < 0)
    {
        perror("Connection failed");
        close(sock);
        return 1;
    }

    printf("----------------------------------\n");
    printf("       Vehicle ECU - TCP\n");
    printf("----------------------------------\n");

    while (1)
    {
        vehicle.speed = rand() % 121;
        vehicle.rpm = 800 + rand() % 4000;
        vehicle.steering_angle = -45 + rand() % 91;

        if (send(sock, &vehicle, sizeof(vehicle), 0) <= 0)
        {
            perror("Transmission failed");
            break;
        }

        printf("Transmitted: Speed=%d km/h | RPM=%d | Steering=%.2f\n",
               vehicle.speed,
               vehicle.rpm,
               vehicle.steering_angle);

        sleep(1);
    }

    close(sock);
    return 0;
}
