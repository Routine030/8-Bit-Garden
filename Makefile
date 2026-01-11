CC = gcc

CFLAGS = -Wall -g -std=gnu99

TARGET = plant_run

SRCS = main.c plant_animation.c plant_core.c plant_led_picture.c hardware_core.c

OBJS = $(SRCS:.c=.o)

LDFLAGS = -lrt -lbcm2835

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)