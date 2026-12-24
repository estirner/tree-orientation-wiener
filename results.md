# Output of verify.py

## 1. The examples

Tree A, 47 vertices, with this orientation D (`a>b` is an arc from a to b):

```
0>1 2>1 1>3 3>4 4>5 5>6 6>7 7>8 8>9 9>10 10>11 10>12 10>13 0>14 14>15 15>16 16>17 17>18 18>19 19>20 20>21 21>22
23>0 24>0 25>0 26>0 27>0 28>0 29>0 30>0 31>0 32>0 33>0 34>0 35>0 36>0 37>0 38>0 39>0 40>0 41>0 42>0 43>0 44>0
45>0 46>0
```

- W(D) = 3978, by breadth-first search
- D is zig-zag: the path 2 1 0 14 changes direction twice
- maximum of W over all orientations: 3978
- maximum of W over the non-zig-zag orientations: 3978
- so some orientations of maximum W are zig-zag and some are not

Tree B, 48 vertices, with this orientation D (`a>b` is an arc from a to b):

```
0>1 2>1 1>3 3>4 4>5 5>6 6>7 7>8 8>9 9>10 10>11 10>12 12>13 0>14 14>15 15>16 16>17 17>18 18>19 19>20 20>21 21>22
22>23 24>0 25>0 26>0 27>0 28>0 29>0 30>0 31>0 32>0 33>0 34>0 35>0 36>0 37>0 38>0 39>0 40>0 41>0 42>0 43>0 44>0
45>0 46>0 47>0
```

- W(D) = 4333, by breadth-first search
- D is zig-zag: the path 2 1 0 14 changes direction twice
- maximum of W over all orientations: 4333
- maximum of W over the non-zig-zag orientations: 4332
- so every orientation of maximum W is zig-zag

Tree C, 48 vertices, with this orientation D (`a>b` is an arc from a to b):

```
0>1 2>1 1>3 3>4 4>5 5>6 6>7 7>8 8>9 9>10 10>11 11>12 11>13 0>14 14>15 15>16 16>17 17>18 18>19 19>20 20>21 21>22
22>23 24>0 25>0 26>0 27>0 28>0 29>0 30>0 31>0 32>0 33>0 34>0 35>0 36>0 37>0 38>0 39>0 40>0 41>0 42>0 43>0 44>0
45>0 46>0 47>0
```

- W(D) = 4369, by breadth-first search
- D is zig-zag: the path 2 1 0 14 changes direction twice
- maximum of W over all orientations: 4369
- maximum of W over the non-zig-zag orientations: 4367
- so every orientation of maximum W is zig-zag

## 2. All methods against brute force on small trees

Every orientation of every tree, W and zig-zag from the definitions. `zz` and `nz` are the maxima over the
zig-zag and the non-zig-zag orientations.

| n | trees | orientations | pairwise non-isomorphic, number as A000055 | dp.hpp, NZ(T), max_wiener |
|---|---|---|---|---|
| 2 | 1 | 2 | yes | all equal to brute force |
| 3 | 1 | 4 | yes | all equal to brute force |
| 4 | 2 | 16 | yes | all equal to brute force |
| 5 | 3 | 48 | yes | all equal to brute force |
| 6 | 6 | 192 | yes | all equal to brute force |
| 7 | 11 | 704 | yes | all equal to brute force |
| 8 | 23 | 2944 | yes | all equal to brute force |
| 9 | 47 | 12032 | yes | all equal to brute force |

## 3. The exhaustive search (exhaustive.txt)

| n | trees (= A000055) | without a zig-zag orientation | with zz >= nz | largest zz - nz |
|---|---|---|---|---|
| 2 | 1 | 1 | 0 | none |
| 3 | 1 | 1 | 0 | none |
| 4 | 2 | 1 | 0 | -7 |
| 5 | 3 | 1 | 0 | -8 |
| 6 | 6 | 1 | 0 | -9 |
| 7 | 11 | 1 | 0 | -9 |
| 8 | 23 | 1 | 0 | -11 |
| 9 | 47 | 1 | 0 | -11 |
| 10 | 106 | 1 | 0 | -11 |
| 11 | 235 | 1 | 0 | -13 |
| 12 | 551 | 1 | 0 | -13 |
| 13 | 1301 | 1 | 0 | -13 |
| 14 | 3159 | 1 | 0 | -15 |
| 15 | 7741 | 1 | 0 | -15 |
| 16 | 19320 | 1 | 0 | -15 |
| 17 | 48629 | 1 | 0 | -16 |
| 18 | 123867 | 1 | 0 | -16 |
| 19 | 317955 | 1 | 0 | -16 |
| 20 | 823065 | 1 | 0 | -17 |
| 21 | 2144505 | 1 | 0 | -17 |
| 22 | 5623756 | 1 | 0 | -17 |
| 23 | 14828074 | 1 | 0 | -17 |
| 24 | 39299897 | 1 | 0 | -17 |

## 4. Dankelmann's trees T_k with his orientation D_k

`nz` and the larger one of `nz` and `zz` are computed here and by dp.hpp, `zz` alone only by dp.hpp.

| k | vertices | W(D_k) | nz | zz | conjecture |
|---|---|---|---|---|---|
| 3 | 10 | 91 | 133 | 106 | no counterexample |
| 6 | 16 | 284 | 326 | 308 | no counterexample |
| 9 | 24 | 833 | 872 | 840 | no counterexample |
| 12 | 34 | 2044 | 2089 | 2044 | no counterexample |
| 15 | 46 | 4331 | 4376 | 4331 | no counterexample |
| 18 | 60 | 8216 | 8255 | 8216 | no counterexample |
| 21 | 76 | 14329 | 14356 | 14329 | no counterexample |
| 24 | 94 | 23408 | 23417 | 23408 | no counterexample |
| 27 | 114 | 36299 | 36304 | 36299 | no counterexample |
| 30 | 136 | 53956 | 53956 | 53956 | tie: counterexample |
| 33 | 160 | 77441 | 77435 | 77441 | every maximum orientation is zig-zag: counterexample |
