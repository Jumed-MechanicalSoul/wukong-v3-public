CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -O2 -g
LDFLAGS = -lm
BUILD_DATE := $(shell date '+%Y-%m-%d %H:%M:%S')
CFLAGS += -DBUILD_TIMESTAMP="\"$(BUILD_DATE)\""

TARGET  = wukong_v3
SOURCES = main.c wukong.c enso.c taiji_mixer.c jiugong.c fingerprint.c \
	monster44.c wuxing_table.c quantum_tuner.c \
          crystal_lattice.c holographic.c yuanshen.c wormhole.c faraday_test.c \
          pressure_test.c golden_elixir.c moral_engine.c iching.c quaternary.c \
          light_sound_crystal.c
HEADERS = config.h wukong.h enso.h taiji_mixer.h jiugong.h fingerprint.h \
          monster44.h wuxing_table.h quantum_tuner.h \
          crystal_lattice.h holographic.h yuanshen.h wormhole.h faraday_test.h \
          pressure_test.h golden_elixir.h moral_engine.h iching.h quaternary.h \
          light_sound_crystal.h

all: $(TARGET)

$(TARGET): $(SOURCES:.c=.o)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)

run: $(TARGET)
	./$(TARGET)
