TARGET = Brasil-GT.elf
OBJS = src/main.o

all: $(TARGET)

src/main.o: src/fleet.h src/kart_drive.h src/serra.h src/championship.h src/routes.h src/progress.h

src/fleet.h: tools/fleet.py
	python3 $< $@

include $(KOS_BASE)/Makefile.rules

$(TARGET): $(OBJS)
	kos-cc -o $@ $(OBJS) -lm

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean

