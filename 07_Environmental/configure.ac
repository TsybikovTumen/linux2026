AC_INIT([rhasher], [1.0])
AM_INIT_AUTOMAKE([foreign no-dependencies])
AC_PROG_CC

AC_CHECK_HEADER([rhash.h], [], [AC_MSG_ERROR([rhash.h is required])])
AC_CHECK_LIB([rhash], [rhash_msg], [], [AC_MSG_ERROR([librhash is required])])

AC_ARG_WITH([readline], [AS_HELP_STRING([--without-readline], [use getline only])])
AS_IF([test "x$with_readline" != xno], [
    AC_CHECK_HEADER([readline/readline.h], [
        AC_CHECK_LIB([readline], [readline], [
            AC_DEFINE([USE_READLINE], [1], [Use readline for terminal input])
            LIBS="-lreadline $LIBS"
        ])
    ])
])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
