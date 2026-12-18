Name: move
Version: 1.0
Release: alt1

Summary: Move a file with optional protection against deletion
License: Unspecified
Group: File tools
Packager: Local build <example@altlinux.org>
Source: %name-%version.tar.gz
BuildRequires: gcc make

%description
Move copies a file and removes the original. Safemove keeps files
whose names contain PROTECT.

%prep
%setup -q

%build
%make_build CFLAGS="%optflags"

%install
install -Dm755 move %buildroot%_bindir/move
install -Dm755 libmove.so %buildroot%_libdir/move/libmove.so
install -m755 safemove %buildroot%_bindir/safemove
sed -i 's|^lib=.*|lib=%_libdir/move/libmove.so|' %buildroot%_bindir/safemove

%files
%doc README
%_bindir/move
%_bindir/safemove
%_libdir/move

%changelog
* Fri Dec 18 2026 Local build <example@altlinux.org> 1.0-alt1
- Initial build.
