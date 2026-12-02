#!/bin/bash

cd "$(dirname "$0")/.." || exit 1

BIN=./cub3D
RUN_SECONDS=3
VG_EXIT=42
VG_DIR=tests/output/valgrind
VG_SUPP=tests/mlx.supp
LOG=tests/output/all_out_valgrind.txt

mkdir -p "$VG_DIR"
rm -f "$VG_DIR"/*.txt

passed=0
failed=0

report() {
	echo "$1" | tee -a "$LOG"
}

pass() {
	report "PASS: $1"
	passed=$((passed + 1))
}

fail() {
	report "FAIL: $1"
	failed=$((failed + 1))
}

printf "~~ Valgrind Tests ~~\n\n" > "$LOG"

run_cub() {
	local name=${1#tests/maps/}
	vglog="$VG_DIR/${name//\//_}.txt"
	local cmd=(valgrind
		--leak-check=full
		--show-leak-kinds=all
		--track-fds=yes
		--errors-for-leak-kinds=definite,indirect,reachable
		--error-exitcode="$VG_EXIT"
		--log-file="$vglog"
		"${@:2}"
		"$BIN" "$1")
	output=$(timeout --kill-after=1 "$RUN_SECONDS" "${cmd[@]}" 2>&1)
	status=$?
	printf '\n--- program output ---\n%s\n' "$output" >> "$vglog"
}

test_valid() {
	run_cub "$1" --suppressions="$VG_SUPP"
	case $status in
		124)       pass "$1 (still running after ${RUN_SECONDS}s, leaks not checked)" ;;
		0)         pass "$1 (exited cleanly)" ;;
		$VG_EXIT)  fail "$1 (valgrind found errors, see $vglog)" ;;
		137)       fail "$1 (ignored SIGTERM, had to be killed)" ;;
		*)         fail "$1 (exit status $status, see $vglog)" ;;
	esac
}

test_invalid() {
	run_cub "$1"
	case $status in
		124)       fail "$1 (still running after ${RUN_SECONDS}s, should have been rejected)" ;;
		137)       fail "$1 (ignored SIGTERM, had to be killed)" ;;
		0)         fail "$1 (exited with status 0, should have been rejected)" ;;
		$VG_EXIT)  fail "$1 (valgrind found errors, see $vglog)" ;;
		*)
			if [ "$(head -n 1 <<< "$output")" = "Error" ]; then
				pass "$1 (rejected cleanly, exit status $status)"
			else
				fail "$1 (exit status $status, but output does not start with Error)"
			fi
			;;
	esac
}

if [ ! -x "$BIN" ]; then
	report "FAIL: $BIN not found. make it first"
	exit 1
fi

for cub in tests/maps/valid/*.cub; do
	test_valid "$cub"
done

for cub in tests/maps/invalid/*; do
	test_invalid "$cub"
done

PERM_DIR=tests/output/perm

cleanup_perm() {
	chmod -R u+rw "$PERM_DIR" 2>/dev/null
	rm -rf "$PERM_DIR"
}

if [ "$(id -u)" -eq 0 ]; then
	report "SKIP: permission tests (running as root, chmod has no effect)"
else
	trap cleanup_perm EXIT
	mkdir -p "$PERM_DIR"
	cp tests/maps/valid/subject_map.cub "$PERM_DIR/no_read.cub"
	cp tests/textures/test/north.xpm "$PERM_DIR/no_read.xpm"
	sed "s#^NO .*#NO $PERM_DIR/no_read.xpm#" tests/maps/valid/subject_map.cub \
		> "$PERM_DIR/no_read_texture.cub"
	chmod 000 "$PERM_DIR/no_read.cub" "$PERM_DIR/no_read.xpm"
	test_invalid "$PERM_DIR/no_read.cub"
	test_invalid "$PERM_DIR/no_read_texture.cub"
fi

report "--- $passed passed, $failed failed ---"
[ "$failed" -eq 0 ]
