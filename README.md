# Die Magie

A text adventure for the Commodore 64. 20 places, 3 heroes, 2 ends.

    make run    # build and play in VICE (English)
    make run-de # the German version
    make quiet  # the same, but without sound (if VICE freezes)
    make        # only build: build/diemagie.d64
    make test   # a robot plays 300 games (Mac test build)

- `src/world.h`  map, things, monsters
- `src/words.h`, `src/words_de.h`  room texts and known words, English and German
- `src/de.txt`   all other texts: English line, German line
- `src/game.c`   rules, fights, puzzles, commands
- `src/ui.c`     screen, keyboard, sound, disk
- `src/gfx.s`    picture on top, text below
- `art/c64/`     the pictures (made with Seedream)
- `tools/`       test robots (`PLAN` in `robot.py` is the full solution!)

New pictures: `python3 tools/genart.py NAME` (costs money, key in `.env`),
then `uv run tools/convert.py NAME`, then `make`.

## In the browser

    make web-run         # try it: http://localhost:8064
    ./oglimmer.sh build  # build the image, push it, restart
    ./oglimmer.sh helm   # first install, or after chart changes

`web/c64.js` is a very small C64, made only for this game. It has no Commodore ROMs.
The letters come from the MEGA65 Open ROMs (LGPL, see `web/LICENSES.txt`).
`LANG_DE=1 python3 tools/webtest.py OUTDIR` plays the web version by robot.

Needs: `cc65` and `vice` (Homebrew).

## Licenses

| Part | License |
| --- | --- |
| Game, texts, web emulator, tools | MIT, see `LICENSE` |
| `web/font.bin` (letters on the web page), from the MEGA65 Open ROMs | LGPL 3 or later |
| Parts of the cc65 C library inside the built C64 programs | zlib |
| Pictures in `art/`, made with Seedream (AI) | MIT, as far as the author holds rights in them |

Copyright notices and sources are in `web/LICENSES.txt`, the full license texts in `LICENSES/`.

Commodore and C64 are names of their owners. This is a fan project without any connection to them.
