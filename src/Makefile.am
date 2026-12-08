## Process this file with automake to produce Makefile.in

AM_CFLAGS = -Wall @GCCWFLAGS@ -O2 @GCCOFLAGS@
AM_LDFLAGS = -lm -s
PM_CFLAGS = @GCCDFLAGS@
COMPILE = $(CC) $(DEFS) $(INCLUDES) $(AM_CPPFLAGS) $(CPPFLAGS) $(AM_CFLAGS) \
	$(CFLAGS) $(PM_CFLAGS)
INCLUDES = -I$(top_srcdir) -I$(srcdir) -I$(top_srcdir)/lib
LIBS = ../lib/libseek.h262.a -lm
LINK = $(CCLD) $(AM_LDFLAGS) $(LDFLAGS) -o $@

include $(top_srcdir)/Makefile.extra

bin_PROGRAMS = e1f4 h262
e1f4_LDADD = $(LDADD) ../1f4/libMylene1f4.a
h262_LDADD = $(LDADD) ../262/libseek.h262.a ../dct/libseek.idct.a

include_HEADERS = e1f4.h

nodist_include_HEADERS = h262.h
