CC = gcc
CFLAGS = -Wall -Wextra

all: vehicle_ecu dashboard_ecu

vehicle_ecu: vehicle_ecu.c
	$(CC) $(CFLAGS) vehicle_ecu.c -o vehicle_ecu

dashboard_ecu: dashboard_ecu.c
	$(CC) $(CFLAGS) dashboard_ecu.c -o dashboard_ecu

clean:
	rm -f vehicle_ecu dashboard_ecu
