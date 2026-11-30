# TouchTamer for Linux (X11). Build: make   Install: sudo make install   Autostart: make autostart
CC ?= cc
PREFIX ?= /usr/local
PKGS = gtk+-3.0 gio-2.0 gio-unix-2.0 x11 xi xtst xext cairo libpulse libpulse-mainloop-glib glib-2.0

CFLAGS ?= -O2
CFLAGS += -std=c11 -Wall -Wextra -D_GNU_SOURCE
CFLAGS += $(shell pkg-config --cflags $(PKGS))
LDLIBS += $(shell pkg-config --libs $(PKGS)) -lm

SRC = $(addprefix src/,touchtamer.c config.c gesture.c hud.c xctl.c level.c numpad.c numpanel.c)
OBJ = $(SRC:.c=.o)
HDR = $(addprefix src/,touchtamer.h hud.h level.h xctl.h numpad.h numpanel.h)
BIN = touchtamer
CONFIG_DIR = $(HOME)/.config/touchtamer
AUTOSTART_DIR = $(HOME)/.config/autostart

.PHONY: all clean install uninstall autostart

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDLIBS)

src/%.o: src/%.c $(HDR)
	$(CC) $(CFLAGS) -c -o $@ $<

install: $(BIN)
	install -Dm755 $(BIN) $(DESTDIR)$(PREFIX)/bin/touchtamer

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/touchtamer

# Per-user: settings file (kept if it exists) and login autostart entry
autostart:
	mkdir -p $(CONFIG_DIR) $(AUTOSTART_DIR)
	[ -f $(CONFIG_DIR)/TouchTamer.ini ] || install -m644 TouchTamer.ini $(CONFIG_DIR)/TouchTamer.ini
	sed 's|@BIN@|$(PREFIX)/bin/touchtamer|' touchtamer.desktop.in > $(AUTOSTART_DIR)/touchtamer.desktop

clean:
	rm -f $(OBJ) $(BIN)
