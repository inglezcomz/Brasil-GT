TARGET = Brasil-GT.elf
OBJS = src/main.o

all: $(TARGET)

include $(KOS_BASE)/Makefile.rules

$(TARGET): $(OBJS)
	kos-cc -o $@ $(OBJS) -lm

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean
