# Dead or Alive's three seeds of the merged repository (its docs/35 section 5d: seed\<name>\), from the runs of
# tools/doa_collect_seeds.py in $DOA_WORK/run/seed_merged (each job's seed.txt names the seed it belongs to). Then prove each
# with a run of its own without seeds (make_shader_seed.py --check) and stamp it (shader_generator.py --stamp), docs/35 §7b.
#   DOA_WORK=<folder of game\ and run\> bash tools/doa_make_seeds.sh [dou|doa3|doax]
set -e
D="${DOA_WORK:?the folder holding game and run}"
M="$(cd "$(dirname "$0")/.." && pwd)"
R="$D/run/seed_merged"
names=${1:-"dou doa3 doax"}
for name in $names; do
    jobs=()
    for j in "$R"/*/; do [ "$(cat "$j/seed.txt" 2>/dev/null)" = "$name" ] && jobs+=("${j%/}"); done
    [ ${#jobs[@]} -gt 0 ] || { echo "no runs for $name"; exit 1; }
    case $name in
        dou) xbes=(--xbe "$D/game/dou/DOA2.xbe" --xbe "$D/game/dou/Doa1.xbe") ;;
        doa3) xbes=(--xbe "$D/game/doa3/default.xbe" --xbe "$D/game/doa3eu/Default.xbe" --xbe "$D/game/doa3jp/Default.xbe" --xbe "$D/game/doa3as/default.xbe") ;;
        doax) xbes=(--xbe "$D/game/doax/default.xbe") ;;
    esac
    out="$M/seed/$name"
    mkdir -p "$out"
    shaders=(); recs=(); draws=(); pools=()
    for j in "${jobs[@]}"; do
        shaders+=("$j/prog/cache/shaders")
        [ -f "$j/vsh.rec" ] && recs+=("$j/vsh.rec")
        [ -f "$j/prog/cache/$name/draw_states.bin" ] && draws+=("$j/prog/cache/$name/draw_states.bin")
        [ -f "$j/prog/cache/$name/texture_pool.txt" ] && pools+=("$j/prog/cache/$name/texture_pool.txt")
    done
    echo "== $name: ${#shaders[@]} runs, ${#recs[@]} vertex program records, ${#draws[@]} draw state files, ${#pools[@]} texture pools"
    cd "$M"
    python -I tools/make_shader_seed.py -o "$out/shader_seed.bin" "${shaders[@]}"
    python -I tools/make_vsh_seed.py -o "$out/vertex_programs.bin" "${xbes[@]}" "${recs[@]}"
    python -I tools/make_draw_seed.py -o "$out/draw_states.bin" --shader-seed "$out/shader_seed.bin" --vsh-seed "$out/vertex_programs.bin" "${draws[@]}"
    python -I tools/make_texture_seed.py -o "$out/texture_pool.txt" "${pools[@]}"
done
