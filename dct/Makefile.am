## Process this file with automake to produce Makefile.in

AM_CFLAGS = -Wall -O2 @GCCOFLAGS@ @PCFLAGS@
AM_LDFLAGS =
PM_CFLAGS = @GCCDFLAGS@
COMPILE = $(CC) $(DEFS) $(INCLUDES) $(AM_CPPFLAGS) $(CPPFLAGS) $(AM_CFLAGS) \
	$(CFLAGS) $(PM_CFLAGS)
INCLUDES = -I$(top_srcdir) -I$(srcdir) -I$(top_srcdir)/src
LDADD =
LINK =

include $(top_srcdir)/Makefile.extra

noinst_LIBRARIES = libseek.idct.a

libseek_idct_a_SOURCES = idct.0.c idct.1.c

noinst_HEADERS = idct.0.h idct.1.h
