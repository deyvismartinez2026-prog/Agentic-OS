#!/usr/bin/env bash
# Renders, mixes and assembles the whole film. Resumable: finished frames are skipped.
#   OUT=build W=960 SPP=5 ./make_film.sh
set -euo pipefail; cd "$(dirname "$0")"
OUT=${OUT:-build}; W=${W:-960}; SPP=${SPP:-5}; F=$OUT/frames; mkdir -p "$F"
make -j"$(nproc)" OUT="$OUT" ${OIDN_LIB:+OIDN_LIB=$OIDN_LIB}
"$OUT/score" audio/takes "$OUT/mix.wav" "$OUT/mouth.f32"
"$OUT/bryan" list > "$OUT/shots.txt"
"$OUT/bryan" render "$F" --shots 5.1B --w "$W" --spp "$SPP" --env "$OUT/mouth.f32"          # feeds the truck's monitors
"$OUT/bryan" render "$F" --w "$W" --spp "$SPP" --env "$OUT/mouth.f32" --mon "$F/5.1B"
enc() { "$OUT/slate" "$F" "$OUT/shots.txt" "$1" | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s "$2" -r 24 -i - -i "$OUT/mix.wav" -vf "scale=out_color_matrix=bt709:out_range=tv,format=yuv420p" -c:v libx264 -preset slow -crf "$4" -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:a aac -b:a 256k -movflags +faststart "$3"; }
enc clean 1920x804 "$OUT/BRYAN_previs_clean.mp4" 18
enc burn 1920x1080 "$OUT/BRYAN_previs_annotated.mp4" 19
# 50/50 storyboard split. STILLS is a folder of the images named in stills.txt (not kept in the repo).
if [ -n "${STILLS:-}" ]; then "$OUT/slate" "$F" "$OUT/shots.txt" split 0 3216 "$STILLS" stills.txt | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1920x1080 -r 24 -i - -i "$OUT/mix.wav" -vf "scale=out_color_matrix=bt709:out_range=tv,format=yuv420p" -c:v libx264 -preset slow -crf 19 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:a aac -b:a 256k -movflags +faststart "$OUT/BRYAN_previs_storyboard_split.mp4"; fi
