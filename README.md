# Data Structures (Using ‘C’) – Practical Companion

Companion website to the textbook *Data Structures (Using ‘C’)* by Dr. Puneet Kumar: https://way2puneet.github.io/data-structures-practicals/

- 55 programs in 10 chapters, each with code, output, explanation and a Run button.
- `code/` holds the C files, `img/` the output screenshots, `assets/` the styles, scripts and the compiler.
- Plain HTML, CSS and JavaScript. Any static web server can host the folder; there is no build step.
- The Run button uses `assets/cc.bin`, a build of the C compiler [xcc](https://github.com/tyfkda/xcc) by tyfkda (MIT licence, see `assets/cc-LICENSE.txt`), in a Web Worker. Its `printf` and `scanf` were corrected for this site; the changes are in `assets/cc-changes.patch`.
