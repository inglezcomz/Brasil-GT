TARGET = Brasil-GT.elf
OBJS = src/main.o

all: $(TARGET)

src/main.o: src/fleet.h src/kart_drive.h src/serra.h src/championship.h src/routes.h src/progress.h src/opening.h src/reel.h src/interface.h src/events.h src/south.h src/ghost.h src/race.h src/race_ui.h src/southeast.h src/central.h src/asphalt.h src/motor.h src/bonnet.h src/northeast.h src/landscape.h src/trackside.h src/vistas.h src/career.h src/season.h src/paddock.h src/farcar.h src/traffic.h

src/fleet.h: tools/fleet.py
	python3 $< $@

include $(KOS_BASE)/Makefile.rules

$(TARGET): $(OBJS)
	kos-cc -o $@ $(OBJS) -lm

cinema: src/fleet.h
	mkdir -p disc
	g++ -std=c++17 -O3 tools/horizons.cpp -o /tmp/brgt-sky
	/tmp/brgt-sky disc/sky.dat
	g++ -std=c++17 -O3 -ffast-math -fopenmp tools/film.cpp -o /tmp/brgt-film
	/tmp/brgt-film disc/intro.dat
	cp assets/title.argb disc/title.dat
	cp assets/drivers.rgb disc/faces.dat
	python3 tools/foley.py

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean cinema

