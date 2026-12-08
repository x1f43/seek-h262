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

lib_LIBRARIES = libseek.h262.a
libseek_h262_a_SOURCES = h262.0.11172.c h262.0.c h262.0.part3.c \
	h262.0.part4.c h262.1.11172.c h262.1.c h262.1.part3.c h262.1.part4.c  \
	h262.2.11172.c h262.2.c h262.2.part3.c h262.2.part4.c h262.3.11172.c  \
	h262.3.c h262.3.part3.c h262.3.part4.c h262.4.11172.c h262.4.c	      \
	h262.4.part3.c h262.4.part4.c h262.5.11172.c h262.5.c h262.5.part3.c  \
	h262.5.part4.c h262.6.11172.c h262.6.c h262.6.part3.c h262.6.part4.c  \
	h262.7.11172.c h262.7.c h262.7.part3.c h262.7.part4.c h262.8.11172.c  \
	h262.8.c h262.8.part3.c h262.8.part4.c h262.9.11172.c h262.9.c	      \
	h262.9.part3.c h262.9.part4.c h262.a.11172.c h262.a.c h262.a.part3.c  \
	h262.a.part4.c h262.b.11172.c h262.b.c h262.b.part3.c h262.b.part4.c  \
	h262.c.11172.c h262.c.c h262.c.part3.c h262.c.part4.c h262.d.11172.c  \
	h262.d.c h262.d.part3.c h262.d.part4.c h262.e.11172.c h262.e.c	      \
	h262.e.part3.c h262.e.part4.c h262.f.11172.c h262.f.c h262.f.part3.c  \
	h262.f.part4.c

noinst_HEADERS = h262.0.d4.h h262.0.h h262.0.l7.h h262.1.d4.h h262.1.h \
	h262.1.l7.h h262.2.d4.h h262.2.h h262.2.l7.h h262.3.d4.h h262.3.h     \
	h262.3.l7.h h262.4.d4.h h262.4.h h262.4.l7.h h262.5.d4.h h262.5.h     \
	h262.5.l7.h h262.6.d4.h h262.6.h h262.6.l7.h h262.7.d4.h h262.7.h     \
	h262.7.l7.h h262.8.d4.h h262.8.h h262.8.l7.h h262.9.d4.h h262.9.h     \
	h262.9.l7.h h262.a.d4.h h262.a.h h262.a.l7.h h262.b.d4.h h262.b.h     \
	h262.b.l7.h h262.c.d4.h h262.c.h h262.c.l7.h h262.d.d4.h h262.d.h     \
	h262.d.l7.h h262.e.d4.h h262.e.h h262.e.l7.h h262.f.d4.h h262.f.h     \
	h262.f.l7.h

EXTRA_DIST =
