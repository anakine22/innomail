CC      = gcc
CFLAGS  = -Wall -Wextra
LDLIBS  = -lssl -lcrypto

TARGET  = imapclient
SRCS    = main.c common.c imap.c
OBJS    = $(SRCS:.c=.o)
HDRS    = $(wildcard *.h)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDLIBS)

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
