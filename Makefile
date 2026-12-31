# make          build both games (English and German)
# make run      build and start the English game in VICE
# make run-de   build and start the German game in VICE
# make quiet / make quiet-de   the same, but without sound
# make web-run  the web version, on http://localhost:8064
# make test     play the whole game by robot, many times, on the Mac
SRC = src/game.c src/ui.c
HDR = src/ui.h src/world.h src/words.h
DE = build/de/game.c build/de/ui.c
PIC = $(wildcard art/c64/*.pic)
ROOMS = 01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16 17 18 19 20
CL = cl65 -t c64 -Oirs -Cl -Wl -D,__HIMEM__=0xC000
HOSTCC = cc -DHOST -funsigned-char -Wall -g -fsanitize=address,undefined
# picture disk access without the slow real drive
FAST = -trapdevice8 +drive8truedrive
# VICE can freeze when its sound goes to AirPods, so we name the device.
SOUND ?= MacBook Pro Speakers

all: build/diemagie.d64 build/diemagie-de.d64

build/diemagie.prg: $(SRC) $(HDR) src/gfx.s
	mkdir -p build
	$(CL) -o $@ -m build/diemagie.map $(SRC) src/gfx.s
	rm -f src/*.o

build/de/game.c: $(SRC) $(HDR) src/words_de.h src/de.txt tools/german.py
	python3 tools/german.py

build/de/ui.c: build/de/game.c

build/diemagie-de.prg: $(DE) src/gfx.s
	cp src/gfx.s build/de/
	$(CL) -DDE -o $@ -m build/diemagie-de.map $(DE) build/de/gfx.s

# the saved game stays on the disk when it is built again
%.d64: %.prg $(PIC)
	rm -f $*.sav
	test ! -f $@ || c1541 $@ -read magie.sav $*.sav >/dev/null 2>&1 || true
	c1541 -format "die magie,dm" d64 $@ -write $< diemagie \
	  $(foreach n,$(ROOMS),-write art/c64/p$(n).pic p$(n)) -write art/c64/title.pic p21 \
	  -write art/c64/good.pic p22 -write art/c64/dark.pic p23 >/dev/null
	test ! -s $*.sav || c1541 $@ -write $*.sav magie.sav >/dev/null

run: build/diemagie.d64
	x64sc $(FAST) -sounddev coreaudio -soundarg "$(SOUND)" -autostart $<

run-de: build/diemagie-de.d64
	x64sc $(FAST) -sounddev coreaudio -soundarg "$(SOUND)" -autostart $<

quiet: build/diemagie.d64
	x64sc $(FAST) -sounddev dummy -autostart $<

quiet-de: build/diemagie-de.d64
	x64sc $(FAST) -sounddev dummy -autostart $<

# the web page: everything a web server needs, in build/web
web: build/diemagie.prg build/diemagie-de.prg $(PIC) $(wildcard web/* LICENSES/*)
	rm -rf build/web
	mkdir -p build/web/pics build/web/licenses
	cp LICENSES/*.txt build/web/licenses/
	cp web/*.html web/*.css web/*.js web/*.svg web/*.bin web/*.txt build/web/
	cp build/diemagie.prg build/web/en.prg
	cp build/diemagie-de.prg build/web/de.prg
	$(foreach n,$(ROOMS),cp art/c64/p$(n).pic build/web/pics/ &&) true
	cp art/c64/title.pic build/web/pics/p21.pic
	cp art/c64/good.pic build/web/pics/p22.pic
	cp art/c64/dark.pic build/web/pics/p23.pic

# try it on this Mac: http://localhost:8064
web-run: web
	python3 -m http.server 8064 --bind 127.0.0.1 --directory build/web

build/host: $(SRC) $(HDR)
	mkdir -p build
	$(HOSTCC) -o $@ $(SRC)

build/host-de: $(DE)
	$(HOSTCC) -DDE -o $@ $(DE)

test: build/host build/host-de
	python3 tools/robot.py
	LANG_DE=1 python3 tools/robot.py

clean:
	rm -rf build

.SECONDARY:
.PHONY: all run run-de quiet quiet-de test web web-run clean
