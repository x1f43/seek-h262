## Process this file with automake to produce Makefile.in

all:
doc: seek-h262.ps

%.dvi: %.latex
	latex $< -o $@
%.ps: %.dvi
	dvips $< -o $@

CLEANFILES = *.aux *.idx *.dvi *.log *.ps *.toc

EXTRA_DIST = 
EXTRA_DIST += fdl.tex
EXTRA_DIST += B1 B2 B3 B4 B5 B6 B7 B8 B9 Ba Bb Bc Bd Be Bf
EXTRA_DIST += b+ b- b0 b1 b2 b3 b5 b6 b7 b8 b9 ba bb bc bd bf bg bo
EXTRA_DIST += Changes seek-h262.latex
