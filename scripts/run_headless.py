#!/usr/bin/env python3
import argparse
import os
import subprocess
import sys

def read_map_file(path: str) -> str:
    with open(path, 'r', encoding='utf-8') as f:
        data = f.read()
    # Convert newlines to semicolon-separated rows as expected by the game
    # Strip trailing/leading whitespace
    data = data.replace('\r\n', '\n').replace('\r', '\n')
    rows = [line.strip() for line in data.split('\n') if line.strip() != '']
    return ';'.join(rows)


def read_grid_size() -> (int, int):
    """Try to parse M and N from include/game.h. Falls back to 100x100."""
    include_path = os.path.join('include', 'game.h')
    M = N = None
    try:
        with open(include_path, 'r', encoding='utf-8') as f:
            for line in f:
                line = line.strip()
                if line.startswith('#define M'):
                    parts = line.split()
                    if len(parts) >= 3 and parts[2].isdigit():
                        M = int(parts[2])
                if line.startswith('#define N'):
                    parts = line.split()
                    if len(parts) >= 3 and parts[2].isdigit():
                        N = int(parts[2])
                if M is not None and N is not None:
                    break
    except Exception:
        pass
    if M is None: M = 100
    if N is None: N = 100
    return M, N


def generate_random_map(m: int, n: int, density: float = 0.05, palette_max: int = 6, seed: int = None) -> str:
    """Generate a semicolon-separated map string the game accepts.
    density: probability that a cell is non-zero (1..palette_max)
    palette_max: highest palette index to use (inclusive)
    """
    import random
    if seed is not None:
        random.seed(seed)
    rows = []
    for i in range(m):
        row_chars = []
        for j in range(n):
            if random.random() < density:
                # choose 1..palette_max
                idx = random.randint(1, palette_max)
            else:
                idx = 0
            row_chars.append(str(idx % 10))
        rows.append(''.join(row_chars))
    return ';'.join(rows)


def main():
    parser = argparse.ArgumentParser(description='Run GameOfLife headless with --no-gui')
    parser.add_argument('--exe', default=os.path.join('build', 'Debug', 'GameOfLife.exe'),
                        help='Path to GameOfLife executable')
    parser.add_argument('--end', type=int, default=0, help='Number of generations to run (0 = infinite)')
    parser.add_argument('--map', dest='mapstr', help='Map payload string to pass to --map')
    parser.add_argument('--map-file', dest='mapfile', help='Path to a file containing the map (newlines will become ";")')
    parser.add_argument('--random-map', action='store_true', help='Generate a random map and pass it to --map')
    parser.add_argument('--density', type=float, default=0.05, help='Density for random map (probability cell is non-zero)')
    parser.add_argument('--seed', type=int, default=None, help='Optional RNG seed for reproducible random maps')
    parser.add_argument('--no-gui', action='store_true', help='Pass --no-gui to the game executable (run headless)')
    parser.add_argument('--return-end-map', action='store_true', help='Add --return-end-map flag')
    parser.add_argument('--start', action='store_true', help='Add --start flag (begin simulation immediately)')
    parser.add_argument('--dry-run', action='store_true', help='Only print the constructed command, do not execute')

    args = parser.parse_args()

    exe_path = args.exe
    if not os.path.isfile(exe_path):
        print(f'Error: executable not found at "{exe_path}"', file=sys.stderr)
        sys.exit(2)

    # Decide map payload
    payload = None
    if args.mapfile:
        if not os.path.isfile(args.mapfile):
            print(f'Error: map file not found: {args.mapfile}', file=sys.stderr)
            sys.exit(2)
        payload = read_map_file(args.mapfile)
    elif args.mapstr is not None:
        payload = args.mapstr
    elif args.random_map:
        m, n = read_grid_size()
        payload = generate_random_map(m, n, density=args.density, seed=args.seed)

    # Build argument list (avoid shell to keep quoting simple)
    cmd = [exe_path, '--end', str(args.end)]
    if args.no_gui:
        # pass explicit --no-gui only when requested (the game defaults to GUI)
        cmd.insert(1, '--no-gui')
    if args.start:
        cmd.insert(1, '--start')  # keep --start early though order doesn't strictly matter
    if args.return_end_map:
        cmd.append('--return-end-map')

    # Always include --map even if payload is an empty string (user may want empty map)
    if payload is not None:
        cmd.append('--map')
        cmd.append(payload)

    # Show constructed command (safe representation)
    print('Constructed argv:')
    for i, p in enumerate(cmd):
        print(f'  [{i}] {repr(p)}')

    if args.dry_run:
        return
    # Execute and stream output
    try:
        proc = subprocess.run(cmd, check=False, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
        print('\n=== stdout ===')
        print(proc.stdout)
        print('\n=== stderr ===')
        print(proc.stderr, file=sys.stderr)
        sys.exit(proc.returncode)
    except Exception as e:
        print('Failed to execute command:', e, file=sys.stderr)
        sys.exit(3)

if __name__ == '__main__':
    main()
