## Process this file with automake to produce Makefile.in

AM_CFLAGS = -Wall @GCCLFLAGS@ @GCCWFLAGS@ -O2 @GCCOFLAGS@ @QCFLAGS@
AM_LDFLAGS =
PM_CFLAGS = @GCCDFLAGS@
COMPILE = $(CC) $(DEFS) $(INCLUDES) $(AM_CPPFLAGS) $(CPPFLAGS) $(AM_CFLAGS) \
	$(CFLAGS) $(PM_CFLAGS)
INCLUDES = -I$(top_srcdir) -I$(srcdir) 
LDADD =
LINK =

include $(top_srcdir)/Makefile.extra

lib_LIBRARIES = libMylene1f4.a
libMylene1f4_a_SOURCES = e1f4.0.11172.c e1f4.0.c e1f4.1.11172.c e1f4.1.c \
	e1f4.2.11172.c e1f4.2.c e1f4.3.11172.c e1f4.3.c e1f4.4.11172.c	      \
	e1f4.4.c e1f4.5.11172.c e1f4.5.c e1f4.6.11172.c e1f4.6.c	      \
	e1f4.7.11172.c e1f4.7.c e1f4.8.11172.c e1f4.8.c e1f4.9.11172.c	      \
	e1f4.9.c e1f4.a.11172.c e1f4.a.c e1f4.b.11172.c e1f4.b.c	      \
	e1f4.c.11172.c e1f4.c.c e1f4.d.11172.c e1f4.d.c e1f4.e.11172.c	      \
	e1f4.e.c e1f4.f.11172.c e1f4.f.c

noinst_HEADERS = e1f4.0.h e1f4.1.h e1f4.2.h e1f4.3.h e1f4.4.h e1f4.5.h \
	e1f4.6.h e1f4.7.h e1f4.8.h e1f4.9.h e1f4.a.h e1f4.b.h e1f4.c.h	      \
	e1f4.d.h e1f4.e.h e1f4.f.h

EXTRA_DIST =
