# puzzles

Rules, solvers and hints of common puzzles for [Fledge](https://github.com/chromealex/fledge). Integers only, no
capabilities; the same input gives the same result on every platform.

```fdg
use puzzles/constraints

fn main() {
	if let level = constraints.sudoku(2, 2, [1, 0, 0, 0, 0, 0, 3, 0, 0, 4, 0, 0, 0, 0, 0, 2]) {
		if let s = constraints.solve(level, [], 1, 10000) {
			print(join(map(s.values, v => str(v)), " "))   // 1 3 2 4 4 2 3 1 2 4 1 3 3 1 4 2
		}
	}
}
```

| Module | Puzzle |
|---|---|
| `puzzles/match3` | swap neighbours to match three: specials, falling tiles, goals, boards that always have a move |
| `puzzles/flood` | give the board one color from a corner |
| `puzzles/pipes` | turn pipes until water gets everywhere |
| `puzzles/tiles` | the 15-puzzle, 2 x 2 to 8 x 8 |
| `puzzles/blocks` | sliding blocks: Klotski, Rush Hour |
| `puzzles/packing` | fill a shape with pieces, such as pentominoes |
| `puzzles/constraints` | sudoku, nonograms, and rules of your own: different, sum, count, runs |
| `puzzles/sokoban` | push boxes; finds positions that are lost |
| `puzzles/machine` | a small computer for puzzles about programming |
| `puzzles` | what they share: neighbours, distance, `flood`, connected `regions` |

Most work alike. A `Level` describes the puzzle and `valid(level)` checks one from a file. `begin` gives a `Board`,
`play` makes a move on it, `solve` finds a solution and `hint` the next move. `solve` and `hint` look at no more than
`nodes` positions, up to `puzzles.MAX_NODES`. A solution has an `outcome`: `Solved`, `Unsolvable` (proven) or
`Unknown` (the nodes ran out). `none` means that an argument is not valid.

Random boards take a generator of the standard module `random`: `match3.begin(level, random.pcg(seed, 1))`.

Run `fledge test puzzles.fdg` to check the package. MIT license.
