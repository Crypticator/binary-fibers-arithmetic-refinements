# Binary Fibers and Arithmetic Refinements
## From Successor Carries to Testable Conjectures

**Samir Bouftass · Preprint v0.2 · 17 December 2026**

[Read the manuscript (PDF)](manuscript/Binary_Fibers_and_Arithmetic_Refinements_V02.pdf) ·
[LaTeX source](manuscript/Binary_Fibers_and_Arithmetic_Refinements_V02.tex) ·
[Citation metadata](CITATION.cff)

This preprint studies the bitwise AND and OR fibers of an integer and its successor. It derives exact fiber formulas and local admissibility criteria, and proves a record scale for an independent marking model. The analogous record law for actual primes is conjectural.

| Section | Scope |
| --- | --- |
| 2 | Three conjectures: prime-complete AND fibers, AND records, and prime-complete OR fibers. |
| 3 | Five formulations across four families: binary refinements of Bateman–Horn, balanced prime exchanges, greedy Sidon gaps, and uniform rational separation. |
| 4 | Three related digital statements discussed separately from the eight numbered conjectures. |

The computational supplement reproduces finite examples and comparisons. Neither the finite checks nor the independent model prove the conjectures for primes. The paper makes no claim of bibliographical priority.

### Reproduce the finite checks

Run the commands from the repository root. The quick check needs Python 3 and checks the supplied witnesses and matched-gap table. The full replay also needs a Unix-like shell and GCC with C++17 support.

```sh
bash reproduction/replay.sh quick
bash reproduction/replay.sh full
```

Both modes work offline with standard-library Python. The full replay regenerates the matched-gap certificate with a separate implementation and compares it byte for byte with the supplied table. It writes only to a temporary directory. See the [reproduction guide](reproduction/README.md) for scope and expected outputs.

### Build the PDF

A standard TeX Live installation with Latin Modern, AMS packages, booktabs, microtype, geometry and hyperref is sufficient. No external bibliography file is required.

```sh
cd manuscript
pdflatex -interaction=nonstopmode -halt-on-error Binary_Fibers_and_Arithmetic_Refinements_V02.tex
pdflatex -interaction=nonstopmode -halt-on-error Binary_Fibers_and_Arithmetic_Refinements_V02.tex
```

### Citation and licensing

Cite the preprint as: Samir Bouftass, *Binary Fibers and Arithmetic Refinements: From Successor Carries to Testable Conjectures*, v0.2, 17 December 2026. No DOI is asserted in this package. See [the licensing note](LICENSING.md).
