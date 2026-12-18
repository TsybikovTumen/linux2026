Name: rhasher
Version: 1.0
Release: alt1

Summary: Calculate MD5, SHA1 and TTH hashes of files and strings
License: Unspecified
Group: File tools
Packager: Local build <example@altlinux.org>
Source: %name-%version.tar.gz
BuildRequires: gcc make autoconf automake librhash-devel libreadline-devel

%description
Rhasher reads commands and prints file or string hashes in hex or Base64.

%prep
%setup -q

%build
%autoreconf
%configure
%make_build

%install
%makeinstall_std

%check
%make_build check

%files
%_bindir/rhasher

%changelog
* Fri Dec 18 2026 Local build <example@altlinux.org> 1.0-alt1
- Initial build.
