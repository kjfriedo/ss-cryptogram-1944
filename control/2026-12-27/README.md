# Positive control: do the solvers recover German of the same length?

Date: 27 December 2026. Prepared with an AI agent (Claude). Follow-up to
[issue #1](https://github.com/kjfriedo/ss-cryptogram-1944/issues/1).

A negative result on the cryptogram means something only if the same solver succeeds on real German of the same
length. Here 20 German passages of 575 letters are enciphered with random keys and solved. The unchanged solvers
are then run on the cryptogram. These are independent solvers with their own language model, not the `solve.py`
from the issue, so the scores cannot be compared with the scores posted there.

## Result

Score = mean log10 quadgram probability (higher is better). Correctly solved German scores −3.79 to −4.37.
"Solved" = at least 95 % of the letters correct.

| Cipher | German solved | Cryptogram | 8 shuffles of the cryptogram |
|---|---|---|---|
| Simple substitution | 20/20 | −6.28 | −6.75 … −6.70 |
| Vigenère, periods 1–20 | 400/400 | −7.08 | −7.14 … −7.02 |
| Beaufort, periods 1–20 | 400/400 | −7.00 | −7.14 … −6.99 |
| Plaintext autokey, primers 1–20 | 400/400 | −7.16 | −7.20 … −7.04 |
| Vigenère, same key restarted on every line | 20/20 | −7.03 | −7.22 … −7.12 |
| Columnar transposition, widths 5, 10, 15, 18, 20, 22, 24, 25 | 160/160 | −7.22 | −7.25 … −7.18 |

- No method brings the cryptogram anywhere near German.
- The substitution score is above the shuffles, but the reversed text scores almost the same (−6.31). This is the
  neighbour-key pattern, not German. The line-restart score is also slightly above its shuffles and far from German.
- Without the final quadgram polish, column-wise chi-squared alone solves 387/400 Vigenère, 388/400 autokey and
  17/20 line-restart texts. The rest still have at least 80 % of the letters right.

## Method

- **Texts:** 5 passages each from Gutenberg 17379, 14075 and 35312, and from the German Wikipedia article
  *Friedrich II. (Preußen)*. None of these is in the training corpus.
- **Model:** quadgrams from 5.4 million letters of ten other German books (`build_model.py`). ä, ö, ü, ß are written
  ae, oe, ue, ss.
- **Substitution:** simulated annealing, 32 restarts × 60,000 steps.
- **Shift ciphers:** all lengths 1–20 are tried without knowing the true one; chi-squared per column, then hill climbing.
- **Columnar:** simulated annealing, 12 restarts × 15,000 steps. The control is run at the true width; the cryptogram at
  every width 2–25. A few solutions read the text shifted by some columns, so accuracy is taken over offsets up to 30.

## Scope

Excluded within this scope: ordinary German under the ciphers above with the standard alphabet.

Not tested: running key, a different key on each line, ciphertext autokey, mixed alphabets in periodic ciphers,
homophonic ciphers, codes, combined ciphers, other languages, and abbreviated or unusual German. The Beaufort
variant of the line restart was run on the cryptogram but has no control of its own. The numeric part is not covered.

## Reproduce

```
python3 build_model.py work
gcc -O3 -march=native -ffast-math -o solvers solvers.c -lm
./solvers work/model.bin data/plaintexts.txt data/targets.txt data/line_lengths.txt 0 > raw_substitution_shift.txt
./solvers work/model.bin data/plaintexts.txt data/targets.txt data/line_lengths.txt 1 > raw_columnar.txt
python3 summarize.py raw_substitution_shift.txt raw_columnar.txt
```

Lines 16–20 of `data/plaintexts.txt` are excerpts from Wikipedia (CC BY-SA 4.0).
