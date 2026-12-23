# BRYAN. previs

A 2:14 animated previs (2.39:1, 24 fps, 52 camera setups, two title cards) made entirely in C++: characters, sets, path tracer front end, camera moves, score, sound design and annotated slate.

| File | What it does |
|---|---|
| `src/rt.cpp` | Path tracer on Embree: depth of field, motion blur, fog, hair, skin, glass, denoise, film grade |
| `src/chars.cpp`, `src/cast.cpp` | Sculpted, skinned characters and wardrobe |
| `src/sets.cpp`, `src/act1.cpp` to `act6.cpp` | Sets and every shot. Each `SHOT(...)` holds its lens, stop, height, move, action and sound note next to the code that performs it |
| `src/rig.h` | Camera paths, handheld shake, acting helpers |
| `src/score.cpp` | Synthesised score, effects, dialogue mix, and the jaw track that drives lip movement |
| `src/slate.cpp` | Titles, the annotated version and the 50/50 storyboard split |
| `stills.txt` | Which storyboard still sits beside each shot in the split version |
| `audio/voices.py` | Scratch dialogue (Kokoro-82M, Apache-2.0) |

## Build

Needs `libembree-dev libtbb-dev libstb-dev fonts-inter fonts-dejavu-core ffmpeg` and an Open Image Denoise 2.x `lib` folder.

    OIDN_LIB=/path/to/oidn/lib ./make_film.sh

Finished frames are skipped, so it can be stopped and restarted. Look at a few shots without rendering the film:

    build/bryan sheet look.jpg --shots 2.10A,6.5 --w 640 --spp 5

## Placeholders

The rap lyrics, all voices and the sung final note are stand-ins for the real performances.
